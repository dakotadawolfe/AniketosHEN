# NOTICE

AniketosHEN is a fork of **OnionHEN**
(<https://github.com/aydencharles/onionHEN>), which is itself derived from
**etaHEN** (<https://github.com/LightningMods/etaHEN>).

## Authorship

Most of the software in this repository was written before this fork, by:

- **麒麟/0xp0co** and the OnionHEN contributors — OnionHEN
  (<https://github.com/aydencharles/onionHEN>);
- **LightningMods** and the etaHEN contributors — etaHEN, the source base of
  OnionHEN;
- **John Törnblom** — elfldr and the PS5 payload SDK
  (<https://github.com/ps5-payload-dev>), on which the private loader and
  parts of the bootstrapper are built;
- **astrelsky** — libhijacker and libNidResolver;
- **buzzer-re** — NineS, from which `source/libNineS` is derived;
- **EchoStretch**, **sleirsgoevy** and contributors — kstuff-lite, embedded
  as `kstuff.elf`;
- **drakmor** — ShadowMountPlus (based on ShadowMount by VoidWhisper),
  embedded unmodified; and nanoDNS (<https://github.com/drakmor/nanoDNS>),
  from which x5Guard's built-in DNS (`source/util/source/x5guard_dns.cpp`,
  `x5guard_dns_service.cpp`) is ported;
- **ItsBlurf** — PoorDS4 (<https://github.com/ItsBlurf/PoorDS4>), from
  which DualShock 4 in PS5 games (`source/include/onion/ds4_bridge.hpp`,
  `source/ds4_agent`, `source/daemon/source/ds4_service.cpp`,
  `source/shellui/src/aniketos_shell/controller/ds4_source.cpp`) is ported;
  PoorDS4 is developed from **StonedModder**'s Ghostcontrol
  (<https://github.com/StonedModder/Ghostcontrol-PS5-USB-Controller-Patcher>);
- **X-F1REBALL-X** — HearBridge-PS5
  (<https://github.com/X-F1REBALL-X/HearBridge-PS5>), from which the
  Bluetooth headphones engine (`source/bt_audio`) is ported, with its
  contributors **ZiZc3** (MediaTek scan pause and USB pipe fix) and
  **jamesst20** (USB Bluetooth adapter path and Realtek ROM uploader, which
  follows Linux's `btrtl` driver);
- **kokke** — tiny-AES-c; **Jouni Malinen** — base64; **Vyacheslav Patkov** —
  hde64; **Ben Hoyt** — inih; **Dave Gamble** — cJSON; **Rich Geldreich** —
  miniz; **Igor Pavlov** — LZMA SDK; **Steve Reid**, **Brad Conte**,
  **Jeffrey Walton** — SHA-1/SHA-256; **Sean Barrett**, **Jeff Roberts**,
  **Jorge L. Rodriguez** — stb; **Miles Fogle** — msf_gif; the **Keystone**,
  **curl**, **OpenSSL**, **libpsl**, **zstd**, **zlib**, **BearSSL** and
  **isa-l_crypto** authors;
- **stupiditytries** — Kabuki (<https://github.com/stupiditytries/kabuki-ps5>),
  from which the ShellUI drawing kit (`source/shellui/include/aniketos_ui/kit`,
  `source/shellui/src/aniketos_ui/kit`: painted skins, the UI3 glass focus,
  system sounds, the layout backend) and the menus drawn with it are ported;
- **Zhi** — ZhiThemes (<https://github.com/itsRealZhi/ZhiThemes>),
  GPL-3.0-or-later with a GPLv3 section 7(b) attribution term (its notice is
  kept verbatim in `docs/licenses/ZhiThemes-NOTICE.txt`), from which Themes
  (`source/themes`, `source/shellui/src/aniketos_shell/rn_scripts/themes`,
  `source/shellui/src/aniketos_theme/themes`, the font-style mapping in
  `source/shellui/src/aniketos_theme/custom_font.cpp`, the focus-frame shape
  in `source/shellui/src/aniketos_theme/tiles/home_tiles.cpp`, the avatar
  crop in `source/shellui/src/aniketos_shell/system_ui/avatar_codec.c`, the
  particle dots in `source/shellui/src/aniketos_shell/home/home_particles.cpp`,
  `source/util/source/connect/api/themes*.cpp` and the Themes pages of the
  Connect site) are ported: **ZhiThemes by Zhi - modified for AniketosHEN**;
- the Uiverse.io authors **Admin12121**, **zanina-yassine** and
  **ashif_6672**, whose switch designs the toggle styles redraw.

Their copyright notices (`Copyright (C) … OnionHEN / LightningMods`, John
Törnblom's and those of the other third-party authors) remain in every source
file exactly as upstream published them. Every third-party component, its
license and its upstream are listed in
[THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md); the *Credits* section of
[README.md](README.md) and the Toolbox *About* page carry the lineage.

AniketosHEN does not claim authorship of that work.

## License

OnionHEN is distributed under the GNU General Public License, version 3
(see [LICENSE](LICENSE); the per-file headers say "either version 3, or (at
your option) any later version"). AniketosHEN is distributed under the same
terms. Components under `third_party/` and files that carry their own notice
(for example `source/include/ini.h`, BSD-3-Clause) keep their own licenses.

## Changes made by this fork

**This is a modified version of OnionHEN.** AniketosHEN's maintainers,
AlexZero and Andriushka.exe, have modified OnionHEN (as of its commit
`b23ffe6`, 2026-09-12) since 2026-10-02; this notice was last updated on
2026-11-13, and the Git history records the date of every change. As
required by section 5(a) of the GPL, the modifications are:

- The project is named AniketosHEN in user-facing text, logs,
  notifications, documentation, build output (`AniketosHEN.elf`) and
  container/service names.
- Persistent data moved from `/data/OnionHEN` to `/data/AniketosHEN`
  (and the `/user/data` view of each). A one-time, non-destructive import of
  an existing OnionHEN data directory was added
  (`source/libonion_platform/source/migrate.c`).
- The settings library reads OnionHEN's `config.ini` as a fallback and accepts
  OnionHEN's `show_onionhen_options` key as an alias of
  `show_aniketoshen_options`.
- The project's identity is defined in one place
  (`source/include/onion/distribution.h`).
- The bug-report address in the crash notification became a build-time setting
  instead of OnionHEN's issue tracker.
- An OnionHEN lineage line and project link were added to the Toolbox *About*
  page.

- A Shell Menu (L1+R3) and shell-appearance features were added, written by
  this fork's maintainer. The visual references they follow (Akari,
  Apparition) are listed in
  [docs/shell-menu.md](docs/shell-menu.md). One crit-daemon command (restart of the
  system interface) and a `[shell_menu]` settings section were added for them.

- Features added by the fork, most of them in the ShellUI module
  (`source/shellui`) and looked up by name at run time rather than by
  firmware offset:
  - Home screen: video or picture background, particles, clock, tile shapes,
    custom game icons and avatars, configurable Home tabs, an avatar status
    dot, and a top-bar entry on firmware the byte patch has no profile for;
  - the top-bar button's menu: Toolbox, package installation from `/data`
    and external drives, payloads, cheats, the Internet connection switch,
    unloading;
  - Shell Menu: menu styles, an optional native (PUI3) rendering, a hardware
    information page (masked console identifiers shown only after a
    confirmation), toggle-switch styles, system look options;
  - Payload Manager (catalog, installs, updates, Autostart) and the HEN
    Update Manager (GitHub release check with SHA-256 verification);
  - x5Guard: the PlayStation Network Blocker and its Diagnostics;
  - PIN lock for the Toolbox, the Shell Menu and the HEN button menu;
  - keyboard and mouse for games (`source/kbm_agent`, `source/libonion_kbm`),
    a mouse pointer for the system UI, the Visual Cheats Menu, controller
    tools, game Options menu entries, error reports;
  - fixes: the firmware version is derived from the version number, selection
    in the Shell Menu no longer resets when a live reading changes.
- Settings added to `source/libonion_settings` for the above, and strings in
  all fourteen languages of `source/i18n`.
- License texts and notices for third-party components were added
  ([THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md), `third_party/licenses/`,
  `third_party/keystone/`, `source/libhijacker/LICENSE.txt`); comment lines
  pointing to them were added to `ini.h`, `base64.c`, `aes.c` and `mc4/aes.h`.

- Automatic fitting of large animated avatars to a 256×256 GIF (192×192 or
  128×128 when the 150 KB cap requires it), cached under the avatar directory.
  Three unmodified upstream single-header libraries under `third_party/`
  implement it: `stb/stb_image.h` (public domain / MIT, Sean Barrett and
  contributors), `stb/stb_image_resize2.h` (public domain, Jeff Roberts and
  Jorge L. Rodriguez) and `msf_gif/msf_gif.h` (MIT or public domain, Miles
  Fogle).

- x5Guard's built-in DNS (Toolbox → x5Guard™ → Built-in DNS), a port of
  drakmor's nanoDNS 0.4 (GPL-3.0, commit `fc48a51`) into the util daemon:
  `source/util/source/x5guard_dns.cpp` and `x5guard_dns_service.cpp` carry its
  notice and say what was changed (stricter packet checks, a matcher that
  does not recurse, a Toolbox switch in place of a payload, a taken port
  reported and retried). No nanoDNS binary is embedded.

- Bluetooth headphones (Toolbox → System & Hardware → Bluetooth headphones),
  a port of X-F1REBALL-X's HearBridge-PS5 1.4.0 (GPL-3.0-or-later, commit
  `215abfc`) into the util daemon: every file under `source/bt_audio/engine`,
  `bt` and `a2dp` carries its notice. Changed: it runs on a thread of the
  util daemon behind a Toolbox switch instead of as its own payload, with
  the HEN's log, notifications and settings; its web page and server, Home
  tile, single-instance lock, backups, per-game sound profiles and debug
  traces are left out; the capture authid is taken for the open only and put
  back; its two volumes (the headset's and the software gain) are one volume
  in the Toolbox; its files moved to `/data/AniketosHEN/bt_audio`. No HearBridge
  binary and no adapter firmware is embedded.

- DualShock 4 in PS5 games (Shell Menu → Controller), a port of ItsBlurf's
  PoorDS4 0.2.0 (GPL-3.0-or-later, commit `aa568a5`): the files named above
  carry its notice. Kept: which controller calls of the game are answered
  and how (state and queued reads, controller information, trigger
  effects), how a DualShock 4 is told from a DualSense, what a sample
  becomes for a PS5 game and how a controller that drops out is bridged
  over. Changed: the controller is read by the HEN's own code in ShellUI
  instead of a thread injected into SceRemotePlay, and reaches the game as
  datagrams on the loopback interface instead of through a supervisor that
  copies memory between processes; the game side is an agent the daemon
  injects at every game start behind a Shell Menu switch, with the HEN's
  log and notification, instead of a payload that has to be sent and sent
  again after rest mode; a handle's user is asked from `scePadGetHandle`
  instead of read from libScePad's private client table by firmware
  profile, so no firmware-specific offset or code pattern is left. Left
  out: its loader and remote-syscall code, the status and stop payloads,
  the diagnostics files, the recovery button combination and the vibration
  relay (vibration does not work upstream either). No PoorDS4 binary is
  embedded.

- The Kabuki-style menus (Shell Menu → Sweety style, and the cheats menu), a
  port of stupiditytries' Kabuki (GPL-3.0-or-later): every file under
  `source/shellui/include/aniketos_ui/kit` and
  `source/shellui/src/aniketos_ui/kit`, and
  `source/shellui/src/aniketos_shell/shell_menu/sweety_layout.hpp`,
  `sweety_panel.inc` and `source/shellui/src/aniketos_shell/games/cheats_layout.inc`
  carry its notice. Kept: the painted skins, the console's UI3 glass focus
  through anchors in system mode, the system sounds played by name, and the
  idea of one layout drawn over a backend. Changed: the backend is our own
  `PuiBackend` on the HEN's ShellUI module, and every menu falls back to the
  console's own pop-up menu (and then to another style) when anything it
  needs is missing at run time. Left out: its payload, loader, daemon and
  broker. No Kabuki binary is embedded.

- **Changes made to ZhiThemes.** Themes (Shell Menu → Home Screen → Themes,
  and Console → Customize → Themes in Connect from PC & Phone) are a port of
  Zhi's ZhiThemes (GPL-3.0-or-later, upstream commit `d62582d`, 2026-11-12),
  modified for AniketosHEN in 2026-11 (first port 2026-11-12, editor, folders
  and the remaining Home parts 2026-11-13). ZhiThemes' licence requires the
  attribution "ZhiThemes by Zhi" in the start notification, the editor, the
  logs and the documentation (GPLv3 section 7(b); notice in
  `docs/licenses/ZhiThemes-NOTICE.txt`): AniketosHEN shows the line
  `ZhiThemes by Zhi - modified for AniketosHEN` in the notification shown when
  a theme starts, on every Themes page of the Connect site and the first line
  of its theme log, in the ShellUI log when Themes start, in the Toolbox
  *About* page, in this file, the README and `docs/themes.md`. Every file
  that contains ported ZhiThemes code carries Zhi's copyright notice and
  "Modified for AniketosHEN".
  - Not vendored: ZhiThemes' `theme.js`, `editor.html`, payload, native
    `zt_*` files, web servers (ports 4444/4445) and pictures are not in this
    repository or the release ELF. No ZhiThemes binary, image, font or
    ready-made theme is shipped (its `ui_empty_box.png`, CC BY 3.0, is not
    used).
  - Kept and ported: the `.ztheme` format (the line grammar and safe-value
    rules, block names, all of its fields with their stock values, the
    `TOKENS` block, packs with `theme.ztheme`, `zhitheme.json` and
    `assets/`), so themes stay import-compatible both ways
    (`source/themes/ztheme.cpp`, `fields.def`, `fields.cpp`,
    `theme_store.cpp`); ZhiThemes' folder, tile-choice and background-choice
    text and its picture names, read into AniketosHEN's personal layout
    (`source/themes/source/layout.cpp`, from the editor's `foldParse`).
  - Ported page-script looks (`source/shellui/src/aniketos_shell/rn_scripts/
    themes/`): games row, tabs and their pill, tile name, top-bar
    icons, clock place, hiding, text, game hub, Settings, Trophies, Options
    menu (`theme_runtime_js.inc`, `theme_home_js.inc`, `theme_apps_js.inc`);
    folders with their strip, title and launch from the strip
    (`theme_folders_js.inc`); tab icons, the tab group, the Power, Trophies and
    controller-battery buttons and the own focus layer of icons moved out of
    the top bar (`theme_bar_js.inc`); custom tile pictures, backgrounds and
    game order (`theme_tiles_js.inc`).
  - Ported native parts: the avatar crop
    (`aniketos_shell/system_ui/avatar_codec.c`), the per-style font mapping
    (`aniketos_theme/custom_font.cpp`), the particle dots' size and opacity
    rule (`aniketos_shell/home/home_particles.cpp`), the theme values on the
    native features (`aniketos_theme/themes/look_map.cpp`), the Power menu's
    rest, restart and turn-off calls (`aniketos_theme/themes/theme_actions.cpp`,
    from `zt_power.cpp`), and the focus frame's thickness, gap, corners and
    solid colour (`aniketos_theme/tiles/home_tiles.cpp` and
    `home_tiles_internal.hpp`, from `homeui_js_inject.cpp`).
  - Ported Connect parts: the pack layout and the SteamGridDB/motionbgs host
    checks (`source/util/source/connect/api/themes_pack.cpp`,
    `themes_web.cpp`, `themes_internal.hpp`); from the editor (`editor.html`):
    the field labels, the pages and their field lists, the Home preview and
    its element boxes, drag and group move, the layout manager with folders,
    the folder mosaics, the pictures workflow with its cropper and the
    SteamGridDB and motionbgs pickers, the icon window, the avatar maker with
    its GIF encoder and the code view
    (`source/util/assets/connect_site/js/tabs/console/themes.js` and
    `js/tabs/console/themes/`).
  - Changed: the theme scripts are injected by AniketosHEN's own script
    injector with their own crash marker and restart counter, not by a second
    hook, and each added Home part is switched off on its own after repeated
    errors; background, particles, avatar, font, panel and icon tint, focus
    frame and clock text are drawn by AniketosHEN's existing native Home
    features from the theme's values, which are kept in memory and never
    saved into `config.ini`; everything is found at run time by name, shape,
    test id or NID (no module numbers, field offsets or firmware tables; Zhi's
    focus-frame offset check was replaced by lookups by name); a theme
    never adds Home tabs (ZhiThemes' extra tabs are kept in the file but not
    applied); folders, game order and picture choices in one personal `layout.json` and
    the pictures in `/data/AniketosHEN/covers`, shared by all themes; themes
    live in `/data/AniketosHEN/themes` (ZhiThemes' own folder is only copied
    from, never changed); theme files may only point to media files of their
    kind and fonts must be real fonts; the editor is rebuilt in the Connect
    site's own components, applies changes only on Save & apply, and edits
    folders and tabs through AniketosHEN's own API; folder edits on the
    console are native rows of the Options menu; the Power menu's actions are
    log-only until they are switched on; sixteen `aniketos_*` fields for
    AniketosHEN features and a game order were added (marked ★ in the Themes
    UI, as is every other addition that ZhiThemes does not have).
  - Left out for now: fields that add other React elements to Home (footer,
    boxes, decorations, user label, logo, fake title, fake trophies and
    others), vertical tiles and the focused-tile shape, the animations, Home
    music, the `TOKENS` values, the in-Home ZhiThemes menu, the USB and
    `Install/` inbox, the sounds page and the debug panel; they are read and
    written back unchanged.

The kernel-side helpers, the cheat engine, the plugin runtime and the loaders
are as OnionHEN has them. Every OnionHEN name that was deliberately kept is
listed in [docs/aniketoshen-migration.md](docs/aniketoshen-migration.md).

## Embedded third-party binaries

- **ps5debug-NG 1.3.3** - <https://github.com/Pharaoh2k/ps5debug-NG>
  - License: GPL-3.0. The unmodified release ELF is downloaded, SHA-256
    checked and embedded; it starts only when its autoload is on.
- **PS5 Web File Manager v1.15b** - <https://github.com/owendswang/ps5-web-file-manager>
  - License: GPL-3.0. The unmodified release ELF is downloaded, SHA-256
    checked and embedded; it starts only when its autoload is on.
- **ShadowMountPlus 1.7beta12** - <https://github.com/drakmor/ShadowMountPlus>
  - License: GPL-3.0 (its own bundled notices are in
    `third_party/licenses/shadowmountplus/`)
  - The unmodified `shadowmountplus.elf` release asset is downloaded and
    SHA-256 verified at build time by `scripts/sync_dependencies.sh`, then
    embedded in the bootstrapper.
- **kstuff-lite** (commit `aaf921e`) - <https://github.com/EchoStretch/kstuff-lite>
  - `kstuff.elf` is built from the `third_party/kstuff-lite` submodule and
    embedded in the bootstrapper. Its loader is GPL-3.0-or-later; its payload
    has no published license (see below).

## Not affiliated

AniketosHEN is not endorsed by, or affiliated with, the OnionHEN or etaHEN
projects or Sony Interactive Entertainment.

## Maintainer

AniketosHEN is made and maintained by AlexZero and Andriushka.exe. The
welcome notification's "made by" line names both, and the Toolbox *About →
Find me on* page links AlexZero's channels; they are not a claim of authorship over the OnionHEN and etaHEN code,
whose authors are credited under *About → Credits → Lineage*, in the README
and above. OnionHEN's donation page, donor list, contributor list, tester
list and donation links were **removed** from the Toolbox and the README
because they describe OnionHEN, not this fork; they are in OnionHEN's own
repository. The images those pages used were removed as well.

## Payload Center catalog

The default Payload Center catalog is published from this repository as
`payloads.json` and `icons.json`. It lists upstream payload releases; the
catalog and the payload binaries it lists remain the work of their respective
authors and are not part of this repository (except where a project is also
embedded as a plugin). This project only reads the catalog and downloads the
payloads the user selects.

The Payload Center client code added by this fork is distributed under the same
GNU GPL v3-or-later terms as the rest of AniketosHEN. The remote payloads are
covered by their own licenses; check each payload's project page before
redistributing it.

