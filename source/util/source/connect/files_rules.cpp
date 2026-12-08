/* The file manager's path policy and no-overwrite steps
   (connect/files_rules.hpp). POSIX only, host-tested. */
#include <atomic>
#include "connect/files_rules.hpp"

#include <cerrno>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace web::files_rules {
namespace {

constexpr unsigned kMaxNumber = 9999;

bool ends_with(std::string_view s, std::string_view tail) {
  return s.size() >= tail.size() && s.compare(s.size() - tail.size(), tail.size(), tail) == 0;
}

/* @real (lstat when @entry) is on the same filesystem as @root. */
bool same_device(const std::string &real, const Root &root, bool entry) {
  struct stat a {}, b {};
  const int got = entry ? lstat(real.c_str(), &a) : stat(real.c_str(), &a);
  return got == 0 && stat(root.real.c_str(), &b) == 0 && a.st_dev == b.st_dev;
}

/* Cuts @s to at most @max bytes without splitting a UTF-8 character. */
std::string cut_utf8(std::string_view s, size_t max) {
  if (s.size() <= max)
    return std::string(s);
  size_t end = max;
  while (end > 0 && (static_cast<unsigned char>(s[end]) & 0xC0) == 0x80)
    --end;
  return std::string(s.substr(0, end));
}

/* The next candidate name, or Exists when @rename is off / numbers ran out. */
Err candidate(const std::string &name, bool rename, unsigned *n, std::string *out,
              bool folder = false) {
  if (*n > 1 && !rename)
    return Err::Exists;
  if (*n > kMaxNumber)
    return Err::Exists;
  *out = *n == 1 ? name : numbered(name, *n, folder);
  ++*n;
  return Err::None;
}

} // namespace

std::string join(const std::string &dir, const std::string &name) {
  return dir == "/" ? "/" + name : dir + "/" + name;
}

bool same_folder(const std::string &dir, const struct stat *was) {
  if (!was)
    return true;
  char buf[PATH_MAX];
  struct stat now {};
  return realpath(dir.c_str(), buf) && dir == buf && lstat(dir.c_str(), &now) == 0 &&
         S_ISDIR(now.st_mode) && now.st_dev == was->st_dev && now.st_ino == was->st_ino;
}

void drop(const std::string &path, const struct stat &st) {
  struct stat now {};
  if (lstat(path.c_str(), &now) == 0 && now.st_dev == st.st_dev && now.st_ino == st.st_ino)
    (void)unlink(path.c_str());
}

const char *code(Err e) {
  switch (e) {
  case Err::None: return "";
  case Err::BadPath: return "bad_path";
  case Err::BadName: return "bad_name";
  case Err::Forbidden: return "forbidden";
  case Err::ReadOnly: return "read_only";
  case Err::NotFound: return "not_found";
  case Err::Exists: return "exists";
  case Err::NoSpace: return "no_space";
  case Err::Io: return "io";
  }
  return "io";
}

int status(Err e) {
  switch (e) {
  case Err::None: return 200;
  case Err::BadPath:
  case Err::BadName: return 400;
  case Err::Forbidden:
  case Err::ReadOnly: return 403;
  case Err::NotFound: return 404;
  case Err::Exists: return 409;
  case Err::NoSpace: return 507;
  case Err::Io: return 500;
  }
  return 500;
}

const char *message(Err e) {
  switch (e) {
  case Err::None: return "";
  case Err::BadPath: return "That path is not valid here.";
  case Err::BadName: return "That name is not valid.";
  case Err::Forbidden: return "This place cannot be opened.";
  case Err::ReadOnly: return "This place is read-only; only /data and USB or extended drives are written.";
  case Err::NotFound: return "Not found; reload the folder.";
  case Err::Exists: return "Something with this name is already there.";
  case Err::NoSpace: return "Not enough free space.";
  case Err::Io: return "The console could not do it.";
  }
  return "";
}

namespace {
std::atomic<int> unexplained{0}; /* the last errno that became Err::Io, for the log */
}

int last_io_errno() { return unexplained.load(); }

