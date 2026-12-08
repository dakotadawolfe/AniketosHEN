/* Host tests for the web file manager's path policy (connect/files_rules.hpp):
   names, writable/readable paths incl. symlink escapes and roots, conflict
   names and the no-overwrite commit on a real temp folder. */
#include "test_harness.h"

#include "connect/files_rules.hpp"
#include "connect/files_tree.hpp"
#include "connect/files_zip.hpp"

#include <miniz.h>

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fcntl.h>
#include <string>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
#include <vector>

namespace {

namespace rules = web::files_rules;
namespace tree = web::files_tree;
using rules::Err;

/* New files come out executable like the folders (0777 less the umask), so
   an uploaded or unzipped eboot.bin / .elf can be launched. */
bool executable(const std::string &path) {
  struct stat st {};
  return stat(path.c_str(), &st) == 0 && (st.st_mode & 0755) == 0755;
}

void put(const std::string &path, const std::string &text) {
  FILE *f = std::fopen(path.c_str(), "wb");
  if (f) {
    std::fwrite(text.data(), 1, text.size(), f);
    std::fclose(f);
  }
}

std::string get(const std::string &path) {
  std::string out;
  FILE *f = std::fopen(path.c_str(), "rb");
  if (!f)
    return "<missing>";
  char buf[256];
  size_t n = 0;
  while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0)
    out.append(buf, n);
  std::fclose(f);
  return out;
}

bool exists(const std::string &path) {
  struct stat st {};
  return lstat(path.c_str(), &st) == 0;
}

/* A temp folder: <tmp>/root is the writable root, <tmp>/outside is not. */
struct Sandbox {
  std::string base, root;
  std::vector<rules::Root> roots;
  Sandbox() {
    char tmpl[] = "/tmp/ak_files_XXXXXX";
    const char *made = mkdtemp(tmpl);
    char real[4096];
    base = made && realpath(made, real) ? real : "";
    root = base + "/root";
    mkdir(root.c_str(), 0777);
    mkdir((base + "/outside").c_str(), 0777);
    roots.push_back({"data", "/data", root, "Internal", "internal", true});
    roots.push_back({"system", "/", "/", "System", "system", false});
  }
  ~Sandbox() {
    if (!base.empty())
      (void)std::system(("rm -rf '" + base + "'").c_str());
  }
};

int test_names() {
  TEST_ASSERT_TRUE(rules::valid_name("a.txt"));
  TEST_ASSERT_TRUE(rules::valid_name(".hidden"));
  TEST_ASSERT_TRUE(rules::valid_name(std::string(255, 'a')));
  TEST_ASSERT_TRUE(!rules::valid_name(std::string(256, 'a')));
  TEST_ASSERT_TRUE(!rules::valid_name(""));
  TEST_ASSERT_TRUE(!rules::valid_name("."));
  TEST_ASSERT_TRUE(!rules::valid_name(".."));
  TEST_ASSERT_TRUE(!rules::valid_name("a/b"));
  TEST_ASSERT_TRUE(!rules::valid_name(std::string("a\0b", 3)));
  return 0;
}

int test_mounts_and_inside() {
  TEST_ASSERT_TRUE(rules::drive_mount("/mnt/usb0"));
  TEST_ASSERT_TRUE(rules::drive_mount("/mnt/usb12"));
  TEST_ASSERT_TRUE(rules::drive_mount("/mnt/ext1"));
  TEST_ASSERT_TRUE(!rules::drive_mount("/mnt/usb"));
  TEST_ASSERT_TRUE(!rules::drive_mount("/mnt/usb0/"));
  TEST_ASSERT_TRUE(!rules::drive_mount("/mnt/usb0/x"));
  TEST_ASSERT_TRUE(!rules::drive_mount("/mnt/usbx"));
  TEST_ASSERT_TRUE(!rules::drive_mount("/mnt/sandbox"));
  TEST_ASSERT_TRUE(!rules::drive_mount("/mnt/disc"));
  TEST_ASSERT_TRUE(rules::inside("/data", "/data"));
  TEST_ASSERT_TRUE(rules::inside("/data/a", "/data"));
  TEST_ASSERT_TRUE(!rules::inside("/database", "/data"));
  TEST_ASSERT_TRUE(rules::inside("/system", "/"));
  /* writable roots by string: usb0 yes, sandbox / usb01 no */
  const std::vector<rules::Root> roots = {
      {"usb0", "/mnt/usb0", "/mnt/usb0", "USB", "usb", true},
      {"system", "/", "/", "System", "system", false}};
  TEST_ASSERT_TRUE(rules::writable_root("/mnt/usb0/a", roots) != nullptr);
  TEST_ASSERT_TRUE(rules::writable_root("/mnt/usb01", roots) == nullptr);
  TEST_ASSERT_TRUE(rules::writable_root("/mnt/sandbox/a", roots) == nullptr);
  TEST_ASSERT_TRUE(rules::writable_root("/system/a", roots) == nullptr);
  TEST_ASSERT_TRUE(rules::may_write_in("/system", roots) == Err::ReadOnly);
  TEST_ASSERT_TRUE(rules::may_change("/system_data/x", roots) == Err::ReadOnly);
  TEST_ASSERT_TRUE(rules::may_read("/dev/null") == Err::Forbidden);
  TEST_ASSERT_TRUE(rules::may_read("/dev") == Err::Forbidden);
  TEST_ASSERT_TRUE(rules::may_read("/proc/1") == Err::Forbidden);
  TEST_ASSERT_TRUE(rules::may_read("/devices") == Err::None);
  TEST_ASSERT_TRUE(rules::may_write_in("/dev", roots) == Err::Forbidden);
  return 0;
}

