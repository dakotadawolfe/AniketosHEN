/* Copy / move / delete walks over full paths (connect/files_tree.hpp).
   POSIX only, host-tested. */
#include "connect/files_tree.hpp"

#include <cerrno>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <unistd.h>

namespace web::files_tree {
namespace {

namespace rules = web::files_rules;
using rules::from_errno;
using rules::join;
using rules::same_folder;

constexpr size_t kChunk = 1024 * 1024;
constexpr int kMaxDepth = 128; /* one open DIR per level */
constexpr unsigned kMaxParts = 100;

bool cancelled(const Walk &w) { return w.cancel && w.cancel->load(); }

bool dot(const char *n) { return !std::strcmp(n, ".") || !std::strcmp(n, ".."); }

bool write_all(int fd, const uint8_t *data, size_t size) {
  for (size_t done = 0; done < size;) {
    const ssize_t n = write(fd, data + done, size - done);
    if (n <= 0) {
      if (n == 0)
        errno = EIO;
      return false;
    }
    done += static_cast<size_t>(n);
  }
  return true;
}

/* Folder @path (lstat @st) opened for its names. The DIR itself is not
   trusted: every entry is reached by full path after same_folder() again. */
DIR *open_child(const std::string &path, const struct stat &st, Err *err) {
  if (!same_folder(path, &st)) {
    *err = Err::NotFound;
    return nullptr;
  }
  DIR *d = opendir(path.c_str());
  if (!d)
    *err = from_errno(errno);
  return d;
}

void measure_at(const std::string &path, dev_t dev, uint64_t *bytes, uint64_t *entries,
                uint64_t max, int depth, const std::atomic<bool> *cancel,
                bool skip_parts) {
  struct stat st {};
  if (*entries >= max || (cancel && cancel->load()) || lstat(path.c_str(), &st) != 0)
    return;
  if (skip_parts) {
    const size_t n = std::strlen(rules::kPart);
    if (path.size() > n && path.compare(path.size() - n, n, rules::kPart) == 0)
      return;
  }
  ++*entries;
  if (S_ISREG(st.st_mode))
    *bytes += static_cast<uint64_t>(st.st_size);
  if (!S_ISDIR(st.st_mode) || st.st_dev != dev || depth >= kMaxDepth)
    return;
  Err e = Err::None;
  DIR *d = open_child(path, st, &e);
  if (!d)
    return;
  while (const dirent *c = readdir(d))
    if (!dot(c->d_name))
      measure_at(join(path, c->d_name), dev, bytes, entries, max, depth + 1, cancel,
                 skip_parts);
  closedir(d);
}

Err copy_file(Walk &w, const std::string &src, const struct stat &st, const std::string &dst_dir,
              const struct stat &dst_st, const std::string &name, bool rename,
              std::string *made) {
  Err e = room(dst_dir, static_cast<uint64_t>(st.st_size), w.margin);
  if (e != Err::None)
    return e;
  const int in = open(src.c_str(), O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
  struct stat now {};
  if (in < 0 || fstat(in, &now) != 0 || !S_ISREG(now.st_mode) || now.st_ino != st.st_ino ||
      now.st_dev != st.st_dev) {
    e = in < 0 ? from_errno(errno) : Err::NotFound;
    if (in >= 0)
      close(in);
    return e;
  }
  std::string part;
  int out = -1;
  struct stat part_st {};
  e = open_part(dst_dir, name, &part, &out, &part_st, &dst_st);
  if (e != Err::None) {
    close(in);
    return e;
  }
  if (w.buf.empty())
    w.buf.resize(kChunk);
  while (e == Err::None) {
    if (cancelled(w)) {
      e = Err::Io;
      break;
    }
    const ssize_t n = read(in, w.buf.data(), w.buf.size());
    if (n < 0)
      e = from_errno(errno);
    if (n <= 0)
      break;
    if (!write_all(out, w.buf.data(), static_cast<size_t>(n)))
      e = from_errno(errno);
    else if (w.progress)
      w.progress(static_cast<uint64_t>(n));
  }
  close(in);
  if (e == Err::None && fsync(out) != 0)
    e = from_errno(errno);
  const struct timeval times[2] = {{now.st_atime, 0}, {now.st_mtime, 0}};
  (void)futimes(out, times); /* the copy keeps the source's date; not worth failing for */
  close(out);
  if (e == Err::None)
    e = rules::commit_file(part, dst_dir, name, rename, made, &dst_st);
  if (e != Err::None) /* a failed commit leaves the temp file: ours to drop */
    rules::drop(part, part_st);
  return e;
}

Err copy_at(Walk &w, const std::string &src, const std::string &dst_dir,
            const struct stat &dst_st, const std::string &name, bool rename, std::string *made,
            int depth) {
  if (cancelled(w))
    return Err::Io;
  if (w.entries_left == 0)
    return Err::BadPath; /* far more than was measured: copying into itself */
  --w.entries_left;
  struct stat st {};
  if (lstat(src.c_str(), &st) != 0)
    return from_errno(errno);
  if (w.current)
    w.current(name);
  if (S_ISREG(st.st_mode))
    return copy_file(w, src, st, dst_dir, dst_st, name, rename, made);
  if (!S_ISDIR(st.st_mode) || st.st_dev != w.dev || w.made.count({st.st_dev, st.st_ino})) {
    ++w.skipped;
    return Err::None;
  }
  if (depth >= kMaxDepth)
    return Err::BadPath;
  Err e = Err::None;
  DIR *in = open_child(src, st, &e);
  if (!in)
    return e;
  e = rules::make_dir(dst_dir, name, rename, made, &dst_st);
  struct stat out_st {};
  if (e == Err::None && lstat(made->c_str(), &out_st) != 0)
    e = from_errno(errno);
  if (e == Err::None) {
    w.made.insert({out_st.st_dev, out_st.st_ino});
    while (e == Err::None) {
      errno = 0;
      const dirent *c = readdir(in);
      if (!c) {
        if (errno) /* not the end: a move must not take this for a whole copy */
          e = from_errno(errno);
        break;
      }
      if (dot(c->d_name))
        continue;
      if (!same_folder(src, &st)) {
        e = Err::NotFound; /* renamed or swapped meanwhile */
        break;
      }
      std::string child;
      e = copy_at(w, join(src, c->d_name), *made, out_st, c->d_name, false, &child, depth + 1);
    }
  }
  closedir(in);
  return e;
}

Err remove_at(Walk &w, const std::string &dir, const struct stat &dir_st,
              const std::string &name, int depth) {
  if (cancelled(w))
    return Err::Io;
  if (!same_folder(dir, &dir_st))
    return Err::NotFound;
  const std::string path = join(dir, name);
  struct stat st {};
  if (lstat(path.c_str(), &st) != 0)
    return from_errno(errno);
  if (S_ISDIR(st.st_mode)) {
    if (st.st_dev != w.dev)
      return Err::ReadOnly; /* a mount below: never ours */
    if (depth >= kMaxDepth)
      return Err::BadPath;
    Err e = Err::None;
    DIR *d = open_child(path, st, &e);
    if (!d)
      return e;
    /* passes until one finds nothing: entries removed while reading may
       hide others from that same pass */
    for (bool again = true; again && e == Err::None;) {
      again = false;
      rewinddir(d);
      while (e == Err::None) {
        errno = 0;
        const dirent *c = readdir(d);
        if (!c) {
          if (errno)
            e = from_errno(errno);
          break;
        }
        if (dot(c->d_name))
          continue;
        e = remove_at(w, path, st, c->d_name, depth + 1);
        again = true;
      }
    }
    closedir(d);
    if (e != Err::None)
      return e;
    if (!same_folder(dir, &dir_st))
      return Err::NotFound;
    if (rmdir(path.c_str()) != 0)
      return from_errno(errno);
  } else if (unlink(path.c_str()) != 0) {
    return from_errno(errno);
  }
  if (w.count_removed && w.progress)
    w.progress(1);
  return Err::None;
}

} // namespace

Err open_file(const std::string &real, int *fd, struct stat *st) {
  struct stat first {};
  if (lstat(real.c_str(), &first) != 0)
    return from_errno(errno);
  if (!S_ISREG(first.st_mode))
    return Err::BadPath;
  *fd = open(real.c_str(), O_RDONLY | O_NONBLOCK | O_NOFOLLOW);
  if (*fd < 0)
    return from_errno(errno);
  if (fstat(*fd, st) != 0 || !S_ISREG(st->st_mode) || st->st_ino != first.st_ino ||
      st->st_dev != first.st_dev) {
    close(*fd);
    *fd = -1;
    return Err::BadPath;
  }
  return Err::None;
}

Err check_dir(const std::string &real, dev_t dev, struct stat *st) {
  if (lstat(real.c_str(), st) != 0)
    return from_errno(errno);
  return S_ISDIR(st->st_mode) && st->st_dev == dev && same_folder(real, st) ? Err::None
                                                                            : Err::ReadOnly;
}

Err open_part(const std::string &dir, const std::string &name, std::string *part, int *fd,
              struct stat *st, const struct stat *was) {
  *fd = -1;
  int e = EEXIST;
  for (unsigned n = 0; n < kMaxParts; ++n) {
    if (!same_folder(dir, was)) {
      part->clear();
      return Err::ReadOnly;
    }
    *part = join(dir, rules::part_name(name, n));
    *fd = open(part->c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, rules::kNewFileMode);
    if (*fd < 0) {
      if ((e = errno) == EEXIST)
        continue;
      break;
    }
    /* the name must still be the file just made (no swap in between) */
    struct stat now {};
    if (fstat(*fd, st) == 0 && lstat(part->c_str(), &now) == 0 && now.st_dev == st->st_dev &&
        now.st_ino == st->st_ino)
      return Err::None;
    close(*fd);
    *fd = -1;
    part->clear();
    return Err::NotFound;
  }
  part->clear();
  return e == EEXIST ? Err::Exists : from_errno(e);
}

Err room(const std::string &dir, uint64_t need, uint64_t margin) {
  struct statvfs sv {};
  if (statvfs(dir.c_str(), &sv) != 0)
    return from_errno(errno);
  const uint64_t free = static_cast<uint64_t>(sv.f_bavail) * sv.f_frsize;
  return free >= margin && free - margin >= need ? Err::None : Err::NoSpace;
}

bool holds(const std::string &src_real, const std::string &dir_real) {
  struct stat src {};
  if (lstat(src_real.c_str(), &src) != 0 || !S_ISDIR(src.st_mode))
    return false;
  /* @dir_real is a realpath: its parents are its path's prefixes */
  for (std::string cur = dir_real; !cur.empty();) {
    struct stat st {};
    if (stat(cur.c_str(), &st) == 0 && st.st_dev == src.st_dev && st.st_ino == src.st_ino)
      return true;
    const size_t slash = cur.find_last_of('/');
    if (cur == "/" || slash == std::string::npos)
      break;
    cur = slash == 0 ? "/" : cur.substr(0, slash);
  }
  return false;
}

void measure(const std::string &path, dev_t dev, uint64_t *bytes, uint64_t *entries,
             uint64_t max, const std::atomic<bool> *cancel, bool skip_parts) {
  measure_at(path, dev, bytes, entries, max, 0, cancel, skip_parts);
}

Err copy_tree(Walk &w, const std::string &src, const std::string &dst_dir,
              const struct stat &dst_st, const std::string &name, bool rename, std::string *made) {
  return copy_at(w, src, dst_dir, dst_st, name, rename, made, 0);
}

Err remove_tree(Walk &w, const std::string &dir, const struct stat &dir_st,
                const std::string &name) {
  return remove_at(w, dir, dir_st, name, 0);
}

} // namespace web::files_tree