Err from_errno(int e) {
  switch (e) {
  case ENOENT:
  case ENOTDIR: return Err::NotFound;
  case EEXIST:
  case ENOTEMPTY: return Err::Exists;
  case ENOSPC:
  case EDQUOT: return Err::NoSpace;
  case EROFS: return Err::ReadOnly;
  case ENAMETOOLONG: return Err::BadName;
  default:
    unexplained.store(e);
    return Err::Io;
  }
}

bool valid_name(std::string_view name) {
  return !name.empty() && name.size() <= kMaxName && name != "." && name != ".." &&
         name.find('/') == std::string_view::npos &&
         name.find('\0') == std::string_view::npos;
}

bool new_name(std::string_view name) {
  return valid_name(name) && !ends_with(name, kPart);
}

bool drive_mount(std::string_view path) {
  if (path.size() < 9 || path.compare(0, 5, "/mnt/") != 0)
    return false;
  const std::string_view kind = path.substr(5, 3);
  if (kind != "usb" && kind != "ext")
    return false;
  for (const char c : path.substr(8))
    if (c < '0' || c > '9')
      return false;
  return true;
}

bool inside(std::string_view path, std::string_view root) {
  if (root == "/")
    return !path.empty() && path.front() == '/';
  return path.compare(0, root.size(), root) == 0 &&
         (path.size() == root.size() || path[root.size()] == '/');
}

bool split_parent(std::string_view path, std::string *dir, std::string *name) {
  while (path.size() > 1 && path.back() == '/')
    path.remove_suffix(1);
  if (path.size() < 2 || path.front() != '/')
    return false;
  const size_t slash = path.find_last_of('/');
  *name = std::string(path.substr(slash + 1));
  *dir = slash == 0 ? "/" : std::string(path.substr(0, slash));
  return !name->empty();
}

Err resolve(const std::string &path, std::string *real) {
  if (path.empty() || path.front() != '/' || path.size() > kMaxPath ||
      path.find('\0') != std::string::npos)
    return Err::BadPath;
  char buf[PATH_MAX];
  if (!realpath(path.c_str(), buf))
    return errno == ENOENT || errno == ENOTDIR ? Err::NotFound : Err::BadPath;
  *real = buf;
  return real->size() > kMaxPath ? Err::BadPath : Err::None;
}

Err resolve_entry(const std::string &path, std::string *real) {
  std::string dir, name, parent;
  if (path.size() > kMaxPath || path.find('\0') != std::string::npos ||
      !split_parent(path, &dir, &name))
    return Err::BadPath;
  if (!valid_name(name))
    return Err::BadName;
  if (const Err e = resolve(dir, &parent); e != Err::None)
    return e;
  *real = join(parent, name);
  struct stat st {};
  if (lstat(real->c_str(), &st) != 0)
    return from_errno(errno);
  return real->size() > kMaxPath ? Err::BadPath : Err::None;
}

Err may_read(const std::string &real) {
  return inside(real, "/dev") || inside(real, "/proc") ? Err::Forbidden : Err::None;
}

bool special_fs(std::string_view fstype) {
  return fstype == "devfs" || fstype == "fdescfs" || fstype == "procfs" ||
         fstype == "linprocfs" || fstype == "linsysfs";
}

const Root *writable_root(const std::string &real, const std::vector<Root> &roots) {
  const Root *best = nullptr;
  for (const Root &root : roots)
    if (root.writable && !root.real.empty() && root.real != "/" && inside(real, root.real) &&
        (!best || root.real.size() > best->real.size()))
      best = &root;
  return best;
}

Err may_write_in(const std::string &real, const std::vector<Root> &roots) {
  if (may_read(real) != Err::None)
    return Err::Forbidden;
  const Root *root = writable_root(real, roots);
  return root && same_device(real, *root, false) ? Err::None : Err::ReadOnly;
}

Err may_change(const std::string &real, const std::vector<Root> &roots) {
  if (may_read(real) != Err::None)
    return Err::Forbidden;
  const Root *root = writable_root(real, roots);
  return root && real != root->real && same_device(real, *root, true) ? Err::None
                                                                       : Err::ReadOnly;
}