int test_split_parent() {
  std::string dir, name;
  TEST_ASSERT_TRUE(rules::split_parent("/data/a/", &dir, &name));
  TEST_ASSERT_TRUE(dir == "/data" && name == "a");
  TEST_ASSERT_TRUE(rules::split_parent("/a", &dir, &name));
  TEST_ASSERT_TRUE(dir == "/" && name == "a");
  TEST_ASSERT_TRUE(!rules::split_parent("/", &dir, &name));
  TEST_ASSERT_TRUE(!rules::split_parent("//", &dir, &name));
  TEST_ASSERT_TRUE(!rules::split_parent("a/b", &dir, &name));
  TEST_ASSERT_TRUE(!rules::split_parent("", &dir, &name));
  return 0;
}

int test_resolve_policy() {
  Sandbox s;
  TEST_ASSERT_TRUE(!s.base.empty());
  std::string real;
  TEST_ASSERT_TRUE(rules::resolve("relative/x", &real) == Err::BadPath);
  TEST_ASSERT_TRUE(rules::resolve(std::string("/a\0b", 4), &real) == Err::BadPath);
  TEST_ASSERT_TRUE(rules::resolve("/" + std::string(1100, 'a'), &real) == Err::BadPath);
  TEST_ASSERT_TRUE(rules::resolve(s.root + "/missing", &real) == Err::NotFound);
  /* trailing slash and ".." resolve to the real folder */
  TEST_ASSERT_TRUE(rules::resolve(s.root + "/", &real) == Err::None && real == s.root);
  TEST_ASSERT_TRUE(rules::resolve(s.root + "/../outside", &real) == Err::None);
  TEST_ASSERT_TRUE(real == s.base + "/outside");
  TEST_ASSERT_TRUE(rules::may_write_in(real, s.roots) == Err::ReadOnly);
  /* the root itself: write into, never change */
  TEST_ASSERT_TRUE(rules::may_write_in(s.root, s.roots) == Err::None);
  TEST_ASSERT_TRUE(rules::may_change(s.root, s.roots) == Err::ReadOnly);
  put(s.root + "/f.txt", "x");
  TEST_ASSERT_TRUE(rules::may_change(s.root + "/f.txt", s.roots) == Err::None);
  /* symlink escape: a link inside the root to a folder outside */
  TEST_ASSERT_TRUE(symlink((s.base + "/outside").c_str(), (s.root + "/esc").c_str()) == 0);
  TEST_ASSERT_TRUE(rules::resolve(s.root + "/esc", &real) == Err::None);
  TEST_ASSERT_TRUE(real == s.base + "/outside");
  TEST_ASSERT_TRUE(rules::may_write_in(real, s.roots) == Err::ReadOnly);
  TEST_ASSERT_TRUE(rules::may_change(real, s.roots) == Err::ReadOnly);
  /* a link to the root's parent is not the root */
  TEST_ASSERT_TRUE(symlink(s.base.c_str(), (s.root + "/up").c_str()) == 0);
  TEST_ASSERT_TRUE(rules::resolve(s.root + "/up", &real) == Err::None);
  TEST_ASSERT_TRUE(rules::may_write_in(real, s.roots) == Err::ReadOnly);
  /* shown paths and root ids */
  TEST_ASSERT_TRUE(rules::shown(s.root + "/f.txt", s.roots) == "/data/f.txt");
  TEST_ASSERT_TRUE(rules::shown(s.root, s.roots) == "/data");
  TEST_ASSERT_TRUE(rules::shown("/etc/hosts", s.roots) == "/etc/hosts");
  TEST_ASSERT_TRUE(rules::root_id(s.root + "/f.txt", s.roots) == "data");
  TEST_ASSERT_TRUE(rules::root_id("/etc", s.roots) == "system");
  return 0;
}

int test_numbered() {
  TEST_ASSERT_TRUE(rules::numbered("a.txt", 2) == "a (2).txt");
  TEST_ASSERT_TRUE(rules::numbered("a.tar.gz", 3) == "a.tar (3).gz");
  TEST_ASSERT_TRUE(rules::numbered("folder", 2) == "folder (2)");
  TEST_ASSERT_TRUE(rules::numbered(".bashrc", 2) == ".bashrc (2)");
  /* a folder has no extension: "v1.04" stays whole */
  TEST_ASSERT_TRUE(rules::numbered("CUSA12345_v1.04", 2, true) == "CUSA12345_v1.04 (2)");
  const std::string longest = rules::numbered(std::string(251, 'a') + ".txt", 12);
  TEST_ASSERT_TRUE(longest.size() <= rules::kMaxName);
  TEST_ASSERT_TRUE(longest.substr(longest.size() - 9) == " (12).txt");
  /* cut on a character boundary: 2-byte characters */
  std::string polish;
  for (int i = 0; i < 127; ++i)
    polish += "\xC5\x82"; /* l with stroke */
  const std::string cut = rules::numbered(polish, 2);
  TEST_ASSERT_TRUE(cut.size() <= rules::kMaxName);
  TEST_ASSERT_TRUE(rules::utf8_text(cut, false));
  TEST_ASSERT_TRUE(rules::part_name("a.txt") == "a.txt.ak-part");
  TEST_ASSERT_TRUE(rules::part_name(std::string(255, 'b')).size() == rules::kMaxName);
  return 0;
}

