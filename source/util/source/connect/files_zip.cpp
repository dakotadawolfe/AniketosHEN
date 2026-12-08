/* Create zip / Unpack for the file manager (connect/files_zip.hpp). */
#include "connect/files_zip.hpp"

/* miniz.h's static helpers trip the PS5 build's -Werror in C++ */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#include <miniz.h>
#pragma GCC diagnostic pop

#include <cerrno>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <set>
#include <unistd.h>

namespace web::files_zip {
namespace {

namespace rules = web::files_rules;
namespace tree = web::files_tree;
using rules::from_errno;
using rules::join;
using rules::same_folder;

constexpr int kMaxDepth = 128; /* as files_tree: one open DIR per level */

bool cancelled(const tree::Walk &w) { return w.cancel && w.cancel->load(); }
bool dot(const char *n) { return !std::strcmp(n, ".") || !std::strcmp(n, ".."); }
bool ends_with(std::string_view s, std::string_view tail) {
  return s.size() >= tail.size() && s.compare(s.size() - tail.size(), tail.size(), tail) == 0;
}
std::string base_name(const std::string &path) { return path.substr(path.find_last_of('/') + 1); }

/* Already compressed: stored, so the console's CPU is not spent on them. */
bool packed(const std::string &name) {
  static const char *kExt[] = {".zip", ".7z", ".rar", ".gz", ".xz", ".zst", ".bz2", ".pkg",
                               ".mp4", ".mkv", ".webm", ".mov", ".jpg", ".jpeg", ".png",
                               ".webp", ".mp3", ".m4a", ".ogg", ".flac"};
  std::string lower = name;
  for (char &c : lower)
    if (c >= 'A' && c <= 'Z')
      c = static_cast<char>(c - 'A' + 'a');
  for (const char *e : kExt)
    if (ends_with(lower, e))
      return true;
  return false;
}

/* ---- I/O callbacks: everything through our own descriptors ---------------- */

struct Fd {
  int fd = -1;
  int err = 0;   /* errno of a failed read / write */
  bool stop = false; /* cancelled */
  uint64_t limit = UINT64_MAX; /* an entry's declared size: never more on disk */
  tree::Walk *w = nullptr;
};

size_t write_at(void *o, mz_uint64 ofs, const void *buf, size_t n) {
  Fd *f = static_cast<Fd *>(o);
  for (size_t done = 0; done < n;) {
    const ssize_t k = pwrite(f->fd, static_cast<const char *>(buf) + done, n - done,
                             static_cast<off_t>(ofs + done));
    if (k <= 0) {
      f->err = k == 0 ? EIO : errno;
      return 0;
    }
    done += static_cast<size_t>(k);
  }
  return n;
}

size_t read_at(void *o, mz_uint64 ofs, void *buf, size_t n) {
  Fd *f = static_cast<Fd *>(o);
  const ssize_t k = pread(f->fd, buf, n, static_cast<off_t>(ofs));
  if (k < 0) {
    f->err = errno;
    return 0;
  }
  return static_cast<size_t>(k);
}

/* A file's bytes going into the zip: progress and cancel per chunk. Returning
   0 ends the entry early; the caller checks stop / err and drops the zip. */
size_t pull(void *o, mz_uint64 ofs, void *buf, size_t n) {
  Fd *f = static_cast<Fd *>(o);
  if (cancelled(*f->w)) {
    f->stop = true;
    return 0;
  }
  const size_t k = read_at(o, ofs, buf, n);
  if (k && f->w->progress)
    f->w->progress(k);
  return k;
}

/* An entry's bytes coming out of the zip. */
size_t drain(void *o, mz_uint64 ofs, const void *buf, size_t n) {
  Fd *f = static_cast<Fd *>(o);
  if (cancelled(*f->w)) {
    f->stop = true;
    return 0;
  }
  if (ofs > f->limit || n > f->limit - ofs) { /* more than declared: a bomb, never written */
    f->err = EFBIG;
    return 0;
  }
  if (write_at(o, ofs, buf, n) != n)
    return 0;
  if (f->w->progress)
    f->w->progress(n);
  return n;
}

Err zip_err(const Fd &f) { return f.err ? from_errno(f.err) : Err::Io; }

/* ---- create ----------------------------------------------------------------- */

struct Writer {
  mz_zip_archive zip {};
  Fd out;
  tree::Walk &w;
  size_t entries = 0; /* miniz keeps the central directory in RAM */
};

Err add(Writer &z, const std::string &path, const std::string &entry, int depth) {
  tree::Walk &w = z.w;
  if (cancelled(w))
    return Err::Io;
  if (++z.entries > kMaxEntries)
    return Err::BadPath;
  struct stat st {};
  if (lstat(path.c_str(), &st) != 0)
    return from_errno(errno);
  if (S_ISREG(st.st_mode)) {
    if (ends_with(path, rules::kPart))
      return Err::None; /* an unfinished write (this zip's own temp file too) */
    Fd in;
    in.w = &w;
    struct stat now {};
    Err e = tree::open_file(path, &in.fd, &now);
    if (e != Err::None)
      return e;
    if (w.current)
      w.current(base_name(path));
#ifndef MINIZ_NO_TIME
    const MZ_TIME_T mtime = now.st_mtime;
    const MZ_TIME_T *when = &mtime;
#else
    const MZ_TIME_T *when = nullptr;
#endif
    const bool ok = mz_zip_writer_add_read_buf_callback(
        &z.zip, entry.c_str(), pull, &in, static_cast<mz_uint64>(now.st_size), when, nullptr, 0,
        packed(entry) ? MZ_NO_COMPRESSION : MZ_BEST_SPEED, nullptr, 0, nullptr, 0);
    close(in.fd);
    if (in.stop)
      return Err::Io;
    if (in.err)
      return from_errno(in.err);
    return ok ? Err::None : zip_err(z.out);
  }
  if (!S_ISDIR(st.st_mode) || st.st_dev != w.dev) {
    ++w.skipped; /* links, devices, another drive mounted below */
    return Err::None;
  }
  if (depth >= kMaxDepth)
    return Err::BadPath;
  if (!mz_zip_writer_add_mem(&z.zip, (entry + "/").c_str(), nullptr, 0, MZ_NO_COMPRESSION))
    return zip_err(z.out);
  if (!same_folder(path, &st))
    return Err::NotFound;
  DIR *d = opendir(path.c_str());
  if (!d)
    return from_errno(errno);
  Err e = Err::None;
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
    if (!same_folder(path, &st)) { /* renamed or swapped meanwhile */
      e = Err::NotFound;
      break;
    }
    e = add(z, join(path, c->d_name), entry + "/" + c->d_name, depth + 1);
  }
  closedir(d);
  return e;
}

/* ---- unpack ----------------------------------------------------------------- */

struct Reader {
  mz_zip_archive zip {};
  Fd in;
  bool open = false;
  ~Reader() {
    if (open)
      mz_zip_reader_end(&zip);
    if (in.fd >= 0)
      close(in.fd);
  }
};

Err open_zip(const std::string &real, Reader &r, Plan *out) {
  struct stat st {};
  Err e = tree::open_file(real, &r.in.fd, &st);
  if (e != Err::None)
    return e;
  r.zip.m_pRead = read_at;
  r.zip.m_pIO_opaque = &r.in;
  if (!mz_zip_reader_init(&r.zip, static_cast<mz_uint64>(st.st_size), 0)) {
    if (r.in.err)
      return from_errno(r.in.err);
    out->error = "This is not a zip file, or it is damaged.";
    return Err::BadPath;
  }
  r.open = true;
  const mz_uint count = mz_zip_reader_get_num_files(&r.zip);
  if (count > kMaxEntries) {
    out->error = "The zip has too many entries.";
    return Err::BadPath;
  }
  std::vector<Item> items;
  items.reserve(count);
  for (mz_uint i = 0; i < count; ++i) {
    mz_zip_archive_file_stat s {};
    if (!mz_zip_reader_file_stat(&r.zip, i, &s)) {
      out->error = "The zip's file list is damaged.";
      return Err::BadPath;
    }
    Item it;
    it.name = s.m_filename;
    it.size = s.m_uncomp_size;
    it.dir = s.m_is_directory;
    it.link = (static_cast<mode_t>(s.m_external_attr >> 16) & S_IFMT) == S_IFLNK;
    it.encrypted = s.m_is_encrypted;
    it.supported = s.m_is_supported;
    items.push_back(std::move(it));
  }
  *out = plan(items);
  return out->error.empty() ? Err::None : Err::BadPath;
}

/* Entry @index as @rel under folder @top (lstat @top_st): each folder on the
   way made or entered only after re-checking the one above it, the file
   made with O_EXCL. */
Err place(tree::Walk &w, Reader &r, mz_uint index, const std::string &top,
          const struct stat &top_st, const std::string &rel, bool is_dir, std::string *why) {
  std::string cur = top;
  struct stat cur_st = top_st;
  size_t start = 0;
  for (;;) {
    const size_t slash = rel.find('/', start);
    const std::string part = rel.substr(start, slash == std::string::npos ? std::string::npos : slash - start);
    const bool last = slash == std::string::npos;
    if (!same_folder(cur, &cur_st))
      return Err::ReadOnly;
    const std::string next = join(cur, part);
    if (last && !is_dir) {
      Fd out;
      out.w = &w;
      mz_zip_archive_file_stat s {};
      if (!mz_zip_reader_file_stat(&r.zip, index, &s)) {
        *why = "bad_zip";
        return Err::BadPath;
      }
      out.limit = s.m_uncomp_size;
      out.fd = open(next.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, rules::kNewFileMode);
      if (out.fd < 0)
        return from_errno(errno);
      if (w.current)
        w.current(part);
      const bool ok = mz_zip_reader_extract_to_callback(&r.zip, index, drain, &out, 0);
      close(out.fd);
      if (out.stop)
        return Err::Io;
      if (out.err) {
        if (out.err == EFBIG) {
          *why = "bad_zip";
          return Err::BadPath;
        }
        return from_errno(out.err);
      }
      if (!ok) { /* CRC or size mismatch, broken data */
        *why = "bad_zip";
        return Err::BadPath;
      }
      return Err::None;
    }
    if (mkdir(next.c_str(), 0777) != 0 && errno != EEXIST)
      return from_errno(errno);
    struct stat st {};
    if (lstat(next.c_str(), &st) != 0)
      return from_errno(errno);
    if (!S_ISDIR(st.st_mode) || st.st_dev != top_st.st_dev)
      return Err::Exists; /* a file of the same name (case-insensitive drives) */
    if (last)
      return Err::None;
    cur = next;
    cur_st = st;
    start = slash + 1;
  }
}

} // namespace