std::string shown(const std::string &real, const std::vector<Root> &roots) {
  const Root *best = nullptr;
  for (const Root &root : roots)
    if (!root.real.empty() && inside(real, root.real) &&
        (!best || root.real.size() > best->real.size()))
      best = &root;
  if (!best || best->real == "/")
    return real;
  return best->path + real.substr(best->real.size());
}

std::string root_id(const std::string &real, const std::vector<Root> &roots) {
  const Root *best = nullptr;
  for (const Root &root : roots)
    if (!root.real.empty() && inside(real, root.real) &&
        (!best || root.real.size() > best->real.size()))
      best = &root;
  return best ? best->id : std::string();
}

std::string numbered(std::string_view name, unsigned n, bool folder) {
  const size_t dot = name.find_last_of('.');
  const std::string tag = " (" + std::to_string(n) + ")";
  /* a very long "extension" is just part of the name */
  const bool has_ext = !folder && dot != std::string_view::npos && dot > 0 &&
                       name.size() - dot + tag.size() < kMaxName;
  const std::string_view ext = has_ext ? name.substr(dot) : std::string_view();
  const size_t room = kMaxName - tag.size() - ext.size();
  return cut_utf8(has_ext ? name.substr(0, dot) : name, room) + tag + std::string(ext);
}

std::string part_name(std::string_view name, unsigned n) {
  const std::string tail = (n ? "." + std::to_string(n) : std::string()) + kPart;
  return cut_utf8(name, kMaxName - tail.size()) + tail;
}

Err free_name(const std::string &dir, const std::string &name, bool rename,
              std::string *out, const struct stat *was) {
  if (!same_folder(dir, was))
    return Err::ReadOnly;
  unsigned n = 1;
  std::string next;
  while (candidate(name, rename, &n, &next) == Err::None) {
    struct stat st {};
    if (lstat(join(dir, next).c_str(), &st) != 0) {
      if (errno != ENOENT)
        return from_errno(errno);
      *out = next;
      return Err::None;
    }
  }
  return Err::Exists;
}

Err commit_file(const std::string &part, const std::string &dir, const std::string &name,
                bool rename, std::string *final_path, const struct stat *was) {
  unsigned n = 1;
  std::string next;
  while (candidate(name, rename, &n, &next) == Err::None) {
    if (!same_folder(dir, was))
      return Err::ReadOnly;
    const std::string target = join(dir, next);
    /* No hard links on /data or exFAT, so no link(): an O_EXCL placeholder
       takes the name, then rename replaces only that placeholder.
       shortcut: a crash between the two steps leaves an empty file with the
       final name (never a replaced one). */
    const int fd = open(target.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, kNewFileMode);
    if (fd < 0) {
      if (errno == EEXIST)
        continue;
      return from_errno(errno);
    }
    struct stat placeholder {};
    const bool known = fstat(fd, &placeholder) == 0;
    close(fd);
    if (!known || !same_folder(dir, was) || ::rename(part.c_str(), target.c_str()) != 0) {
      const int e = known ? errno : EIO;
      if (known)
        drop(target, placeholder);
      return same_folder(dir, was) ? from_errno(e) : Err::ReadOnly;
    }
    *final_path = target;
    return Err::None;
  }
  return Err::Exists;
}

Err replace_file(const std::string &part, const std::string &dir, const std::string &name,
                 const struct stat &old, const struct stat *was) {
  if (!same_folder(dir, was))
    return Err::ReadOnly;
  const std::string target = join(dir, name);
  struct stat now {};
  if (lstat(target.c_str(), &now) != 0)
    return from_errno(errno);
  if (!S_ISREG(now.st_mode) || now.st_dev != old.st_dev || now.st_ino != old.st_ino ||
      now.st_size != old.st_size || now.st_mtime != old.st_mtime)
    return Err::Exists;
  /* shortcut: a write between this check and the rename is lost; lock the
     file when something on the console writes the same files often. */
  return ::rename(part.c_str(), target.c_str()) == 0 ? Err::None : from_errno(errno);
}

Err make_dir(const std::string &dir, const std::string &name, bool rename,
             std::string *final_path, const struct stat *was) {
  unsigned n = 1;
  std::string next;
  while (candidate(name, rename, &n, &next, true) == Err::None) {
    if (!same_folder(dir, was))
      return Err::ReadOnly;
    if (mkdir(join(dir, next).c_str(), 0777) == 0) {
      *final_path = join(dir, next);
      return Err::None;
    }
    if (errno != EEXIST)
      return from_errno(errno);
  }
  return Err::Exists;
}