int test_no_overwrite() {
  Sandbox s;
  TEST_ASSERT_TRUE(!s.base.empty());
  put(s.root + "/f.txt", "old");
  const std::string part = s.root + "/" + rules::part_name("f.txt");
  put(part, "new");
  std::string made, name;
  TEST_ASSERT_TRUE(rules::free_name(s.root, "f.txt", false, &name) == Err::Exists);
  TEST_ASSERT_TRUE(rules::free_name(s.root, "f.txt", true, &name) == Err::None);
  TEST_ASSERT_TRUE(name == "f (2).txt");
  TEST_ASSERT_TRUE(rules::free_name(s.root, "g.txt", false, &name) == Err::None && name == "g.txt");
  /* taken name: refused, nothing touched */
  TEST_ASSERT_TRUE(rules::commit_file(part, s.root, "f.txt", false, &made) == Err::Exists);
  TEST_ASSERT_TRUE(get(s.root + "/f.txt") == "old");
  TEST_ASSERT_TRUE(get(part) == "new");
  /* on_conflict=rename: a numbered name, the old file kept */
  TEST_ASSERT_TRUE(rules::commit_file(part, s.root, "f.txt", true, &made) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/f (2).txt");
  TEST_ASSERT_TRUE(get(made) == "new" && get(s.root + "/f.txt") == "old");
  TEST_ASSERT_TRUE(!exists(part));
  put(part, "third");
  TEST_ASSERT_TRUE(rules::commit_file(part, s.root, "f.txt", true, &made) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/f (3).txt" && get(made) == "third");
  /* a folder name taken by a file */
  TEST_ASSERT_TRUE(rules::make_dir(s.root, "f.txt", false, &made) == Err::Exists);
  TEST_ASSERT_TRUE(rules::make_dir(s.root, "d", false, &made) == Err::None);
  TEST_ASSERT_TRUE(rules::make_dir(s.root, "d", false, &made) == Err::Exists);
  TEST_ASSERT_TRUE(rules::make_dir(s.root, "d", true, &made) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/d (2)");
  TEST_ASSERT_TRUE(rules::make_dir(s.root, "v1.04", false, &made) == Err::None);
  TEST_ASSERT_TRUE(rules::make_dir(s.root, "v1.04", true, &made) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/v1.04 (2)");
  /* moves: a file onto a taken name, a folder onto an empty folder
     (plain rename(2) would replace that one) */
  put(s.root + "/m.txt", "move me");
  TEST_ASSERT_TRUE(rules::move_entry(s.root + "/m.txt", s.root, "f.txt", false, &made) ==
                   Err::Exists);
  TEST_ASSERT_TRUE(get(s.root + "/m.txt") == "move me" && get(s.root + "/f.txt") == "old");
  mkdir((s.root + "/src").c_str(), 0777);
  put(s.root + "/src/in.txt", "inside");
  TEST_ASSERT_TRUE(rules::move_entry(s.root + "/src", s.root, "d", false, &made) == Err::Exists);
  TEST_ASSERT_TRUE(get(s.root + "/src/in.txt") == "inside");
  TEST_ASSERT_TRUE(rules::move_entry(s.root + "/src", s.root, "d", true, &made) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/d (3)" && get(made + "/in.txt") == "inside");
  TEST_ASSERT_TRUE(!exists(s.root + "/src"));
  TEST_ASSERT_TRUE(rules::move_entry(s.root + "/m.txt", s.root + "/d", "m.txt", false, &made) ==
                   Err::None);
  TEST_ASSERT_TRUE(get(s.root + "/d/m.txt") == "move me" && !exists(s.root + "/m.txt"));
  return 0;
}

int test_search_filter() {
  const std::vector<std::string> ext = rules::parse_ext("jpg, .PNG,,");
  TEST_ASSERT_TRUE(ext.size() == 2 && ext[0] == "jpg" && ext[1] == "png");
  rules::Filter f;
  f.q = "game";
  TEST_ASSERT_TRUE(rules::matches(f, "MyGame.PKG", false, 10));
  TEST_ASSERT_TRUE(rules::matches(f, "games", true, 0));
  TEST_ASSERT_TRUE(!rules::matches(f, "other", false, 10));
  f.type = 1;
  TEST_ASSERT_TRUE(!rules::matches(f, "games", true, 0));
  f = {};
  f.ext = ext;
  TEST_ASSERT_TRUE(rules::matches(f, "a.JPG", false, 1));
  TEST_ASSERT_TRUE(!rules::matches(f, "a.jpeg", false, 1));
  TEST_ASSERT_TRUE(!rules::matches(f, ".png", false, 1));
  TEST_ASSERT_TRUE(!rules::matches(f, "x.png", true, 0));
  f = {};
  f.min_size = 10;
  f.max_size = 20;
  TEST_ASSERT_TRUE(rules::matches(f, "a", false, 10));
  TEST_ASSERT_TRUE(rules::matches(f, "a", false, 20));
  TEST_ASSERT_TRUE(!rules::matches(f, "a", false, 21));
  TEST_ASSERT_TRUE(!rules::matches(f, "a", true, 15));
  return 0;
}

int test_utf8_text() {
  TEST_ASSERT_TRUE(rules::utf8_text("hello\nworld", false));
  TEST_ASSERT_TRUE(rules::utf8_text("za\xC5\xBC\xC3\xB3\xC5\x82\xC4\x87", false));
  TEST_ASSERT_TRUE(!rules::utf8_text(std::string("a\0b", 3), false));
  TEST_ASSERT_TRUE(!rules::utf8_text("\xFF\xFE", false));
  TEST_ASSERT_TRUE(!rules::utf8_text("\xC0\xAF", false)); /* overlong '/' */
  TEST_ASSERT_TRUE(!rules::utf8_text("ab\xC5", false));
  TEST_ASSERT_TRUE(rules::utf8_text("ab\xC5", true));
  return 0;
}


/* Only the daemon names "*.ak-part"; a user's file of that name is never
   removed to make room for a temp file. */
int test_parts() {
  TEST_ASSERT_TRUE(rules::new_name("a.txt"));
  TEST_ASSERT_TRUE(!rules::new_name("a.txt.ak-part"));
  TEST_ASSERT_TRUE(!rules::new_name(".."));
  TEST_ASSERT_TRUE(rules::part_name("a.txt", 2) == "a.txt.2.ak-part");
  TEST_ASSERT_TRUE(rules::part_name(std::string(255, 'b'), 7).size() == rules::kMaxName);
  Sandbox s;
  put(s.root + "/f.txt.ak-part", "user data");
  struct stat dir {}, pst {};
  TEST_ASSERT_TRUE(lstat(s.root.c_str(), &dir) == 0);
  std::string part;
  int fd = -1;
  TEST_ASSERT_TRUE(tree::open_part(s.root, "f.txt", &part, &fd, &pst, &dir) == Err::None);
  TEST_ASSERT_TRUE(part == s.root + "/f.txt.1.ak-part" && fd >= 0);
  TEST_ASSERT_TRUE(write(fd, "new", 3) == 3);
  close(fd);
  std::string made;
  TEST_ASSERT_TRUE(rules::commit_file(part, s.root, "f.txt", false, &made, &dir) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/f.txt" && get(made) == "new");
  TEST_ASSERT_TRUE(executable(made));
  TEST_ASSERT_TRUE(get(s.root + "/f.txt.ak-part") == "user data");
  TEST_ASSERT_TRUE(!exists(s.root + "/f.txt.1.ak-part"));
  return 0;
}

/* The text editor's save replaces only the file it loaded. */
int test_replace_file() {
  Sandbox s;
  put(s.root + "/c.ini", "old");
  put(s.root + "/c.ini.ak-part", "new");
  struct stat dir {}, old {};
  TEST_ASSERT_TRUE(lstat(s.root.c_str(), &dir) == 0 && lstat((s.root + "/c.ini").c_str(), &old) == 0);
  /* changed since it was loaded (another size): refused, both files kept */
  put(s.root + "/c.ini", "other");
  TEST_ASSERT_TRUE(rules::replace_file(s.root + "/c.ini.ak-part", s.root, "c.ini", old, &dir) == Err::Exists);
  TEST_ASSERT_TRUE(get(s.root + "/c.ini") == "other" && get(s.root + "/c.ini.ak-part") == "new");
  /* gone, or a folder / link under that name now */
  TEST_ASSERT_TRUE(rules::replace_file(s.root + "/c.ini.ak-part", s.root, "none.ini", old, &dir) == Err::NotFound);
  mkdir((s.root + "/d").c_str(), 0777);
  TEST_ASSERT_TRUE(rules::replace_file(s.root + "/c.ini.ak-part", s.root, "d", old, &dir) == Err::Exists);
  TEST_ASSERT_TRUE(symlink((s.root + "/c.ini").c_str(), (s.root + "/l.ini").c_str()) == 0);
  TEST_ASSERT_TRUE(rules::replace_file(s.root + "/c.ini.ak-part", s.root, "l.ini", old, &dir) == Err::Exists);
  /* the file as loaded: replaced, the temp file gone */
  TEST_ASSERT_TRUE(lstat((s.root + "/c.ini").c_str(), &old) == 0);
  TEST_ASSERT_TRUE(rules::replace_file(s.root + "/c.ini.ak-part", s.root, "c.ini", old, &dir) == Err::None);
  TEST_ASSERT_TRUE(get(s.root + "/c.ini") == "new" && !exists(s.root + "/c.ini.ak-part"));
  /* another folder under the checked path: refused */
  put(s.root + "/c.ini.ak-part", "third");
  struct stat other = dir;
  other.st_ino += 1;
  TEST_ASSERT_TRUE(lstat((s.root + "/c.ini").c_str(), &old) == 0);
  TEST_ASSERT_TRUE(rules::replace_file(s.root + "/c.ini.ak-part", s.root, "c.ini", old, &other) == Err::ReadOnly);
  TEST_ASSERT_TRUE(get(s.root + "/c.ini") == "new");
  return 0;
}

/* Rename / move / delete name the link, not its target. */
int test_links_are_entries() {
  Sandbox s;
  mkdir((s.root + "/games").c_str(), 0777);
  put(s.root + "/games/save.dat", "keep");
  TEST_ASSERT_TRUE(symlink((s.root + "/games").c_str(), (s.root + "/hb").c_str()) == 0);
  TEST_ASSERT_TRUE(symlink((s.root + "/gone").c_str(), (s.root + "/dangling").c_str()) == 0);
  std::string real;
  TEST_ASSERT_TRUE(rules::resolve_entry(s.root + "/hb/", &real) == Err::None);
  TEST_ASSERT_TRUE(real == s.root + "/hb");
  TEST_ASSERT_TRUE(rules::may_change(real, s.roots) == Err::None);
  TEST_ASSERT_TRUE(rules::resolve_entry(s.root + "/dangling", &real) == Err::None);
  TEST_ASSERT_TRUE(rules::resolve_entry(s.root + "/missing", &real) == Err::NotFound);
  TEST_ASSERT_TRUE(rules::resolve_entry(s.root + "/..", &real) == Err::BadName);
  TEST_ASSERT_TRUE(rules::resolve_entry("/", &real) == Err::BadPath);
  /* a link out of the root is itself inside it: deleting it removes the link only */
  TEST_ASSERT_TRUE(symlink((s.base + "/outside").c_str(), (s.root + "/esc").c_str()) == 0);
  put(s.base + "/outside/o.txt", "outside");
  TEST_ASSERT_TRUE(rules::resolve_entry(s.root + "/esc", &real) == Err::None && real == s.root + "/esc");
  struct stat st {};
  lstat(s.root.c_str(), &st);
  tree::Walk w;
  w.dev = st.st_dev;
  TEST_ASSERT_TRUE(tree::remove_tree(w, s.root, st, "hb") == Err::None);
  TEST_ASSERT_TRUE(tree::remove_tree(w, s.root, st, "esc") == Err::None);
  TEST_ASSERT_TRUE(tree::remove_tree(w, s.root, st, "dangling") == Err::None);
  TEST_ASSERT_TRUE(!exists(s.root + "/hb") && !exists(s.root + "/esc") && !exists(s.root + "/dangling"));
  TEST_ASSERT_TRUE(get(s.root + "/games/save.dat") == "keep");
  TEST_ASSERT_TRUE(get(s.base + "/outside/o.txt") == "outside");
  return 0;
}

/* Downloads open regular files only: a FIFO would block, a device node
   would run its driver. */
int test_open_file() {
  Sandbox s;
  put(s.root + "/a.txt", "abc");
  TEST_ASSERT_TRUE(mkfifo((s.root + "/pipe").c_str(), 0644) == 0);
  TEST_ASSERT_TRUE(symlink((s.root + "/a.txt").c_str(), (s.root + "/ln").c_str()) == 0);
  int fd = -1;
  struct stat st {};
  const time_t start = time(nullptr);
  TEST_ASSERT_TRUE(tree::open_file(s.root + "/pipe", &fd, &st) == Err::BadPath && fd < 0);
  TEST_ASSERT_TRUE(time(nullptr) - start < 2);
  TEST_ASSERT_TRUE(tree::open_file(s.root, &fd, &st) == Err::BadPath);
  TEST_ASSERT_TRUE(tree::open_file(s.root + "/ln", &fd, &st) == Err::BadPath);
  TEST_ASSERT_TRUE(tree::open_file("/dev/null", &fd, &st) == Err::BadPath);
  TEST_ASSERT_TRUE(tree::open_file(s.root + "/a.txt", &fd, &st) == Err::None && st.st_size == 3);
  close(fd);
  TEST_ASSERT_TRUE(rules::special_fs("devfs") && rules::special_fs("procfs"));
  TEST_ASSERT_TRUE(!rules::special_fs("exfatfs") && !rules::special_fs("ufs"));
  return 0;
}

/* A pulled drive (the folder now on another filesystem) and a full disk
   stop the write before anything is made. */
int test_target_checks() {
  Sandbox s;
  struct stat st {};
  TEST_ASSERT_TRUE(stat(s.root.c_str(), &st) == 0);
  struct stat now {};
  TEST_ASSERT_TRUE(tree::check_dir(s.root, st.st_dev + 1, &now) == Err::ReadOnly);
  TEST_ASSERT_TRUE(tree::check_dir(s.root, st.st_dev, &now) == Err::None);
  TEST_ASSERT_TRUE(now.st_ino == st.st_ino);
  TEST_ASSERT_TRUE(tree::check_dir(s.root + "/missing", st.st_dev, &now) == Err::NotFound);
  TEST_ASSERT_TRUE(tree::room(s.root, 1, 0) == Err::None);
  TEST_ASSERT_TRUE(tree::room(s.root, UINT64_MAX / 2, 0) == Err::NoSpace);
  TEST_ASSERT_TRUE(tree::room(s.root, 1, UINT64_MAX / 2) == Err::NoSpace);
  /* a copy that would eat the internal margin: refused, no temp file left */
  mkdir((s.base + "/outside/src").c_str(), 0777);
  put(s.base + "/outside/src/big.bin", std::string(4096, 'x'));
  tree::Walk w;
  w.dev = st.st_dev;
  w.margin = UINT64_MAX / 2;
  std::string made;
  TEST_ASSERT_TRUE(tree::copy_tree(w, s.base + "/outside/src", s.root, st, "src", false, &made) == Err::NoSpace);
  TEST_ASSERT_TRUE(!exists(s.root + "/src/big.bin") && !exists(s.root + "/src/big.bin.ak-part"));
  return 0;
}

/* "Into itself" by inode, not by spelling; a copy that feeds on its own
   output stops. */
int test_into_itself() {
  Sandbox s;
  mkdir((s.root + "/A").c_str(), 0777);
  mkdir((s.root + "/A/sub").c_str(), 0777);
  put(s.root + "/A/f.txt", "f");
  TEST_ASSERT_TRUE(symlink((s.root + "/A").c_str(), (s.root + "/alias").c_str()) == 0);
  TEST_ASSERT_TRUE(tree::holds(s.root + "/A", s.root + "/A/sub"));
  TEST_ASSERT_TRUE(tree::holds(s.root + "/A", s.root + "/A"));
  TEST_ASSERT_TRUE(tree::holds(s.root + "/A", s.root + "/alias/sub")); /* string check misses it */
  TEST_ASSERT_TRUE(!rules::inside(s.root + "/alias/sub", s.root + "/A"));
  TEST_ASSERT_TRUE(!tree::holds(s.root + "/A/sub", s.root + "/A"));
  TEST_ASSERT_TRUE(!tree::holds(s.root + "/A/f.txt", s.root + "/A"));
  /* forced past the request check: the copy skips its own folders */
  struct stat st {};
  lstat(s.root.c_str(), &st);
  struct stat dest {};
  lstat((s.root + "/A/sub").c_str(), &dest);
  tree::Walk w;
  w.dev = st.st_dev;
  std::string made;
  TEST_ASSERT_TRUE(tree::copy_tree(w, s.root + "/A", s.root + "/A/sub", dest, "A", false, &made) == Err::None);
  TEST_ASSERT_TRUE(exists(s.root + "/A/sub/A/f.txt") && exists(s.root + "/A/sub/A/sub"));
  TEST_ASSERT_TRUE(!exists(s.root + "/A/sub/A/sub/A"));
  TEST_ASSERT_TRUE(w.skipped == 1);
  /* the entry budget stops it too */
  tree::Walk tight;
  tight.dev = st.st_dev;
  tight.entries_left = 2;
  TEST_ASSERT_TRUE(tree::copy_tree(tight, s.root + "/A", s.root + "/A/sub", dest, "A", true, &made) == Err::BadPath);
  return 0;
}

/* A folder renamed or swapped for a symlink after it was checked: every
   step refuses (no fd to keep working in), never follows the new link and
   never writes into the swapped-in folder. */
int test_swap_not_followed() {
  Sandbox s;
  mkdir((s.root + "/a").c_str(), 0777);
  mkdir((s.root + "/a/L").c_str(), 0777);
  put(s.root + "/a/L/x", "ours");
  mkdir((s.base + "/outside/L").c_str(), 0777);
  put(s.base + "/outside/L/x", "system");
  struct stat a {}, st {};
  lstat((s.root + "/a").c_str(), &a);
  lstat(s.root.c_str(), &st);
  TEST_ASSERT_TRUE(rules::same_folder(s.root + "/a", &a));
  TEST_ASSERT_TRUE(rename((s.root + "/a").c_str(), (s.root + "/a_old").c_str()) == 0);
  TEST_ASSERT_TRUE(symlink((s.base + "/outside").c_str(), (s.root + "/a").c_str()) == 0);
  TEST_ASSERT_TRUE(!rules::same_folder(s.root + "/a", &a));
  tree::Walk w;
  w.dev = st.st_dev;
  TEST_ASSERT_TRUE(tree::remove_tree(w, s.root + "/a", a, "L") == Err::NotFound);
  TEST_ASSERT_TRUE(get(s.base + "/outside/L/x") == "system" && get(s.root + "/a_old/L/x") == "ours");
  /* writes into the swapped path: refused, nothing made outside */
  put(s.root + "/p.ak-part", "data");
  std::string made, part;
  int fd = -1;
  struct stat pst {};
  TEST_ASSERT_TRUE(rules::commit_file(s.root + "/p.ak-part", s.root + "/a", "n.txt", false, &made, &a) == Err::ReadOnly);
  TEST_ASSERT_TRUE(rules::make_dir(s.root + "/a", "n", false, &made, &a) == Err::ReadOnly);
  TEST_ASSERT_TRUE(rules::free_name(s.root + "/a", "n", false, &made, &a) == Err::ReadOnly);
  TEST_ASSERT_TRUE(tree::open_part(s.root + "/a", "n", &part, &fd, &pst, &a) == Err::ReadOnly && fd < 0);
  TEST_ASSERT_TRUE(!exists(s.base + "/outside/n.txt") && !exists(s.base + "/outside/n") &&
                   !exists(s.base + "/outside/n.ak-part"));
  TEST_ASSERT_TRUE(tree::copy_tree(w, s.root + "/a_old/L", s.root + "/a", a, "L2", false, &made) == Err::ReadOnly);
  TEST_ASSERT_TRUE(!exists(s.base + "/outside/L2"));
  /* a target folder that became a link is never accepted */
  TEST_ASSERT_TRUE(tree::check_dir(s.root + "/a", st.st_dev, &pst) == Err::ReadOnly);
  return 0;
}

/* The files code calls only path functions: the PS5's *at calls return the
   error as a positive value without errno, openat's like a valid fd. */
int test_no_at_calls() {
  static const char *kFiles[] = {
      "/../source/connect/files_rules.cpp", "/../source/connect/files_tree.cpp",
      "/../source/connect/api/files.cpp", "/../include/connect/files_rules.hpp",
      "/../include/connect/files_tree.hpp",
      "/../source/connect/files_zip.cpp", "/../include/connect/files_zip.hpp"};
  static const char *kBanned[] = {"openat", "mkdirat", "fstatat", "linkat", "renameat",
                                  "unlinkat", "fchmodat", "fchownat", "readlinkat",
                                  "symlinkat", "faccessat", "fdopendir", "utimensat",
                                  "mkfifoat", "mknodat", "futimesat", "AT_FDCWD"};
  for (const char *file : kFiles) {
    const std::string text = get(std::string(ONION_TEST_DIR) + file);
    TEST_ASSERT_TRUE(text != "<missing>");
    for (const char *name : kBanned) {
      const std::string n = name;
      for (size_t at = text.find(n); at != std::string::npos; at = text.find(n, at + 1)) {
        const char before = at ? text[at - 1] : ' ';
        size_t after = at + n.size();
        while (after < text.size() && text[after] == ' ')
          ++after;
        const bool word = !(std::isalnum(static_cast<unsigned char>(before)) || before == '_');
        const bool call = after < text.size() && text[after] == '(';
        if (word && (call || n == "AT_FDCWD")) {
          std::fprintf(stderr, "%s uses %s\n", file, name);
          TEST_ASSERT_TRUE(false);
        }
      }
    }
  }
  return 0;
}

/* A copy of a tree with a link counts the link as skipped (a move then
   keeps its source), copies the rest and measures it. */
int test_copy_tree() {
  Sandbox s;
  mkdir((s.base + "/outside/t").c_str(), 0777);
  mkdir((s.base + "/outside/t/d").c_str(), 0777);
  put(s.base + "/outside/t/d/a.bin", "12345");
  put(s.base + "/outside/t/b.txt", "xy");
  TEST_ASSERT_TRUE(symlink("/etc", (s.base + "/outside/t/etc").c_str()) == 0);
  struct stat st {};
  lstat((s.base + "/outside/t").c_str(), &st);
  uint64_t bytes = 0, entries = 0;
  tree::measure(s.base + "/outside/t", st.st_dev, &bytes, &entries, 1000);
  TEST_ASSERT_TRUE(bytes == 7 && entries == 5);
  const std::atomic<bool> stop{true}; /* a cancelled job stops measuring */
  uint64_t no_bytes = 0, no_entries = 0;
  tree::measure(s.base + "/outside/t", st.st_dev, &no_bytes, &no_entries, 1000, &stop);
  TEST_ASSERT_TRUE(no_entries == 0);
  const struct timeval old[2] = {{1000000000, 0}, {1000000000, 0}};
  TEST_ASSERT_TRUE(utimes((s.base + "/outside/t/b.txt").c_str(), old) == 0);
  const std::string src = s.base + "/outside/t";
  struct stat dst {};
  lstat(s.root.c_str(), &dst);
  tree::Walk w;
  w.dev = st.st_dev;
  uint64_t copied = 0;
  w.progress = [&](uint64_t n) { copied += n; };
  std::string made;
  TEST_ASSERT_TRUE(tree::copy_tree(w, src, s.root, dst, "t", false, &made) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/t" && copied == 7 && w.skipped == 1);
  TEST_ASSERT_TRUE(get(s.root + "/t/d/a.bin") == "12345" && get(s.root + "/t/b.txt") == "xy");
  TEST_ASSERT_TRUE(!exists(s.root + "/t/etc") && executable(s.root + "/t/d/a.bin"));
  struct stat copy_st {}; /* the copy keeps the source's date */
  TEST_ASSERT_TRUE(stat((s.root + "/t/b.txt").c_str(), &copy_st) == 0 &&
                   copy_st.st_mtime == 1000000000);
  /* never over an existing name; rename picks "t (2)" */
  TEST_ASSERT_TRUE(tree::copy_tree(w, src, s.root, dst, "t", false, &made) == Err::Exists);
  TEST_ASSERT_TRUE(tree::copy_tree(w, src, s.root, dst, "t", true, &made) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/t (2)");
  /* delete counts entries */
  uint64_t removed = 0;
  tree::Walk del;
  del.dev = st.st_dev;
  del.count_removed = true;
  del.progress = [&](uint64_t n) { removed += n; };
  TEST_ASSERT_TRUE(tree::remove_tree(del, s.root, dst, "t") == Err::None);
  TEST_ASSERT_TRUE(removed == 4 && !exists(s.root + "/t"));
  return 0;
}

namespace fzip = web::files_zip;

/* A zip of @entries (name, data; a name ending in '/' is a folder) at @path. */
bool make_zip(const std::string &path, const std::vector<std::pair<std::string, std::string>> &entries) {
  mz_zip_archive z {};
  if (!mz_zip_writer_init_file(&z, path.c_str(), 0))
    return false;
  bool good = true;
  for (const auto &[name, data] : entries)
    good = good && mz_zip_writer_add_mem(&z, name.c_str(), data.data(), data.size(), MZ_NO_COMPRESSION);
  good = good && mz_zip_writer_finalize_archive(&z);
  mz_zip_writer_end(&z);
  return good;
}

/* Replaces every @from in file @path by @to (same length): names miniz's
   writer refuses (absolute, backslash) patched in after. */
void patch(const std::string &path, const std::string &from, const std::string &to) {
  std::string bytes = get(path);
  for (size_t at = bytes.find(from); at != std::string::npos; at = bytes.find(from, at + 1))
    bytes.replace(at, to.size(), to);
  put(path, bytes);
}

int test_zip_entry_paths() {
  std::string rel;
  TEST_ASSERT_TRUE(fzip::entry_path("a/b.txt", &rel) && rel == "a/b.txt");
  TEST_ASSERT_TRUE(fzip::entry_path("dir/", &rel) && rel == "dir");
  TEST_ASSERT_TRUE(fzip::entry_path("win\\x.txt", &rel) && rel == "win/x.txt");
  TEST_ASSERT_TRUE(!fzip::entry_path("../evil", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("a/../../evil", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("..\\evil", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("/etc/passwd", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("\\abs", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("a//b", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("./a", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path("x.ak-part", &rel));
  TEST_ASSERT_TRUE(!fzip::entry_path(std::string(256, 'a'), &rel));
  /* the plan: duplicates, a file where a folder goes, links skipped, sizes summed */
  auto item = [](const char *n, uint64_t size = 1, bool dir = false) {
    fzip::Item it;
    it.name = n;
    it.size = size;
    it.dir = dir;
    return it;
  };
  fzip::Plan p = fzip::plan({item("d/", 0, true), item("d/a", 3), item("b", 4)});
  TEST_ASSERT_TRUE(p.error.empty() && p.bytes == 7 && p.paths.size() == 3);
  TEST_ASSERT_TRUE(!fzip::plan({item("a"), item("a")}).error.empty());
  TEST_ASSERT_TRUE(!fzip::plan({item("a"), item("a/b")}).error.empty());
  TEST_ASSERT_TRUE(!fzip::plan({item("a/b"), item("a")}).error.empty());
  TEST_ASSERT_TRUE(!fzip::plan({item("ok"), item("../x")}).error.empty());
  TEST_ASSERT_TRUE(!fzip::plan({item("a", UINT64_MAX), item("b", 2)}).error.empty());
  fzip::Item secret = item("s");
  secret.encrypted = true;
  TEST_ASSERT_TRUE(!fzip::plan({secret}).error.empty());
  fzip::Item link = item("l");
  link.link = true;
  p = fzip::plan({link, item("f", 2)});
  TEST_ASSERT_TRUE(p.error.empty() && p.skipped == 1 && p.paths[0].empty() && p.bytes == 2);
  return 0;
}

/* Create zip, then unpack it: same tree back, never over a name, the temp
   file gone, a link skipped. */
int test_zip_round_trip() {
  Sandbox s;
  mkdir((s.root + "/t").c_str(), 0777);
  mkdir((s.root + "/t/d").c_str(), 0777);
  mkdir((s.root + "/t/empty").c_str(), 0777);
  put(s.root + "/t/d/a.bin", std::string(200000, 'x'));
  put(s.root + "/t/b.txt", "xy");
  put(s.root + "/c.png", "png!");
  TEST_ASSERT_TRUE(symlink("/etc", (s.root + "/t/etc").c_str()) == 0);
  struct stat dir_st {};
  lstat(s.root.c_str(), &dir_st);
  tree::Walk w;
  uint64_t read = 0;
  w.progress = [&](uint64_t n) { read += n; };
  std::string made, why;
  /* the zip goes into the folder it zips: its own temp file is left out */
  TEST_ASSERT_TRUE(fzip::zip_tree(w, {s.root + "/t", s.root + "/c.png"}, s.root, dir_st, "t.zip", false, &made, &why) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/t.zip" && read == 200006 && w.skipped == 1);
  TEST_ASSERT_TRUE(fzip::zip_tree(w, {s.root + "/t"}, s.root, dir_st, "t.zip", false, &made, &why) == Err::Exists);
  TEST_ASSERT_TRUE(!exists(s.root + "/t.zip.ak-part"));
  fzip::Plan p;
  TEST_ASSERT_TRUE(fzip::plan_file(s.root + "/t.zip", &p) == Err::None && p.bytes == 200006);
  tree::Walk u;
  TEST_ASSERT_TRUE(fzip::unzip_tree(u, s.root + "/t.zip", s.root, dir_st, "t", false, &made, &why) == Err::Exists);
  TEST_ASSERT_TRUE(fzip::unzip_tree(u, s.root + "/t.zip", s.root, dir_st, "t", true, &made, &why) == Err::None);
  TEST_ASSERT_TRUE(made == s.root + "/t (2)");
  TEST_ASSERT_TRUE(get(made + "/t/d/a.bin") == std::string(200000, 'x') && get(made + "/t/b.txt") == "xy");
  TEST_ASSERT_TRUE(executable(made + "/t/d/a.bin") && executable(made + "/c.png"));
  TEST_ASSERT_TRUE(get(made + "/c.png") == "png!" && exists(made + "/t/empty") && !exists(made + "/t/etc"));
  /* cancelled: nothing stays */
  const std::atomic<bool> stop{true};
  tree::Walk c;
  c.cancel = &stop;
  TEST_ASSERT_TRUE(fzip::unzip_tree(c, s.root + "/t.zip", s.root, dir_st, "x", false, &made, &why) != Err::None);
  TEST_ASSERT_TRUE(made.empty() && !exists(s.root + "/x"));
  TEST_ASSERT_TRUE(fzip::zip_tree(c, {s.root + "/t"}, s.root, dir_st, "y.zip", false, &made, &why) != Err::None);
  TEST_ASSERT_TRUE(made.empty() && !exists(s.root + "/y.zip") && !exists(s.root + "/y.zip.ak-part"));
  return 0;
}

/* Zip-slip: an archive naming "../", an absolute path or a backslash escape
   is refused whole before anything is written; a damaged one too. */
int test_zip_slip() {
  Sandbox s;
  struct stat dir_st {};
  lstat(s.root.c_str(), &dir_st);
  const std::string zip = s.base + "/outside/evil.zip";
  const std::vector<std::pair<std::string, std::string>> cases[] = {
      {{"ok.txt", "1"}, {"../escaped.txt", "x"}},
      {{"ok.txt", "1"}, {"a/../../escaped.txt", "x"}},
      {{"ok.txt", "1"}, {"Xtmp/escaped.txt", "x"}},   /* patched to "/tmp/escaped.txt" */
      {{"ok.txt", "1"}, {"Y..Yescaped.txt", "x"}},    /* patched to "\\..\\escaped.txt" */
  };
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i) {
    TEST_ASSERT_TRUE(make_zip(zip, cases[i]));
    if (i == 2)
      patch(zip, "Xtmp/", "/tmp/");
    if (i == 3)
      patch(zip, "Y..Y", "\\..\\");
    tree::Walk w;
    std::string made, why;
    TEST_ASSERT_TRUE(fzip::unzip_tree(w, zip, s.root, dir_st, "evil", false, &made, &why) == Err::BadPath);
    TEST_ASSERT_TRUE(why == "bad_zip" && made.empty() && !exists(s.root + "/evil"));
    TEST_ASSERT_TRUE(!exists(s.base + "/outside/escaped.txt") && !exists(s.root + "/escaped.txt"));
    TEST_ASSERT_TRUE(!exists("/tmp/escaped.txt"));
  }
  put(zip, "not a zip at all");
  tree::Walk w;
  std::string made, why;
  TEST_ASSERT_TRUE(fzip::unzip_tree(w, zip, s.root, dir_st, "evil", false, &made, &why) == Err::BadPath && why == "bad_zip");
  /* a zip whose data is broken (CRC): the half folder is removed */
  TEST_ASSERT_TRUE(make_zip(zip, {{"a.txt", std::string(1000, 'A')}, {"b.txt", "QQQQQQQQQQQQQQQQ"}}));
  patch(zip, "QQQQ", "QQQZ");
  fzip::Plan p;
  TEST_ASSERT_TRUE(fzip::plan_file(zip, &p) == Err::None); /* the list is fine */
  why.clear();
  TEST_ASSERT_TRUE(fzip::unzip_tree(w, zip, s.root, dir_st, "crc", false, &made, &why) == Err::BadPath);
  TEST_ASSERT_TRUE(why == "bad_zip" && made.empty() && !exists(s.root + "/crc"));
  return 0;
}

} // namespace

extern "C" int test_remote_files_suite(void) {
  int failures = 0;
  failures += onion_test_run("remote_files.names", test_names);
  failures += onion_test_run("remote_files.mounts_and_inside", test_mounts_and_inside);
  failures += onion_test_run("remote_files.split_parent", test_split_parent);
  failures += onion_test_run("remote_files.resolve_policy", test_resolve_policy);
  failures += onion_test_run("remote_files.numbered", test_numbered);
  failures += onion_test_run("remote_files.no_overwrite", test_no_overwrite);
  failures += onion_test_run("remote_files.search_filter", test_search_filter);
  failures += onion_test_run("remote_files.utf8_text", test_utf8_text);
  failures += onion_test_run("remote_files.parts", test_parts);
  failures += onion_test_run("remote_files.replace_file", test_replace_file);
  failures += onion_test_run("remote_files.links_are_entries", test_links_are_entries);
  failures += onion_test_run("remote_files.open_file", test_open_file);
  failures += onion_test_run("remote_files.target_checks", test_target_checks);
  failures += onion_test_run("remote_files.into_itself", test_into_itself);
  failures += onion_test_run("remote_files.swap_not_followed", test_swap_not_followed);
  failures += onion_test_run("remote_files.copy_tree", test_copy_tree);
  failures += onion_test_run("remote_files.no_at_calls", test_no_at_calls);
  failures += onion_test_run("remote_files.zip_entry_paths", test_zip_entry_paths);
  failures += onion_test_run("remote_files.zip_round_trip", test_zip_round_trip);
  failures += onion_test_run("remote_files.zip_slip", test_zip_slip);
  return failures;
}