bool entry_path(std::string_view name, std::string *out) {
  std::string s(name);
  for (char &c : s)
    if (c == '\\')
      c = '/'; /* zips made on Windows by old tools */
  if (s.empty() || s.front() == '/')
    return false;
  while (!s.empty() && s.back() == '/')
    s.pop_back();
  if (s.empty() || s.size() > rules::kMaxPath)
    return false;
  for (size_t start = 0;;) {
    const size_t slash = s.find('/', start);
    if (!rules::new_name(std::string_view(s).substr(start, slash == std::string::npos ? std::string::npos : slash - start)))
      return false; /* "", ".", "..", too long, NUL, "*.ak-part" */
    if (slash == std::string::npos)
      break;
    start = slash + 1;
  }
  *out = std::move(s);
  return true;
}

Plan plan(const std::vector<Item> &items) {
  Plan p;
  if (items.size() > kMaxEntries) {
    p.error = "The zip has too many entries.";
    return p;
  }
  std::set<std::string> files, dirs;
  for (const Item &it : items) {
    std::string rel;
    if (it.encrypted) {
      p.error = "The zip is password-protected.";
      return p;
    }
    if (!it.dir && !it.supported) {
      p.error = "The zip uses a compression method the console cannot unpack: " + it.name;
      return p;
    }
    if (!entry_path(it.name, &rel)) {
      p.error = "The zip has an unsafe entry: " + it.name;
      return p;
    }
    if (it.link) {
      ++p.skipped;
      p.paths.emplace_back();
      continue;
    }
    for (size_t slash = rel.find('/'); slash != std::string::npos; slash = rel.find('/', slash + 1)) {
      const std::string up = rel.substr(0, slash);
      if (files.count(up)) {
        p.error = "The zip has a file and a folder of the same name: " + up;
        return p;
      }
      dirs.insert(up);
    }
    if (it.dir ? files.count(rel) > 0 : dirs.count(rel) > 0 || !files.insert(rel).second) {
      p.error = "The zip has the same name twice: " + rel;
      return p;
    }
    if (it.dir) {
      dirs.insert(rel);
    } else {
      if (it.size > UINT64_MAX - p.bytes) {
        p.error = "The zip's sizes are damaged.";
        return p;
      }
      p.bytes += it.size;
    }
    p.paths.push_back(std::move(rel));
  }
  return p;
}

