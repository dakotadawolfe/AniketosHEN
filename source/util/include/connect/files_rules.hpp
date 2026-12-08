/* Remote control API, file manager (/api/v1/files, api/files.cpp): which
   real paths the web may read or write, names, conflict names, search
   filters, the no-overwrite commit step and the text editor's replace. No PS5 code: host-tested in
   util/tests/test_remote_files.cpp. Every check takes a realpath.
   Path calls only: the PS5's fd-relative *at calls return the error as a
   positive value without errno (openat's look like an fd); a host test
   keeps them out of the files code. */
#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <sys/stat.h>
#include <vector>

namespace web::files_rules {

constexpr size_t kMaxName = 255;
constexpr size_t kMaxPath = 1024;
constexpr const char *kPart = ".ak-part"; /* unfinished writes */
/* Mode for files the file manager creates (upload, copy, unzip): the same as
   its folders, so an uploaded eboot.bin or .elf can be executed. */
constexpr mode_t kNewFileMode = 0777;

/* A check's outcome; code() / status() / message() are the API error. */
enum class Err { None, BadPath, BadName, Forbidden, ReadOnly, NotFound, Exists, NoSpace, Io };
const char *code(Err e);
int status(Err e);
const char *message(Err e);
Err from_errno(int e);
int last_io_errno(); /* errno behind the last Err::Io from from_errno() */

/* A browsing root: @path as the API shows it, @real its realpath. */
struct Root {
  std::string id, path, real, label, kind; /* kind: internal, usb, ext, system */
  bool writable = false;
};

/* 1..255 bytes, no '/', no NUL, not "." or "..". */
bool valid_name(std::string_view name);
/* A name the web may give something new: valid and not "*.ak-part" (only
   the daemon makes those). */
bool new_name(std::string_view name);
/* "/mnt/usb<N>" or "/mnt/ext<N>": the only mounts besides /data written to. */
bool drive_mount(std::string_view path);
/* @path is @root or below it. */
bool inside(std::string_view path, std::string_view root);
/* A web path split into its folder and last name (trailing '/' dropped);
   false for "/", relative paths or an empty name. */
bool split_parent(std::string_view path, std::string *dir, std::string *name);

/* A web path (absolute, <= kMaxPath, no NUL) through realpath. */
Err resolve(const std::string &path, std::string *real);
/* A web path to rename, move or delete: realpath of its folder plus the last
   name as given, so a symlink is the link itself, never its target. */
Err resolve_entry(const std::string &path, std::string *real);
/* Reading @real: Forbidden under /dev and /proc. */
Err may_read(const std::string &real);
/* statfs f_fstypename of device nodes / process data: never read. */
bool special_fs(std::string_view fstype);
/* The writable root holding @real (longest match), nullptr when none. */
const Root *writable_root(const std::string &real, const std::vector<Root> &roots);
/* Creating inside folder @real (a writable root itself counts); the folder
   must sit on its root's filesystem (no foreign mount inside /data). */
Err may_write_in(const std::string &real, const std::vector<Root> &roots);
/* Renaming, moving or deleting @real: strictly inside a writable root, on
   its filesystem; never a root itself. */
Err may_change(const std::string &real, const std::vector<Root> &roots);
/* @real as the API shows it: the longest root's real prefix -> its path. */
std::string shown(const std::string &real, const std::vector<Root> &roots);
/* The id of the root holding @real ("" when none). */
std::string root_id(const std::string &real, const std::vector<Root> &roots);

/* "name (n).ext" (no extension split for ".hidden" or a @folder), cut to
   kMaxName bytes on a UTF-8 boundary. */
std::string numbered(std::string_view name, unsigned n, bool folder = false);
/* "<name>.ak-part" (@n > 0: "<name>.<n>.ak-part"), the name cut so the
   whole fits kMaxName. */
std::string part_name(std::string_view name, unsigned n = 0);
/* @dir + "/" + @name. */
std::string join(const std::string &dir, const std::string &name);
/* @dir still names the folder @was described (lstat): it resolves to itself
   (no link swapped in on the way) with the same (dev, inode), so not
   renamed, swapped or a pulled drive's empty mount folder. True without
   @was. */
bool same_folder(const std::string &dir, const struct stat *was);
/* Removes file @path only while it is still the one @st described (ours). */
void drop(const std::string &path, const struct stat &st);

/* The steps below re-check folder @dir against @was (same_folder) before
   each change and answer ReadOnly when it changed. */

/* A free name in @dir: @name, Exists when taken and !@rename, else the first
   free numbered() one. */
Err free_name(const std::string &dir, const std::string &name, bool rename, std::string *out,
              const struct stat *was = nullptr);

/* The finished temp file @part (a full path in @dir) becomes @dir/@name,
   never replacing anything: an O_EXCL placeholder takes the name and rename
   replaces only that (the writable PS5 drives have no hard links).
   Exists / next number on a taken name. *final_path = the path made. */
Err commit_file(const std::string &part, const std::string &dir, const std::string &name,
                bool rename, std::string *final_path, const struct stat *was = nullptr);
/* The text editor's save, the one write that changes an existing file: the
   finished temp file @part replaces regular file @dir/@name only while that
   is still the file @old described (same file, size and mtime); Exists when
   it changed or is no regular file any more. */
Err replace_file(const std::string &part, const std::string &dir, const std::string &name,
                 const struct stat &old, const struct stat *was = nullptr);
/* mkdir @dir/@name (or the next free number). */
Err make_dir(const std::string &dir, const std::string &name, bool rename,
             std::string *final_path, const struct stat *was = nullptr);
/* Moves @from to @dir/@name on one filesystem without replacing: a file
   like commit_file, a folder by rename onto an empty placeholder folder it
   made itself. */
Err move_entry(const std::string &from, const std::string &dir, const std::string &name,
               bool rename, std::string *final_path, const struct stat *was = nullptr);

/* GET /files/search's filter. */
struct Filter {
  std::string q;                /* lower-case substring of the name ("" = any) */
  int type = 0;                 /* 0 any, 1 file, 2 dir */
  int64_t min_size = -1, max_size = -1; /* files only; -1 = no bound */
  std::vector<std::string> ext; /* lower case, no dot; files only */
};
/* ?ext=jpg,.PNG -> {"jpg","png"}. */
std::vector<std::string> parse_ext(std::string_view list);
bool matches(const Filter &f, std::string_view name, bool dir, int64_t size);

/* Text for a preview: valid UTF-8 without NUL; @cut allows an incomplete
   last character (the read stopped there). */
bool utf8_text(std::string_view bytes, bool cut);

} // namespace web::files_rules