Err move_entry(const std::string &from, const std::string &dir, const std::string &name,
               bool rename, std::string *final_path, const struct stat *was) {
  struct stat st {};
  if (lstat(from.c_str(), &st) != 0)
    return from_errno(errno);
  if (!S_ISDIR(st.st_mode))
    return commit_file(from, dir, name, rename, final_path, was);
  unsigned n = 1;
  std::string next;
  while (candidate(name, rename, &n, &next, true) == Err::None) {
    if (!same_folder(dir, was))
      return Err::ReadOnly;
    const std::string target = join(dir, next);
    if (mkdir(target.c_str(), 0777) != 0) { /* our own empty placeholder */
      if (errno == EEXIST)
        continue;
      return from_errno(errno);
    }
    struct stat placeholder {};
    if (lstat(target.c_str(), &placeholder) != 0 || !same_folder(dir, was) ||
        ::rename(from.c_str(), target.c_str()) != 0) {
      const int e = errno;
      if (lstat(target.c_str(), &st) == 0 && st.st_ino == placeholder.st_ino &&
          st.st_dev == placeholder.st_dev)
        (void)rmdir(target.c_str()); /* only while empty: rmdir never takes contents */
      return same_folder(dir, was) ? from_errno(e) : Err::ReadOnly;
    }
    *final_path = target;
    return Err::None;
  }
  return Err::Exists;
}

std::vector<std::string> parse_ext(std::string_view list) {
  std::vector<std::string> out;
  while (!list.empty()) {
    const size_t comma = list.find(',');
    std::string_view one = list.substr(0, comma);
    list = comma == std::string_view::npos ? std::string_view() : list.substr(comma + 1);
    while (!one.empty() && (one.front() == '.' || one.front() == ' '))
      one.remove_prefix(1);
    while (!one.empty() && one.back() == ' ')
      one.remove_suffix(1);
    if (one.empty())
      continue;
    std::string ext(one);
    for (char &c : ext)
      if (c >= 'A' && c <= 'Z')
        c = static_cast<char>(c - 'A' + 'a');
    out.push_back(ext);
  }
  return out;
}

bool matches(const Filter &f, std::string_view name, bool dir, int64_t size) {
  if ((f.type == 1 && dir) || (f.type == 2 && !dir))
    return false;
  const bool file_filter = f.min_size >= 0 || f.max_size >= 0 || !f.ext.empty();
  if (file_filter && dir)
    return false;
  if ((f.min_size >= 0 && size < f.min_size) || (f.max_size >= 0 && size > f.max_size))
    return false;
  std::string lower(name);
  for (char &c : lower)
    if (c >= 'A' && c <= 'Z')
      c = static_cast<char>(c - 'A' + 'a');
  if (!f.ext.empty()) {
    const size_t dot = lower.find_last_of('.');
    if (dot == std::string::npos || dot == 0)
      return false;
    bool any = false;
    for (const std::string &e : f.ext)
      any = any || lower.compare(dot + 1, std::string::npos, e) == 0;
    if (!any)
      return false;
  }
  return f.q.empty() || lower.find(f.q) != std::string::npos;
}

bool utf8_text(std::string_view bytes, bool cut) {
  for (size_t i = 0; i < bytes.size();) {
    const unsigned char c = static_cast<unsigned char>(bytes[i]);
    if (c == 0)
      return false;
    size_t len = c < 0x80 ? 1 : (c >> 5) == 0x6 ? 2 : (c >> 4) == 0xE ? 3 : (c >> 3) == 0x1E ? 4 : 0;
    if (len == 0 || (len == 2 && c < 0xC2) || (len == 4 && c > 0xF4))
      return false;
    if (i + len > bytes.size())
      return cut; /* the read stopped inside this character */
    for (size_t k = 1; k < len; ++k)
      if ((static_cast<unsigned char>(bytes[i + k]) & 0xC0) != 0x80)
        return false;
    i += len;
  }
  return true;
}

} // namespace web::files_rules