Err plan_file(const std::string &real, Plan *out) {
  Reader r;
  return open_zip(real, r, out);
}

Err zip_tree(tree::Walk &w, const std::vector<std::string> &srcs, const std::string &dir,
             const struct stat &dir_st, const std::string &name, bool rename, std::string *made,
             std::string *why) {
  made->clear();
  std::string part;
  struct stat part_st {};
  Writer z{{}, {}, w, 0};
  Err e = tree::open_part(dir, name, &part, &z.out.fd, &part_st, &dir_st);
  if (e != Err::None)
    return e;
  z.zip.m_pWrite = write_at;
  z.zip.m_pIO_opaque = &z.out;
  if (!mz_zip_writer_init_v2(&z.zip, 0, 0)) {
    close(z.out.fd);
    rules::drop(part, part_st);
    return Err::Io;
  }
  for (const std::string &src : srcs) {
    struct stat st {};
    if (lstat(src.c_str(), &st) != 0) {
      e = from_errno(errno);
      break;
    }
    w.dev = st.st_dev;
    if ((e = add(z, src, base_name(src), 0)) != Err::None)
      break;
  }
  if (z.entries > kMaxEntries)
    *why = "too_many";
  if (e == Err::None && !mz_zip_writer_finalize_archive(&z.zip))
    e = zip_err(z.out);
  mz_zip_writer_end(&z.zip);
  if (e == Err::None && fsync(z.out.fd) != 0)
    e = from_errno(errno);
  close(z.out.fd);
  if (e == Err::None)
    e = rules::commit_file(part, dir, name, rename, made, &dir_st);
  if (e != Err::None) { /* a full disk, a cancel or a taken name: no half zip left */
    rules::drop(part, part_st);
    made->clear();
  }
  return e;
}

Err unzip_tree(tree::Walk &w, const std::string &real, const std::string &dir,
               const struct stat &dir_st, const std::string &name, bool rename, std::string *made,
               std::string *why) {
  made->clear();
  Reader r;
  Plan p;
  Err e = open_zip(real, r, &p);
  if (e != Err::None) {
    if (!p.error.empty())
      *why = "bad_zip";
    return e;
  }
  if ((e = tree::room(dir, p.bytes, w.margin)) != Err::None ||
      (e = rules::make_dir(dir, name, rename, made, &dir_st)) != Err::None)
    return e;
  struct stat top {};
  if (lstat(made->c_str(), &top) != 0)
    e = from_errno(errno);
  w.skipped += p.skipped;
  for (size_t i = 0; e == Err::None && i < p.paths.size(); ++i) {
    if (cancelled(w))
      e = Err::Io;
    else if (!p.paths[i].empty())
      e = place(w, r, static_cast<mz_uint>(i), *made, top, p.paths[i],
                mz_zip_reader_is_file_a_directory(&r.zip, static_cast<mz_uint>(i)), why);
  }
  if (e != Err::None) { /* nothing half unpacked stays */
    tree::Walk undo;
    undo.dev = dir_st.st_dev;
    (void)tree::remove_tree(undo, dir, dir_st, base_name(*made));
    made->clear();
  }
  return e;
}

} // namespace web::files_zip
