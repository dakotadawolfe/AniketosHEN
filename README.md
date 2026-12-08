<p align="center">
  <img src="assets/logo.png" alt="AniketosHEN" height="128" width="128"/>
</p>

<p align="center">
  <b>AniketosHEN</b><br/>
  An all-in-one HEN and Toolbox for PlayStation 5<br/>
  <sub>A fork of <a href="https://github.com/aydencharles/onionHEN">OnionHEN</a>
  by 麒麟/0xp0co and contributors. Everything added on top of OnionHEN is by
  AlexZero, Andriushka.exe and the original authors credited below — see <a href="#credits">Credits</a>,
  <a href="NOTICE.md">NOTICE</a> and <a href="#name-and-redistribution">Name and redistribution</a></sub>
</p>


<p align="center">
  <b><a href="https://git.etawen.dev/Alex0/AniketosHEN/releases/latest">Download</a></b>
  ·
  <b><a href="#features">Features</a></b>
  ·
  <b><a href="#shell-menu">Shell Menu</a></b>
  ·
  <b><a href="#run">Run</a></b>
  ·
  <b><a href="#build">Build</a></b>
  ·
  <b><a href="#configuration">Configuration</a></b>
  ·
  <b><a href="#coming-from-onionhen">Coming from OnionHEN</a></b>
  ·
  <b><a href="#credits">Credits</a></b>
  ·
  <b><a href="#name-and-redistribution">Name</a></b>
</p>

---

<p align="center">
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-GPLv3-blue.svg" alt="license"/></a>
  <img src="https://img.shields.io/badge/Platform-PlayStation%205-003791?style=flat&logo=playstation" alt="PlayStation 5"/>
  <img src="https://img.shields.io/badge/C-00599C?style=flat&logo=c&logoColor=white" alt="C"/>
  <img src="https://img.shields.io/badge/C++-00599C?style=flat&logo=cplusplus&logoColor=white" alt="C++"/>
  <img src="https://img.shields.io/badge/Build-CMake-064F8C?style=flat&logo=cmake" alt="CMake"/>
</p>

<p align="center">
  AniketosHEN is a modular payload stack for the PS5. One entry ELF prepares
  the system, injects a ShellUI Toolbox and the Aniketos Shell Menu,<br/>and then
  runs overlays, cheats, payloads, plugins and background services.
</p>

<p align="center">
  <img src="assets/screenshot_01.png" alt="AniketosHEN on the Home screen: the custom tabs and the stats overlay"/>
</p>

<p align="center">
  <img src="assets/screenshot_02.png" alt="The HEN button menu: HEN Toolbox, Install packages, Payloads, Internet connection, Unload HEN"/>
</p>

<p align="center">
  <img src="assets/screenshot_03.png" alt="AniketosHEN Toolbox"/>
</p>

<br>

# Features

AniketosHEN is a practical homebrew stack for jailbroken PS5 consoles. It keeps
OnionHEN's feature set, stores its data under its own name, takes over an
existing OnionHEN installation, and adds a large set of features of its own.

### From OnionHEN

- **ShellUI Toolbox** — a settings page injected into the PS5 ShellUI
- **System preparation** — raise privileges, remount filesystems, and block the update partition
- **fSELF / fPKG** - bundled kstuff for homebrew SELF / PKG; embedded as a fallback and off by default, can be enabled in the Toolbox or `[kstuff] autoload=true`
- **Plugin runtime** — discovers, validates, starts, stops, and removes descriptor-bearing plugin ELFs
- **Game overlay** — an in-game bar for FPS, CPU, GPU, RAM, fan, temperatures, and network info
- **Cheat engine** — local JSON, SHN (also named `.xml.shn`), MC4 and ShnExt files that can be toggled at runtime, plus an online cheat catalog sync
- **Remote Play pairing** — enable the native PS5 Remote Play service, generate a pairing PIN, register a client, save the details to USB
- **Console tools** — account activation, Blu-ray license activation, external HDD, Title IDs, fan control, shortcuts, NP environment, Rest Mode delay and game options
- **App jailbreak** — allowlisted homebrew can ask the daemon for extra privileges through a sandbox FIFO
- **SPRX loader** — the daemon loads `.sprx` / `.prx` modules into games when they start and starts `.elf` plugins beside them, from the per-game folders in `pluginloader/`; it also reads `sprx/catalog.ini` and GoldHEN-style `plugins.ini` files (`/data/AniketosHEN/plugins.ini`, and `/data/GoldHEN/plugins.ini` if present) that map title IDs to plugin paths ([docs/sprx-loader.md](docs/sprx-loader.md)); see [Game plugins](#game-plugins)
- **Resilient runtime** — the critical daemon and utility daemon run apart; the main daemon can restart the utility
- **Shared configuration** — the Toolbox and daemons use one versioned `config.ini`
- **Toolbox in 14 languages**
- **External plugins** - FTP server, ShadowMount+ and DPI v2 as optional OnionHEN plugins (see [Run](#run)); ShadowMount's built-in autoload is off by default and can be enabled from Payload Manager → Included Payloads

### Added by AniketosHEN

- **Aniketos Shell Menu** — an overlay menu on the home screen (**L1 + R3**) with four menu styles; see [Shell Menu](#shell-menu)
- **System look customization** — global colour theme, system background, focus outlines, interface panels, toggle-switch styles and a custom system font
- **Themes** (off by default) — ZhiThemes by Zhi - modified for AniketosHEN: themes for Home, the game hub, Game Library, Settings, Trophies and Media in [ZhiThemes](https://github.com/itsRealZhi/ZhiThemes)' `.ztheme` format, ported into AniketosHEN, with folders, your own tile pictures and a live Home preview editor in Connect from PC & Phone; see [Themes](#themes)
- **Home screen customization** — video or picture background with effects and PlayStation particles, clock and date, circular or rounded game tiles, custom (also animated GIF/WebP) game icons, custom (also animated GIF/WebP) account avatar, avatar status dot
- **Payload Manager** - installed payloads, a curated online catalog with icons, categories, search, installs and updates over HTTPS, included payloads (kstuff, ShadowMountPlus, ps5debug-NG, PS5 Web File Manager) and an Autostart list you rearrange in place; see [docs/payload-center.md](docs/payload-center.md)
- **HEN Update Manager & Launcher** - checks the AniketosHEN releases on git.etawen.dev for a newer build at boot (on by default, once per version), downloads it with a mandatory SHA-256 and signature check, and the downloaded build starts the next time you load AniketosHEN, whatever loader you use; see [docs/update.md](docs/update.md)
- **Y2JB Launcher install** - on the same page, **Install Aniketos Hen & Y2JB Launcher** downloads Y2JB's setup payload to `/data/AniketosHEN/launcher/`, checks its size and SHA-256 and runs it once, which installs the launcher that starts AniketosHEN from YouTube; it needs YouTube installed and a firmware from 4.03 to 13.60, and the web page's Console tab shows the same card and an orange **Launcher available** prompt
- **Connect from PC & Phone** — a web server on the console with its address and a QR code to scan; see [Connect from PC & Phone](#connect-from-pc--phone)
- **HEN button menu** — the top-bar button now opens a menu: HEN Toolbox, package install from `/data` and USB, payloads, cheats, Internet connection switch, unload; the button also appears on firmware the byte patch has no profile for
- **Home tabs** - Games, Media and up to two custom tabs, all renameable and each with a system glyph icon; show, hide, reorder and delete custom tabs, L1/R1 step through every visible tab in the bar's order, and copy or move titles between tabs from a game's Options menu
- **Game Options menu** — Cheats, trophy unlock, **Copy / Move** and **Hide App** on a game's or app's Options menu, with a Hidden apps page that brings hidden tiles back
- **Game Information** — more rows on a game's Information screen (Title ID, Content ID, SDK version, mount path…)
- **Keyboard & mouse for games** (experimental) — play any PS5 game with a USB keyboard and mouse mapped to DualSense input ([docs/kbm.md](docs/kbm.md))
- **Mouse pointer for the system UI**, and a glyph key and emoji on the system keyboard
- **Visual Cheats Menu** — the running game's cheats in a menu over the game (**L1 + L3 + R3**)
- **Controller tools** — light bar colours and animations, player lights, vibration test, console sound mirrored to the DualSense speaker
- **DualShock 4 in PS5 games** (off by default) — a wireless DualShock 4 as the controller of PS5 games; see [DualShock 4 in PS5 games](#dualshock-4-in-ps5-games)
- **Console tools** — power LED colour, buzzer, live hardware information, fan threshold from the Shell Menu
- **Bluetooth headphones** (off by default) — the console's game and system sound on any Bluetooth headphones, earbuds or speaker, paired and connected from the Toolbox; see [Bluetooth headphones](#bluetooth-headphones)
- **Error reports** — failed starts, crashes and failed imports are kept, scrubbed of IDs, and can be sent to the publisher's relay
- **x5Guard™** — AniketosHEN's blockers, System UI Dumper and diagnostics: its PlayStation Network Blocker (on by default) stops every PSN sign-in, connection and system update attempt and names what it stopped in a top banner, the Built-in DNS (off by default) keeps PlayStation's servers unreachable without the separate nanoDNS payload, the System UI Dumper saves the PS5's own interface apps (never games) for developers, and Diagnostics reports what broke on a firmware; see [x5Guard™](#x5guard)
- **PIN lock** (off by default) — a PIN before the Toolbox, the Shell Menu and the HEN button menu open, for consoles children use; see [PIN lock](#pin-lock)
- **Debug toggles** — the system's DevKit/TestKit info overlay and the "expired" banner
- **Translations** — the Shell Menu, keyboard & mouse, Payload Manager, HEN Update Manager and the other new pages in all 14 language catalogs

AniketosHEN does not include a kernel exploit. The first hop still needs an
external `elfldr` on **9021**. After that, AniketosHEN starts its own private
loader on **9020** for later ELF and user-payload launches.

<br>

# Shell Menu

The Aniketos Shell Menu is AniketosHEN's own overlay menu, drawn inside the PS5
system interface. It is opened and closed with **L1 + R3** on the home screen.
While a game or an application is in the foreground it stays closed and the
shortcut is ignored, so it never takes input away from a title.

**Controls:** D-pad up/down moves, left/right changes a value, **Cross**
selects, **Circle** goes back and closes the menu from its first page. Changes
apply at once and are written to `config.ini` (the `[shell_menu]` section; the
Fan and Performance OSD pages write `[cooling]` and `[overlay]`). Nothing in the menu modifies a system
file: every effect is applied to the running interface and is gone when
AniketosHEN is unloaded.

The first page has one row per area:

| Page | What it contains |
|---|---|
| **Console** | *Console information* (name, model, masked serial / IDPS / PSID shown only after a confirmation, firmware, kernel, processor and clocks, disc drive, swap, RAM, disk, uptime, IP), *Hidden apps* (bring back apps hidden with *Hide App*; *Filter hidden apps* switches the Home filter off without emptying the list), *Power* (Rest Mode, reboot, power off), *Fan* (manual temperature threshold, with CPU/SoC temperature and fan duty), *Power light* (white, blue, orange), *Buzzer* |
| **Controller** | Light bar colour and a second colour for pulses, brightness, animations (breathing, pulse, rainbow, fast spectrum, neon wave), player lights, vibration test and strength, console sound mirrored to the DualSense speaker with volume, DualShock 4 in PS5 games, restore |
| **Home screen** | *Themes* (ZhiThemes by Zhi - modified for AniketosHEN; see [Themes](#themes)) · *Background*: looping video (with optional sound), still picture, effects (dim, haze, vignette, edges), PlayStation-symbol particles and their count, optionally behind Settings and system screens too · *Clock and date* · *Tabs* (Games and Media names and icons, up to two custom tabs that can be created, renamed, shown or hidden, reordered and deleted) · *Game tiles* (circular, corner rounding, custom game icons) · *Profile* (custom avatar, status dot) |
| **System look** | Global theme (one colour and animation for every themed surface), system background, focus outlines, interface panels, system icon colour (Home screen; not yet supported on Settings screen icons), toggle-switch style (Indicator, Classic, Metal, Skull, Indicator Light or the system's own), HEN button icon in Home's top bar (the AniketosHEN logo, or a toolbox icon in the system's own style like Search and Settings beside it), custom font |
| **Overlays** | *Home Screen OSD* (frame rate, viewport, CPU/SoC temperature, fan, RAM used and free, disk, system software, uptime, IP; refresh rate, FPS precision, size, units, corner) and the in-game *Performance OSD* (FPS, CPU per core, GPU, memory, fan, IP; background, position) |
| **Keyboard** | Mouse control of the system UI, glyph key and emoji on the system keyboard |
| **Debug** | DevKit/TestKit System Info overlay, "expired" banner |
| **Shell Menu look** | Menu style — **Apparition** (default), **Akari**, **Anomaly**, **Kabuki** (a Kabuki-style card with an icon rail, the console's glass focus and sounds) or **Modern Aniketos** (a tall card with round area tabs, a *Now* tab with the running game and payload updates, quick tiles for the Toolbox, Payload Center, search, interface restart and cheats, and a glowing focus outline; it keeps its own typography, so the text size, width and font weight rows are not shown for it) — light or dark mode, colours, gradient, colour animation, menu motion (easing), border, scale, width, position, text, opacity, L1+R3 hint |
| **AniketosHEN** | PS5 customization master switch (turn the whole look back to stock while keeping the settings), refresh home, restart the system interface, restore default settings, unload AniketosHEN |

Every colour is chosen with one colour slider: a rainbow track with white at
its end, moved with left and right; **Square** switches it between hue,
brightness and saturation.

Media go in these folders (videos also in `AniketosHEN/videos` on a USB drive):

```text
/data/AniketosHEN/ShellUI/videos/      .mp4 / .m4v, H.264
/data/AniketosHEN/ShellUI/background/  pictures
/data/AniketosHEN/ShellUI/particles/   particle pictures
/data/AniketosHEN/ShellUI/avatars/     avatar pictures, GIF or WebP
/data/AniketosHEN/ShellUI/icons/       game icons, <TITLEID>.gif / .webp / .png / .jpg
/data/AniketosHEN/fonts/               .otf / .ttf system fonts
```

**Custom game icons** (Shell Menu > Home screen > Game tiles): put a picture
named after the game's title id in `/data/AniketosHEN/ShellUI/icons/`, for
example `PPSA01234.gif` or `CUSA00001.png` (GIF, WebP, PNG or JPG; with
several for one game, GIF wins, then WebP, PNG, JPG). The game's tile shows it
in place of its own icon; an animated GIF or WebP plays only while Home is on
screen and the tile is visible, and holds still elsewhere. Square pictures of
256x256 or less work best; a larger GIF is shrunk once into `icons/cache/`,
and an animation over 300x300, 150 frames or 16 MB decoded shows still. At
most six icons play at once. A file that cannot be shown leaves the game's own
icon. The icons are only shown while AniketosHEN runs; the system's icons are
never changed.

Implementation notes, kill-switch files, the profiler and the performance
measurements are in [docs/shell-menu.md](docs/shell-menu.md).

<br>

# Run

### Requirements

1. A jailbroken PS5
2. An external [PS5 `elfldr`](https://github.com/ps5-payload-dev/elfldr) listening on port **9021** for the first hop

### Load AniketosHEN

1. Run the kernel exploit and start the external `elfldr` service.
2. Send `AniketosHEN.elf` through the loader your exploit host provides.
3. Wait for the utility daemon and the main daemon. When their autoload is enabled, `kstuff` and ShadowMountPlus start between them in that order (with a 2-second pause after `kstuff`). On a new install both are off and can be enabled in **Payload Manager → Included payloads** or with `[kstuff] autoload=true` / `[shadowmount] autoload=true`; a `config.ini` from before they became optional keeps them on. A `kstuff` that is already running (from the exploit chain or a kstuff payload) counts as loaded, and ShadowMountPlus waits for a `kstuff` payload from your autostart when the built-in one is off. Neither starts twice.
4. Use the **HEN** button on Home, or open PS5 Settings and enter the AniketosHEN Toolbox.

If a start crashed the system interface and AniketosHEN never came up, just
send it again: the stuck start is unloaded (the system interface restarts once)
and AniketosHEN loads in about 1.5 minutes. With AniketosHEN running normally,
a second send is still refused.

Startup is sequential. After the first hop, AniketosHEN uses its own
`onion_elfldr.elf` on port **9020** and keeps **9021** only as a fallback.

```text
AniketosHEN.elf → bootstrapper → onion_elfldr.elf (:9020) → util.elf → kstuff.elf → shadowmountplus.elf → daemon.elf → Toolbox
```

External plugins are discovered and started by the daemon after `kstuff` is
ready.

The Toolbox goes into ShellUI only while no game or app is running: loaded
with a game open, AniketosHEN shows a notice and loads the Toolbox once the
game is closed (also after rest mode or a ShellUI restart). Autostart payloads
and a late ShadowMountPlus wait for the Toolbox (up to 45 seconds), so they
never start while it is being loaded.

### Toolbox

The Toolbox opens with three direct entries, **HEN Update Manager & Launcher**,
**Payload Manager** and **Connect from PC & Phone**, followed by the groups: Content Install & Management
(Package Installer, Add-on Content Manager, Plugins), Game Tools, Account &
Remote Play, Monitoring & Display, System & Hardware, Preferences, Advanced
Debug and About.

### PIN lock

**Toolbox → Preferences → PIN lock** sets, changes or removes a PIN of 4 to
8 digits (changing or removing it asks for the current one). Once a PIN is
set, opening the Toolbox (from PS5 Settings, a shortcut or the HEN button),
the Shell Menu (**L1 + R3**) or the HEN button menu first asks for it with the
system's own prompt. A wrong PIN keeps them locked; the Toolbox then shows only
an **Enter PIN** row, and Back still leaves it. The right PIN keeps them open
until rest mode, another user takes over, or 10 minutes pass without opening a
Toolbox page or one of the menus. Progress pages of work already started are
never locked, and the rest of PS5 Settings is never affected. The in-game
Visual Cheats Menu is not locked.

Only a salted SHA-256 hash of the PIN is kept, in `/data/AniketosHEN/pin_lock`.
Forgot the PIN? Delete that file over FTP, or put an empty file named
`no_pin_lock` on the first USB drive (`/mnt/usb0`): while it is plugged in the
lock is off, and **Set or change PIN** / **Remove PIN** work without the old
PIN.

### Connect from PC & Phone

**Toolbox → Connect from PC & Phone** starts a small web server on the
console. The page shows the address (`http://<network name>.local:<port>/`)
in big type with the console's IP address under it and a QR code to scan with
a phone, the server's state (off, running, port in use, no network) and its
rows: a **Web server** switch, then **Access** (PIN and Access without
approval, off by default; see below), **Devices** (Device expiry: 7, 30, 90 or
365 days, or never; 30 days by default; the paired browsers with the X and
Revoke all; green when one was online in the last five minutes, red when none
is), **Discord** (Rich Presence, what it shows, hidden games) and **Advanced**
(Port 1024 to 65535, default 5055; 9020, 9021, 9047 and 9048 are AniketosHEN's
own; Network name). The `.local` name stays the same when the router gives
the console a new IP address, so a bookmark or a home-screen icon keeps
working. **Network name** is empty by default (automatic: `ps5-` and the
console's name); your own may use a-z, 0-9 and `-` (not first or last), up to
40 characters. While the server is not running the card shows the IP address.

The console's web page is a remote control for AniketosHEN, with five tabs
(top bar on a computer, with Settings and Power at its right end and the live
readings in a small bar at the bottom; bottom bar on a phone, the readings under
the title), updated live while it is open. It speaks the language AniketosHEN
uses (the Toolbox language, or the console's); **Settings & About → Language**
picks another one for that browser. Every tab but Console carries the Home
particles as a light band under the title, full width and dissolving with the
Console hero's own cloud; Files stops above its storage band and Logs keeps a
shorter one, so the same Home look runs through the page without getting in the
way:

- **Console**: model, firmware, IP address and which AniketosHEN parts run
  under the AniketosHEN version; a pencil on the Home look at the top picks
  the Home background (video, picture or none, and the particles) from the
  Shell Menu's choices or uploads a new file, and the TV changes with it; the
  running game on its own background picture with its frame rate; the update
  button next to the version (check, download with progress and restart to
  finish), the launcher card with an orange **Launcher available** prompt when
  it can be installed, and a power button (Rest Mode, restart and power off); the
  **Console**, **Customize**, **Overlay** and **Misc** sections open the Shell
  Menu's own pages right there (console information, hidden apps, power, fan,
  power indicator, buzzer; Home screen and system look; Home and in-game
  overlays; controller, keyboard, debug), next to pages for live readings
  (temperatures, fan, memory, storage), AniketosHEN and console details:
  serial number, console IDs, MAC address,
  console name and account only after you choose **Allow** on the PS5 (they
  hide again after 10 minutes); and **Games & apps**: your
  installed games, apps and homebrew with their icons, versions and sizes,
  search, filters (hidden ones too) and every detail of a title, to start one
  on the TV or close the one that runs.
- **Payloads**: run and stop payloads, send an `.elf` from the phone or PC
  (up to 64 MB, saved in `/data/AniketosHEN/payloads`), choose what starts with
  AniketosHEN and drag to set the order and delay, install and update from the
  catalog, add or remove catalog sources, and manage ELF plugins and game
  plugins.
- **Toolbox** and **Shell Menu**: every page and option of the Toolbox and the
  Shell Menu, in the console's language, changed exactly as on the console,
  including plugins' own settings pages, the cheat collection download and
  the update check with their progress, adding and deleting keyboard & mouse
  profiles, layers and bindings, and creating, renaming, giving an icon to
  (picked from a grid of the console's own glyphs) and deleting Home tabs.
  In the Shell Menu the menu's position is set by dragging it on a picture of
  the screen, the switch styles and fonts show a preview of each, the serial
  number shows after the same **Allow** as the Console tab, and every folder
  row (Home videos and pictures, avatars, game icons, particle pictures,
  fonts) takes an upload from the phone or PC into that folder, which the
  menu then lists. Toolbox rows that need the controller or the TV (the
  Toolbox PIN lock, capturing a key, Package Installer) say **On PS5**.
  The Shell Menu tab also shows a live preview of the menu as the TV draws
  it with the current style and colours; tapping a row moves the cursor there.
- **Files**: a file manager for internal storage and USB drives, with the
  system shown read-only: copy, move, rename, delete, new folders, search,
  upload and download with progress, create a zip from the chosen items and
  unpack a zip, previews of pictures, videos and text,
  an editor for text files (`.txt`, `.ini`, `.cfg`, `.json`... up to 1 MB),
  and shortcuts to the usual folders (packages, homebrew, the AniketosHEN
  folders, the folders of the Home screen look: background videos and
  pictures, particle pictures, profile pictures, game icons and fonts,
  installed games, other homebrew tools) and to a gallery of all
  PS5 screenshots and video clips. Nothing is
  overwritten: a taken name asks to keep both or skip; only the editor's
  Save replaces a file, and only when it did not change on the console
  meanwhile.
- **Logs**: AniketosHEN's log files, with a filter, follow mode, copy and save.

The page also lists the installed games and apps (PS5, PS4 and homebrew) with
their icons, versions, sizes and whether they are hidden on Home, and can start
one on the TV or close the game that runs (unsaved progress is lost, as with
**Close game** on the console).

The trophy sets of the signed-in user (PS5 and PS4 games, as the Trophies app
lists them) can be read with every trophy's grade, description, icon and
unlock time, hidden ones too, and unlocked or locked again from the web: a few
chosen trophies or the whole set (when unlocking, the platinum comes by itself
once the others are unlocked; when locking, it is locked first). The TV shows
one notification per job.

Save games: the page lists every user's PS5 and PS4 saves per game (name,
icon, slots, size, last change) and backs up one game, one user's games or
everything into `/data/AniketosHEN/saves/<date>/<user>/<TITLE>.zip` with
progress. A backup can be downloaded to the phone or PC, a `.zip` can be
uploaded back (checked first: only that game's save files), and a backup can
be restored or deleted. Save files are sealed for the console and the user
that made them, so a backup goes back only to the same user on the same PS5;
a game must not be running, the user must have saved the game once, and the
current save is backed up first (`-auto`) so a restore can be undone.
Restoring, uploading and deleting backups ask for the PIN or on the TV.

**Cheats** lists the installed games that have cheat files in
`/data/AniketosHEN/cheats` (with the version the files are for), and the
running game's cheats with switches that work at once, the same as the in-game
cheats menu (a switch moved on the TV shows on the page too). Cheats change the
running game's memory, so they can only be switched while that game runs and
for the version they were made for; every cheat is off again when the game
closes. The page also downloads the cheat collection.

**Memory Debugger** (in Games) finds a value in the running game's memory the
way Cheat Engine does: scan for a number (exact, greater, less, between, or an
unknown starting value), change it in the game, scan again for what changed,
increased or decreased, until one address is left. Kept addresses go into a
table where a value can be changed or frozen (exact, may only go up, may only
go down); the table can be exported and imported. The Memory view shows the
memory around an address as hex with a data inspector, and accepts addresses
such as `eboot+0x20` or `[0x10000]+8`; Find searches for byte patterns
(`48 8B ?? 05`), text and pointers, in the game's data unless another place
is chosen. **Pointer paths** finds chains of pointers that start in the game's
program or one of its libraries and end at an address: a table entry made from
one finds its value again after the game restarts, and so does an address
typed as `module+offset`. **Modules** lists the program and its libraries with
where they start and how big they are; addresses inside one are shown as
`libc.prx+0x2a000`. **Dump** saves the memory between two addresses (a module,
a region, any range up to 2 GB) to a file in `/data/AniketosHEN/memdbg/dumps`,
with a Download button; memory that cannot be read is zeros in the file.
Nothing is written to the game until a value is changed or frozen. It is for
single-player games only.

Packages and game images can be managed from the page too. It lists the
`.pkg` files the HEN button's **Install packages** sees (`/data`, `/data/pkg`
and the root of each USB drive and extended storage) with their names, title
IDs, versions, sizes and icons, and installs one exactly as that menu does
(the progress is in the console's Downloads). A package can be uploaded from
the phone or PC into `/data/pkg` (no size limit; the console needs the file's
size plus 1 GB free), downloaded by the console itself from an `http://` or
`https://` link (with progress and Cancel, then installed), or deleted from
the internal storage. Game images for ShadowMountPlus (`.ffpkg`, `.exfat`,
`.ffpfs`) are listed from the folders ShadowMountPlus scans (its own
`/data/shadowmount/config.ini` or its defaults), with whether each one is
mounted and the game inside; an uploaded image goes to its first internal
folder (by default `/data/homebrew`) and ShadowMountPlus mounts it by itself,
and an image can be deleted (a mounted one only after a second confirmation).

With a PIN set the page asks for it first; after five wrong tries it waits
before it lets you try again. Without a PIN, sending or running payloads,
turning on autostart or plugins, plugin settings, downloading an AniketosHEN
update, starting or closing a game, unlocking or locking trophies, restoring, uploading or deleting save backups, uploading, installing or deleting packages and images, deleting and power actions ask on the TV first (**Allow** / **Deny** on the
Home screen). **Access without approval** skips that question for every
browser: anyone on your network can then see the console's IDs and send or run
payloads without asking (a PIN, when set, is still asked for). Turning it on
asks you to confirm on the PS5, and only the PS5 can turn it on or off; the web
page shows it as **On PS5**. After the first **Allow**, the page pairs that
browser: it keeps the console name, account and console details readable until
**Device expiry**, also after a refresh or a HEN restart, while dangerous
actions still ask on the TV. **Toolbox → Connect from PC & Phone → Devices**
lists every paired browser (green when one was online in the last
five minutes, red when none is) and revokes one with its X or all together;
**Settings & About → Paired devices** does the same from the web page and can
forget this browser. Changing the PIN
forgets every browser. Only a salted hash of each browser's token is kept, in
`/data/AniketosHEN/connect/devices.json`. The page works best added to the phone's home screen, where it
opens like an app (Console → **Install the app** shows every step): on an
iPhone in Safari Share → Add to Home Screen → Add, on Android in Chrome the ⋮
menu (top right) → Add to Home screen → Install. The server is off by default; when you leave it on it starts again the
next time AniketosHEN loads. Anyone on your network can open the page while it
is on and no PIN is set. The QR picture is kept in
`/data/AniketosHEN/connect/`.

**Discord Rich Presence** (the last row of the page, off by default) shows the
game you play on your Discord profile, with its name and how long you have
been playing. It needs a PC on the same network running the Discord desktop
app and a companion app that asks the console what runs: AniketosHEN's own
([tools/discord-presence](tools/discord-presence/))
reads the name from the console (homebrew too) through the web page's API, so
**Web server** must be on as well; clients made for etaHEN's `discord_rpc`
work too (the console answers on TCP port 8000, which does not need the web
server). Turning it off stops port 8000 and tells the companion app to clear
your Discord status. Under it, **Show on Discord** chooses what your friends see:
*Game and trophies* (the game, its icon and version, your trophy progress such
as "🏆 34/78 · 45%" and, for about 20 seconds, the trophy you just unlocked),
*Game only*, or *Just "Playing on PS5"* (no name, picture or trophies).
**Hidden games** keeps chosen games (up to 20) at "Playing on PS5": pick them
with the switches the web page's Toolbox shows on this row; on the PS5 the row
shows how many are hidden and pressing it shows them all again. The console
leaves out what you hide before anything goes to the PC. For retail games the
companion app adds a "View on PlayStation Store" button.

### Themes

**ZhiThemes by Zhi - modified for AniketosHEN.** Themes are a port of
[ZhiThemes](https://github.com/itsRealZhi/ZhiThemes) by **Zhi**
(GPL-3.0-or-later) into AniketosHEN's own code: AniketosHEN reads and writes
ZhiThemes' `.ztheme` files and packs, so Zhi's and the community's themes load
here, and themes made here are written in the same format (ZhiThemes ignores
AniketosHEN's own `aniketos_*` fields). All credit for the theme engine, the
format and the editor goes to Zhi; what was changed is in
[NOTICE.md](NOTICE.md), and parts that are AniketosHEN's own and not in
ZhiThemes are marked **★**.

- **Shell Menu > Home Screen > Themes**: the **Themes** switch (off by
  default; needs *PS5 customization*), the theme in use, **Theme the game hub,
  Library, Settings, Trophies and Media ★** (on by default) and **Rebuild the
  Aniketos theme from my settings ★**. The first time Themes is on, your
  current look becomes a theme called *Aniketos*, and the themes of a ZhiThemes
  installation (`/data/ZhiThemes/Themes`) are copied, never moved, with their
  folders and tile pictures.
- **Connect from PC & Phone: Console > Customize > Themes**: list, apply,
  create, duplicate, rename, delete, import (`.ztheme` or a pack) and export
  (file or pack) themes, and the editor: a live 1920×1080 picture of Home
  drawn from the theme where you pick and drag elements, pages for the
  background, games row, top bar, game page, text and fonts, Settings and
  Trophies, a search over every field, the theme file as text, an avatar
  maker, and *Save & apply* (Home reloads once; nothing is sent before).
- **Layout** (personal, the same for every theme): your custom tabs ★ (with
  the theme's icon for each), the order of your games ★ and **folders**
  (drag games in, name, colour, place in the row, a picture or a mosaic made
  from their games). Folders can also be made, renamed and deleted from a
  game's Options menu on Home (**★ Add to folder** and the folder entries).
- **Pictures** (personal): your own square tile picture and game background
  per game (still pictures), uploaded or found on SteamGridDB (with your own
  key), shown while the theme has *Custom tiles* / *Custom backgrounds* on.
- A theme changes the games row, tabs (also as icons or with a tab group; it
  never adds tabs, the bar keeps your console's own), top-bar icons (moved
  icons get their own focus) and extra Power, Trophies and controller-battery
  buttons (the Power menu does not carry out its choices yet),
  tile name, clock place, what is hidden, text, the shape of the focus
  frame (thickness, gap, corners, solid or shimmering), the game hub, Settings,
  Trophies and the Options menu; the wallpaper, particles, avatar, font, panel
  and icon tint, focus colour and clock text are drawn by AniketosHEN's own
  Home features. Fields that add other new elements to Home (footer, boxes,
  logo, vertical tiles and others) are kept in the file but not applied yet.
- A theme never writes into `config.ini`: turning Themes off gives your own
  look back. An empty `/data/AniketosHEN/no_themes` keeps Themes off without
  deleting anything.
- Files: `/data/AniketosHEN/themes/` (`<Name>.ztheme` and `<Name>/wallpapers`,
  `icons`, `fonts`; `layout.json` for folders, game order and picture choices)
  and `/data/AniketosHEN/covers/` (your tile pictures and backgrounds).

Details, the format for theme makers and the differences from ZhiThemes are in
[docs/themes.md](docs/themes.md).

### Remote Play

Remote Play pairing is in **Toolbox → Account & Remote Play**. The current
account must already be activated; if it is not, AniketosHEN directs you to
*Account activation* in the same group. Once the account is activated,
AniketosHEN enables the Remote Play registry setting and displays the pairing
PIN. Enter that PIN in the official Remote Play client while the page is open.
The details can also be saved to a USB drive.

The feature provides pairing and registration only. Video streaming and client
transport remain handled by Sony's native Remote Play service.

### x5Guard™

x5Guard™ is AniketosHEN's guard: shields that stop actions which would cost
you the jailbreak. More shields will follow; the first one is the
**PlayStation Network Blocker**, switched in **Toolbox → x5Guard™** (on by
default).

The PlayStation Network Blocker stops:

- PSN sign-in from any screen: the Sign In buttons and links (PS Store,
  Explore, Trophies, profiles, Control Center and others) and the sign-in
  screen itself
- account linking and PSN sign-up prompts
- system update dialogs and "Update now" links, and System Feature Updates
- the automatic download and install switches for system updates
- system notifications inviting you to sign in or to update

Each time it stops something, a banner at the top of the screen (like the
"Remote Play connected" one) shows a yellow warning sign and **x5Guard™**, then what
was blocked, with the system's warning sound. **Guard alerts** turns the banner off; blocking goes on.
**Blocked since start** and **Last blocked** on the same page show how many
attempts it stopped since the HEN started and the last one. Every block is
also written to `/data/AniketosHEN/x5guard.log`.

**Diagnostics** (**Toolbox → x5Guard™ → Diagnostics**) shows how many system
parts AniketosHEN looked for and which ones it could not find on your
firmware. **Send reports automatically** (on by default, on the same page)
sends the report to the AniketosHEN team on its own whenever something new is
missing, so it can be fixed: the list of what is missing, with your firmware
and console model, with console IDs, IP addresses and user names removed. The
same problems are sent once, not at every start. Turn it off on that page and
nothing is sent; **Send report** sends it at once. It does not depend on
**Send error reports**. The report is kept in `/data/AniketosHEN/x5guard_diag.json`.

**System UI Dumper** (**Toolbox → x5Guard™ → System UI Dumper**, off by default) is for
developers and for reports about a new firmware. It saves the apps the PS5's own
interface is made of; games are never touched or copied. While **Save app bundles** is
on, each React Native app the system loads (Home, Control Center,
notifications, Settings and others) is saved once per version, decrypted and
readable, to `/data/AniketosHEN/dumps/rnps/<firmware>/`. Each file gets a
technical line in `index.txt` there (time, app, version, layout, format, SHA-1), and an
x5Guard™ banner at the top of the screen says what was saved. **Dump system apps now** turns saving on and
reloads Home, Control Center and the notifications so they are saved right
away; other apps (Settings, Trophies, Library and so on) are saved when you
open them while saving is on. The page shows the folder's size, and
**Delete saved bundles** empties it after you confirm. The files are the
system's own; they stay on your console and nothing is sent by itself.
**Send app dumps to the AniketosHEN team** asks the team's server which of
your saved bundles it still needs and uploads only those (with the firmware,
console model, app name, version and SHA-1), at most 60 per press; a
notification says how many were new. What the team confirmed is remembered in
`/data/AniketosHEN/dumps/sent.txt` and never sent again. Builds without a
report server cannot send.

**Built-in DNS (nanoDNS)** (**Toolbox → x5Guard™**, off by default) is a small
DNS server inside AniketosHEN, ported from
[nanoDNS](https://github.com/drakmor/nanoDNS) by drakmor, so the separate
`nanodns.elf` payload is not needed any more. It listens on `127.0.0.1`,
port 53 (and on `::1`): set the console's DNS to `127.0.0.1` in the PS5's
network settings, the same as for nanoDNS. A name that matches the rules file
gets the address written there: PlayStation's servers get `0.0.0.0`, so they
cannot be reached, and every other record type of such a name gets an empty
answer. The names in its exceptions and all other names are passed on to the
upstream servers (1.1.1.1, 8.8.8.8 and 77.88.8.8 unless the file names
others). The rules are in `/data/AniketosHEN/x5guard_dns.ini`, in nanoDNS's
format; when that file does not exist yet, your `/data/nanodns/nanodns.ini` is
copied, else nanoDNS's defaults are written. Turn the switch off and on after
you edit it. If `nanodns.elf` is still running, port 53 is taken: a
notification and the status row say so, and the built-in DNS takes over by
itself once that payload is stopped. The page shows the state and how many
requests came in and were blocked; each request is listed in
`/data/AniketosHEN/x5guard_dns.log` (size-capped). Turning the switch off
closes the server at once. While the HEN is not running nothing answers on
`127.0.0.1`, so the console resolves no names at all.

The DNS keeps the console off PSN's servers; the PlayStation Network Blocker
is about the interface, so nobody signs in or starts an update by accident.
x5Guard™ works only in memory while the HEN runs: nothing on the system is
changed, and turning a shield off restores the stock behaviour for apps opened
afterwards.

### Bluetooth headphones

**Toolbox → System & Hardware → Bluetooth headphones** plays the console's
game and system sound on ordinary Bluetooth headphones, earbuds or a speaker
(A2DP, SBC). It is a port of
[HearBridge-PS5](https://github.com/X-F1REBALL-X/HearBridge-PS5) by
X-F1REBALL-X into AniketosHEN, so no separate payload and no web page are
needed. It is off by default.

1. Turn on **Console sound on Bluetooth headphones**.
2. Put the headphones in pairing mode and press **Search for headphones**.
   The search takes about 12 seconds; what it finds appears on the page.
3. Press the headphones in the list to pair and connect. The status row shows
   what is happening (searching, pairing, playing, the battery when the
   headphones report it).

Paired headphones are remembered (up to 8): while the switch is on they
connect again when they are switched on, and the page lets you connect
another pair, disconnect, or forget one. While headphones play, **Volume up**
and **Volume down** change the volume in steps of 5% and show it; it is
remembered for each pair of headphones. Headphones with their own volume
control (AVRCP absolute volume) are set that way, and the rows follow their
volume buttons; for the others the sound is made quieter before it is sent.
The TV keeps playing as well, and sound over Bluetooth arrives a little
later than the picture, as with any Bluetooth headphones.

**Bluetooth adapter** chooses the radio. *Automatic* uses a USB Bluetooth
adapter when one is plugged in, and else the console's own Bluetooth. The
console's Bluetooth is shared with the controllers, so a controller may take
a moment longer to connect while headphones are searched for or connected; a
USB adapter is used for the headphones alone. CSR8510 adapters work as they
are. Realtek RTL8761BU adapters (TP-Link UB500 and the like) need their
firmware: copy `rtl8761bu_fw.bin` and `rtl8761bu_config.bin` from
[linux-firmware](https://git.kernel.org/pub/scm/linux/kernel/git/firmware/linux-firmware.git/tree/rtl_bt)
into `/data/AniketosHEN/bt_audio/firmware/` (AniketosHEN does not ship them).

Turning the switch off closes the headphones link and the Bluetooth
controller and stops the capture, and so does unloading the HEN; nothing on
the system is changed and no system file is written. What each step did is in the util log
(`[BTAUDIO]` lines), and `/data/AniketosHEN/bt_audio/diag.txt` lists the
controller, the audio libraries and the USB devices that were found.

### DualShock 4 in PS5 games

A PS5 game does not accept a DualShock 4: the console hands it to the game as
a controller that is not connected. Turn on **Shell Menu → Controller →
DualShock 4 in PS5 games** (off by default) and every PS5 game or PS5
homebrew app started from then on gets the DualShock 4 of each signed-in
user as a connected standard controller: buttons, sticks, analog triggers,
the touch pad and the motion sensors. Connect the DualShock 4 to the console
as usual, under the user who plays. A notification says when the game has
it. PS4 games already take a DualShock 4 and are left alone, and so is every
DualSense.

It is built in, with nothing to send and nothing to send again: the switch
is followed while a game runs, a game that is already running gets it within
about ten seconds, and it is designed to go on after rest mode and to work
together with [Keyboard and mouse](#keyboard-and-mouse) in the same game
(neither tested on a console yet). Switched off, the game's controller calls
are put back as they were.

What it does not do: **vibration does not work**, and a DualShock 4 has no
adaptive triggers or haptics (a game's trigger effects are accepted and
ignored); the game cannot set the light bar or use the controller's speaker.
A DualShock 4 that drops out for a moment is shown to the game as connected
with nothing pressed for up to 2.5 seconds before the game is told it is
gone. Several DualShock 4s at once, one per signed-in user, are supported by
the code but have not been tested, like the same feature in PoorDS4.

How it works: ShellUI can read a DualShock 4 like any controller, so while
the switch is on and a game runs, a thread of the HEN in ShellUI reads it
through the system's own controller library and sends each sample to the
game over the console's loopback interface (UDP `127.0.0.1:24454`). The
daemon puts a small agent (`ds4_agent.elf`) into each started game; it
points the game's own imports of the controller calls (state and queued
reads, controller information, trigger effects) at itself and answers them
for that user's controller with the samples. Everything is looked up by
name at run time, nothing is firmware specific, no system file is changed.
The daemon log (`[ds4]` lines) says how far it got: agent in the game,
imports patched, samples arriving, first read answered; ShellUI's log
(`[DS4]` lines) says which user holds a DualShock 4.

It is a port of [PoorDS4](https://github.com/ItsBlurf/PoorDS4) by ItsBlurf
(which builds on Ghostcontrol by StonedModder) into the HEN; the `PoorDS4`
payloads are not needed and should not be loaded at the same time.

### Keyboard and mouse

Turn it on in **Toolbox → Game Tools → Keyboard and Mouse (Experimental)**. Every game starts
from one generic template and can get its own profile with layers, macros and
turbo; a global suspend key (Pause by default) turns the mapping off. Profiles live in `/data/AniketosHEN/kbm/`. The full
guide is in [docs/kbm.md](docs/kbm.md). Macros and turbo are meant for offline,
single-player use.

### Game plugins

Every game or app has its own plugin folder:
`/data/AniketosHEN/pluginloader/<TITLEID>/` (for example `PPSA01234`,
`CUSA01234`), and `/data/AniketosHEN/pluginloader/all/` holds plugins for every
game. Copy files there (FTP or USB) and that is all: the next time the game
starts, its `.sprx` / `.prx` plugins (mod menus and the like) are loaded into
it, and each `.elf` is started as its own process (once; not again while it is
still running).

**Toolbox → Game Tools → Game plugins** lists the installed PS5 and PS4 games
with their icons and how many plugins each one has; other apps show up only
once they have plugins. A game's page has **Load on startup**
(all of that game's plugins on or off) and a switch per plugin of its folder
and of `all/`, with its type (SPRX, PRX, ELF) and what happened at the last
start (loaded, started, or why it failed). A game's **Options** menu on Home has
**★ Plugins** with the same switches. The choices are kept in
`/data/AniketosHEN/pluginloader/<TITLEID>/config.ini`, the last start in
`status.ini` beside it. When the game starts, a **PluginLoader** notification
lists what loaded with its type, for example `GTA-V.elf [ELF] started` (switch it
off in Toolbox > Debug). Plugins listed in `sprx/catalog.ini` or a `plugins.ini`
still load and are shown read-only on the game's page
([docs/sprx-loader.md](docs/sprx-loader.md)).

### Payloads

Place standalone payloads in `/data/AniketosHEN/payloads/` (or
`AniketosHEN/payloads/` on a USB drive). Only plain `.elf` files are
supported. **Toolbox → Payload Manager → Installed Payloads** lists
every installed payload. **Autostart** lists the payloads that start with
AniketosHEN, top first, each with its load delay. **Add payload** appends one to
the end of the list. Press **X** on a payload to pick it up, move it with
**up/down** and press **X** again to put it down; **OPTIONS** opens a menu with
the load delay (0-10 s or 15 s) and **Remove**. Autostart never starts the same
file name twice (internal storage and USB), a second `kstuff` while one runs, or
a second ShadowMountPlus. A recorded running instance is left running by later
launch and auto-start requests. Plugins are a separate
category and belong in `/data/AniketosHEN/plugins/`.

The default catalog is
<https://git.etawen.dev/Alex0/AniketosHEN/raw/branch/main/payloads.json>
(`payloads.json` and `icons.json` in this repository; it loads without an
account only while the repository is public). There is no mirror
fallback and no Install from URL action; installing is done from a catalog
entry.

### HEN updates

**Toolbox > HEN Update Manager** checks the latest release on
[git.etawen.dev/Alex0/AniketosHEN](https://git.etawen.dev/Alex0/AniketosHEN/releases)
for a newer build,
shows the installed and latest versions. The page opens with two cards: the
HEN update card shows the installed and latest version, the last check and the
live download progress, and the Aniketos HEN & Y2JB Launcher card shows its
state, the same last check and the install progress. The Download and Launcher
sections sit under their cards, and the launcher row offers **Run again** when
it is already installed; the web page's update sheet shows both cards together.
It checks once at boot when
`[update] auto_check=true` (on by default) and tells you once about each new
version. Downloads are always started manually.

The downloaded ELF is written to `/data/AniketosHEN/update/AniketosHEN.elf`
after its SHA-256, its Ed25519 release signature and its ELF header are
verified; `ready.json` records the version. You keep loading AniketosHEN the
way you always do (autoloader, Payload Manager, a PC or phone sender): the
AniketosHEN you load checks the downloaded build again and starts it instead
of itself, and **Updated to** *version* tells you the first time. **Reboot to
apply** restarts the console for a clean start.

If a downloaded build does not start (the console restarts during its start),
your own build starts the next time and the update is tried once more; after
two failed starts in a row it is no longer tried and the HEN Update Manager
offers **Try again**. A file named `skip_update` in `/data/AniketosHEN/` or in
`AniketosHEN/` on a USB drive turns the automatic start off. A copy of
AniketosHEN placed among the autostart payloads is never started. The full
format, security rules and release process are in
[docs/update.md](docs/update.md).

Plugins are listed under **Toolbox > Content Install & Management > Plugins**
and belong in `/data/AniketosHEN/plugins/`.

### Y2JB launcher

**Toolbox > HEN Update Manager & Launcher > Install Aniketos Hen & Y2JB Launcher** saves
Y2JB's setup payload to `/data/AniketosHEN/launcher/AniketosSetup.elf`, checks
its size and SHA-256 and runs it once, which installs the launcher that starts
AniketosHEN from YouTube. It needs YouTube installed and a firmware between
4.03 and 13.60; otherwise the row says why it cannot run. The web page's
Console tab shows the same card and an orange **Launcher available** prompt.

### Cheats

Cheats are meant for offline, single-player use.

Put cheat files in one directory. Names are `TITLEID_VERSION`, with an
optional process and 8-hex source ID:

```text
/data/AniketosHEN/cheats/<TITLE_ID>_<VERSION>[_<PROCESS>][_<SOURCE_ID>].json
/data/AniketosHEN/cheats/<TITLE_ID>_<VERSION>[_<PROCESS>][_<SOURCE_ID>].shn
/data/AniketosHEN/cheats/<TITLE_ID>_<VERSION>[_<PROCESS>][_<SOURCE_ID>].mc4
/data/AniketosHEN/cheats/<TITLE_ID>_<VERSION>[_<PROCESS>][_<SOURCE_ID>].ShnExt
```

AniketosHEN loads every compatible source for the title/version/process, so
independent files can coexist; a source with an explicit process is only used
for that process. Changed files are reloaded without restarting the stack.

The Toolbox's cheat download button fetches a cheat catalog ZIP over HTTPS
(GitHub or cnb.cool) and copies its `json/`, `shn/` and `mc4/` files here.
`[cheats] mirror=auto` uses cnb.cool when the language is Simplified Chinese,
otherwise GitHub.

The **Visual Cheats Menu** (**Toolbox → Game Tools**, off by default) shows the running
game's cheats over the game; open and close it with **L1 + L3 + R3**. It can
be drawn in the classic style (`pui2`) or as a card in Kabuki's style
(`pui3`; the system's own card when the Kabuki card cannot be drawn).

### External plugins

These are separate OnionHEN projects and keep their own names. They talk to
the daemon over the unchanged `/system_tmp/onionhen/ipc/*` sockets, so plugin
ELFs built for OnionHEN load as they are; only the install folder is
`/data/AniketosHEN/plugins/`.

| Plugin | Install as | Notes |
|---|---|---|
| [`onionHEN-ftpsrv-plugin`](https://github.com/OnionBuddies/onionHEN-ftpsrv-plugin) | `plugins/FTPS00001.elf` | FTP server; enable, port and restart on its settings page |
| [`onionHEN-shadowmountplus-plugin`](https://github.com/OnionBuddies/onionHEN-shadowmountplus-plugin) | `plugins/` | ShadowMount+; needs `kstuff`, keeps its options in `/data/shadowmount/config.ini` |
| [`onionHEN-dpiv2-plugin`](https://github.com/OnionBuddies/onionHEN-dpiv2-plugin) | `plugins/DPIV00001.elf` | Network package installer; WebUI at `http://<console>:12800` |

<br>

# Build

### Dependencies

| Dependency | Purpose |
| --- | --- |
| [PS5 Payload SDK](https://github.com/ps5-payload-dev/sdk) | Prospero compiler, target headers, runtime, and CMake wrapper |
| CMake 3.20+ and Ninja | Configure and build the payload graph |
| Clang / LLVM | Compile the `x86_64-sie-ps5` targets |
| Python 3 | Generate the i18n catalogs at build time |
| `lzma` or `xz` | Compress the bootstrapper |
| Git and `curl` or `wget` | Initialize submodules and fetch external payload inputs |

### Full build

```shell
git submodule update --init --recursive

export PS5_PAYLOAD_SDK=/path/to/ps5-payload-sdk
./scripts/build.sh --release --jobs 8
```

The script configures the project, fetches external dependencies, and builds
the embed chain in the required order. Without `--debug`/`--release` or
`BUILD_TYPE` it asks for the build type on a terminal and otherwise builds Debug.

For the reproducible Docker build and the host tests:

```shell
docker compose build aniketoshen-build
docker compose run --rm aniketoshen-build
docker compose run --rm aniketoshen-tests
```

### Options

| Option | Description |
| --- | --- |
| `--build-type Debug\|Release`, `--debug`, `--release` | Select the CMake build type (default Debug) |
| `--jobs <n>` | Parallel build jobs |
| `--build-dir <path>` | Override the default `build/` directory |
| `--cache-dir <path>` | Override `.cache/dependencies/` |
| `--configure-only` | Only run the CMake configure step |
| `--skip-dependency-sync` / `--force-dependency-sync` | Skip, or force, fetching external inputs such as `kstuff` |
| `--stub-missing` | Use compile-only placeholder external ELFs; never use on hardware |
| `--skip-unpacker` | Stop after building the bootstrapper |
| `--init-submodules` | Initialize submodules before dependency sync |

| Environment | Description |
| --- | --- |
| `PS5_PAYLOAD_SDK` | Path to the PS5 Payload SDK (required) |
| `BUILD_TYPE`, `BUILD_DIR`, `ONIONHEN_CACHE_DIR` | Same as the options above |
| `ANIKETOSHEN_ISSUES_URL` | Bug-report address shown in crash notifications; set it to the tracker of whoever publishes the build |
| `ANIKETOSHEN_REPORT_URL` | Relay that receives error reports; without it reports are only kept on the console |

Both URLs can also be passed to CMake as `-DANIKETOSHEN_ISSUES_URL=…` and
`-DANIKETOSHEN_REPORT_URL=…`. CMake presets (`ps5-debug`, `ps5-release`,
`linux-debug`, `macos-debug`) are in `source/CMakePresets.json`. Run
`./scripts/build.sh --help` for the complete list.

### Outputs

| Path | Description |
| --- | --- |
| `build/bin/AniketosHEN.elf` | Final payload sent to the console |
| `build/bin/bootstrapper.elf` | Uncompressed bootstrapper |
| `build/bin/bootstrapper.elf.lzma` | Bootstrapper embedded by the final payload (plus `bootstrapper.elf.lzma.size` and `bootstrapper.elf.sha1`) |
| `build/bin/onion_elfldr.elf` | Private loader on port 9020 |
| `build/bin/util.elf` | Utility daemon |
| `build/bin/daemon.elf` | Critical daemon |
| `build/bin/kbm_agent.elf` | Keyboard and mouse agent, embedded by the daemon |
| `build/bin/ds4_agent.elf` | DualShock 4 agent for PS5 games, embedded by the daemon |
| `build/bin/shellui.elf` | Toolbox and Shell Menu injection payload |
| `build/lib/*.a` | In-tree static libraries |

Build outputs stay in `build/`. Downloads are cached in `.cache/dependencies/`.
Nothing is written back into `source/`.

### Release

`scripts/release_hen.sh` builds Release and publishes a release on
[git.etawen.dev/Alex0/AniketosHEN](https://git.etawen.dev/Alex0/AniketosHEN)
with `AniketosHEN.elf`, `AniketosHEN.elf.sha256` and `update.json`:

```shell
FORGEJO_TOKEN=... ANIKETOSHEN_REPORT_URL=... ./scripts/release_hen.sh 0.05a "Short summary"
```

It uses the Forgejo API with `curl`. `FORGEJO_TOKEN` needs write access to the
repository; `ANIKETOSHEN_REPORT_URL` is the crash-report relay built into the
release and is never stored in the repository. The release is tagged at the
current `HEAD`, so push first. Releases use tag `v<version>` and become the
latest release, which the Update Manager and the
Discord bot follow. See [docs/update.md](docs/update.md) for the manifest
format. The release notes are the changes gathered in
[`release-notes/next.md`](release-notes/next.md) since the last release; see
[AGENTS.md](AGENTS.md).

### Tests

The Memory Debugger has its own host tests (AddressSanitizer and UBSan), from
its scan engine to its HTTP API over a fake game:

```shell
make -C source/memdbg test
```

Host tests cover settings, IPC, payload helpers, update manifest validation
and signatures, the unpacker's update decisions,
cheat parsers, relocation, Toolbox routing, migration, keyboard and mouse, the
DualShock 4 bridge's sample and answer rules, the SPRX catalog, the plugin manager, the overlay and shared platform code:

```shell
make -C source/util/tests clean
make -C source/util/tests test -j8
```

Linking the host tests needs Keystone on `KEYSTONE_PREFIX`
(default: `/opt/homebrew`).

<br>

# Configuration

AniketosHEN reads and writes the same config in two places:

```text
/data/AniketosHEN/config.ini
/user/data/AniketosHEN/config.ini
```

Most options can be changed in the Toolbox or the Shell Menu. The format is
`schema_version=1`, unchanged from OnionHEN. If no file exists, AniketosHEN
writes a complete default file — or, on a console that ran OnionHEN, a copy of
the settings found in `/data/OnionHEN/config.ini` (see
[Coming from OnionHEN](#coming-from-onionhen)).
[`config.ini.example`](config.ini.example) shows the main keys.

| Key | Default | Values |
| --- | --- | --- |
| `meta.schema_version` | `1` | `1` |
| `toolbox.language` | `system` | `system`, `zh-Hans`, `zh-Hant`, `en`, `ja`, `ko`, `fr`, `de`, `it`, `es`, `pt-BR`, `pl`, `ru`, `ar`, `th` |
| `startup.open_after_load` | `none` | `none`, `home_menu` |
| `logging.level` | `info` | `off`, `error`, `warn`, `info`, `debug`, `trace` |
| `reports.send` | `true` | `true`, `false` |
| `kstuff.autoload` | `false` | `true`, `false` |
| `shadowmount.autoload` | `false` | `true`, `false` |
| `ps5debug.autoload` | `false` | `true`, `false` (included ps5debug-NG, port 744) |
| `web_file_manager.autoload` | `false` | `true`, `false` (included PS5 Web File Manager, port 8888) |
| `update.auto_check` | `true` | `true`, `false` |
| `home_screen.show_title_ids` | `false` | `true`, `false` |
| `game_menu.show_aniketoshen_options` | `true` | `true`, `false` (OnionHEN's `show_onionhen_options` is still read) |
| `rest_mode.resume_reinject_delay_seconds` | `10` | `0` through `255` seconds |
| `cheats.mirror` | `auto` | `auto`, `github`, `cnb` |
| `cheats.visual_menu` | `false` | `true`, `false` |
| `cheats.visual_menu_render` | `pui2` | `pui2`, `pui3` |
| `app_jailbreak.enabled` | `true` | `true`, `false` |
| `app_jailbreak.allow_all` | `false` | `true`, `false` (every app may ask, not only allowlisted ones) |
| `app_jailbreak.exact_title_ids` | `ITEM00001,NPXS39041,PKGI13337,PKGI12345,TOOL00001` | up to 20 Title IDs, or `none` |
| `app_jailbreak.title_id_prefixes` | `LAPY` | comma-separated prefixes |
| `app_jailbreak.debug_notifications` | `false` | `true`, `false` |
| `cooling.fan_control` | `automatic` | `automatic`, `temperature_threshold` |
| `cooling.temperature_threshold_celsius` | `77` | `0` through `100` |
| `overlay.enabled` / `overlay.background` | `true` | `true`, `false` |
| `overlay.edge` | `top` | `top`, `bottom` |
| `overlay.align` | `center` | `left`, `center`, `right` |
| `overlay.font_size` | `medium` | `small`, `medium`, `large` |
| `overlay.order` | `fps,cpu,gpu,memory,ip,fan` | comma-separated `fps`, `cpu`, `gpu`, `memory`, `ip`, `fan` |
| `overlay.show_cpu` / `show_gpu` / `show_memory` / `show_fps` | `true` | `true`, `false` |
| `overlay.show_fan_duty` / `overlay.show_ip_address` | `false` | `true`, `false` |
| `overlay.cpu_usage_mode` | `average` | `average`, `per_core` |
| `shortcuts.cheats_menu` | `off` | `off`, `r3_l3`, `l2_triangle`, `long_options`, `long_share`, `share` |
| `shortcuts.toolbox` | `off` | `off`, `l2_r3`, `long_share`, `share` |
| `shell_menu.home_tab_games_name` / `home_tab_media_name` | empty | a tab name; empty keeps the system's caption |
| `shell_menu.home_tab_games_icon` / `home_tab_media_icon` | `U+EFCE` / `U+F871` | one system glyph, `U+E000` through `U+F8FF` |
| `shell_menu.home_tab_icons` | `true` | `true`, `false` |
| `shell_menu.home_hide_apps` | `true` | `true`, `false` |

The `[shell_menu]` section holds about 140 Shell Menu and appearance settings
(default style Apparition). They are defined in
[`shell_menu_settings.def`](source/libonion_settings/include/onion/shell_menu_settings.def)
and are best changed from the menu itself.

### Runtime data

| Path | Purpose |
| --- | --- |
| `/data/AniketosHEN/payloads/` | User payload ELFs |
| `/data/AniketosHEN/plugins/` | Descriptor-bearing plugin ELFs |
| `/data/AniketosHEN/cheats/` | Cheat files (`cheats_tmp/` holds temporary sync files) |
| `/data/AniketosHEN/pluginloader/` | Game plugins: `<TITLEID>/` for one game, `all/` for every game (`.sprx`, `.prx`, `.elf`), each game's `config.ini` and `status.ini` |
| `/data/AniketosHEN/sprx/` | `catalog.ini`, the older hand-written list of `.sprx` / `.prx` plugins and their games |
| `/data/AniketosHEN/plugins.ini` | GoldHEN-style plugin list (title ID → `.prx`/`.sprx` paths); `/data/GoldHEN/plugins.ini` is also read if present |
| `/data/AniketosHEN/kbm/` | Keyboard and mouse settings, default template and per-game profiles |
| `/data/AniketosHEN/ShellUI/` | Shell Menu media: `videos/`, `background/`, `particles/`, `avatars/`, `icons/` |
| `/data/AniketosHEN/fonts/` | Custom system fonts |
| `/data/AniketosHEN/connect/` | QR picture of the Connect from PC & Phone address |
| `/data/AniketosHEN/connect/devices.json` | Paired browsers of the web page: hashed tokens, labels and expiry (delete it to forget them all) |
| `/data/AniketosHEN/themes/` | Themes: `<Name>.ztheme` files with their `wallpapers/`, `icons/`, `fonts/` folders, `active.txt`, `favorites.txt`, `.backup/` ([docs/themes.md](docs/themes.md)) |
| `/data/AniketosHEN/home_tabs.json` | Home's custom tabs, their names, icons and titles (v2) |
| `/data/AniketosHEN/reports/` | Scrubbed error reports |
| `/data/AniketosHEN/pin_lock` | Salted hash of the PIN lock's PIN (delete it to turn the lock off) |
| `/data/AniketosHEN/x5guard.log` | What x5Guard™ blocked (size-capped) |
| `/data/AniketosHEN/x5guard_diag.json` | x5Guard™ Diagnostics report: firmware, model, and what was not found per feature |
| `/data/AniketosHEN/dumps/rnps/<firmware>/` | x5Guard™ System UI Dumper: decrypted system app bundles and their `index.txt` |
| `/data/AniketosHEN/dumps/sent.txt` | x5Guard™ System UI Dumper: SHA-1s of the bundles the team already received |
| `/data/AniketosHEN/x5guard_diag.log` | x5Guard™ Diagnostics log of every lookup that missed (size-capped) |
| `/data/AniketosHEN/x5guard_dns.ini` | x5Guard™ Built-in DNS rules, in nanoDNS's format: upstream servers, overrides, exceptions |
| `/data/AniketosHEN/x5guard_dns.log` | x5Guard™ Built-in DNS: every request and what was answered (size-capped) |
| `/data/AniketosHEN/x5guard_dns.json` | x5Guard™ Built-in DNS state and counters, shown on the Toolbox page |
| `/data/AniketosHEN/bt_audio/` | Bluetooth headphones: paired headphones with their link keys (`paired.ini`, `headset.ini`), per-headphone settings (`prefs/`), the adapter choice, `diag.txt`, and `firmware/` for a Realtek USB adapter's files |
| `/data/AniketosHEN/kstuff.elf` | Optional runtime override with priority over the embedded `kstuff` |
| `/data/AniketosHEN/AniketosHEN.log` | Main runtime log |
| `/data/AniketosHEN/AniketosHEN_crash.log`, `AniketosHEN_util_crash.log` | Preserved signal and backtrace logs |
| `/data/AniketosHEN/AniketosHEN_util_daemon.log` | Utility daemon log |
| `/data/AniketosHEN/AniketosHEN_shellui.log` | ShellUI module and Shell Menu log |
| `/data/AniketosHEN/migration.log`, `.migrated_from_OnionHEN` | Result and marker of the one-time OnionHEN import |
| `/system_tmp/onionhen/` | Volatile sockets, ready markers and PID files (name shared with OnionHEN on purpose) |

Empty files `no_kbm`, `no_home_video`, `no_home_js`, `no_themes` and `no_osk_glyphs` in
`/data/AniketosHEN/` switch the matching feature off (see
[docs/shell-menu.md](docs/shell-menu.md) and [docs/kbm.md](docs/kbm.md)); a
`no_kstuff` file on the first USB drive (`/mnt/usb0`) skips `kstuff`. The
`kstuff.elf` override is ignored on a safe-mode start.

<br>

# Coming from OnionHEN

Send `AniketosHEN.elf` instead of `OnionHEN.elf`. On its first start it
imports what OnionHEN left on the console:

| OnionHEN | AniketosHEN | What happens |
| --- | --- | --- |
| `/data/OnionHEN/config.ini` | `/data/AniketosHEN/config.ini` | Converted, checked that it loads, then installed. Unknown keys and comments are kept. |
| `/data/OnionHEN/payloads/`, `plugins/`, `cheats/`, `sprx/` | same names under `/data/AniketosHEN/` | Copied, including `.auto_start` markers and per-payload `.json` settings. |
| `/data/OnionHEN/kstuff.elf`, `no_kstuff` | `/data/AniketosHEN/…` | Copied. |
| `games/`, `reports/`, `OnionHEN*.log`, `assets/`, `cheats_tmp/`, cached ELF and icon | — | Not copied; AniketosHEN writes its own. |
| `/mnt/usbN/OnionHEN/payloads/` | `/mnt/usbN/AniketosHEN/payloads/` | Both folder names are read from USB drives. |
| `/data/I_want_logging_for_onionhen` | `/data/I_want_logging_for_aniketoshen` | Either file enables bootstrap log redirection. |

What you can rely on:

- **`/data/OnionHEN` is never modified or deleted.** It is your backup and your
  way back to OnionHEN. Delete it yourself once you are satisfied.
- **Nothing already in `/data/AniketosHEN` is overwritten**, so an existing
  AniketosHEN setup always wins over older OnionHEN files.
- **It runs once.** A marker file ends it; later starts cost a single file check.
- **It is safe to interrupt.** Files arrive through a temporary name and a
  rename, so a power loss leaves whole files or none, and the next start
  continues where it stopped.
- **If it cannot finish** (for example the storage is full) a notification says
  so, `migration.log` records why, your settings are still read from
  `/data/OnionHEN/config.ini`, and the next start tries again — up to three
  times. A folder larger than 1 GiB or 30,000 files is not imported.
- **A damaged OnionHEN `config.ini` is not installed.** AniketosHEN starts on
  defaults and the original file stays where it was.

OnionHEN and AniketosHEN cannot run side by side: they use the same ports
(9020, 9048), the same ShellUI hooks and the same `/system_tmp/onionhen`
namespace. To go back, reboot and send `OnionHEN.elf`; it finds its own
directory as it left it. Details are in
[docs/aniketoshen-migration.md](docs/aniketoshen-migration.md).

<br>

# Host tools

| Tool | Purpose |
| --- | --- |
| [`scripts/build.sh`](scripts/build.sh) | Full build pipeline |
| [`scripts/daemon_log.py`](scripts/daemon_log.py) | Stream daemon logs from the console |
| [`scripts/shutdown_aniketoshen.py`](scripts/shutdown_aniketoshen.py) | Shut down the AniketosHEN userland stack without killing `kstuff` |
| [`scripts/ps5_cmake.sh`](scripts/ps5_cmake.sh) | Run CMake through the PS5 payload SDK |
| [`scripts/sync_dependencies.sh`](scripts/sync_dependencies.sh) | Fetch or build external payload inputs |
| [`scripts/pack_bootstrapper.sh`](scripts/pack_bootstrapper.sh) | Post-build bootstrapper packing (called by CMake) |
| [`scripts/generate_particle_assets.py`](scripts/generate_particle_assets.py) | Generate the default Home particle pictures |
| [`scripts/analyze_rnps_dump.py`](scripts/analyze_rnps_dump.py) | Fingerprint RNPS/HBC dumps |
| [`tools/`](tools/) | `bin2header.py` and the `stubber` link-stub generator |

<br>

# Repository layout

```text
.
├── assets/                    Project artwork
├── docs/                      Architecture and technical notes
├── scripts/                   Build, dependency, and host-side helpers
├── source/                    In-tree PS5 sources
│   ├── bootstrapper/          Startup and embedded payload chain
│   ├── onion_elfldr_server/   Private loader on port 9020
│   ├── util/                  Utility daemon, IPC, cheats and host tests
│   ├── daemon/                Critical daemon and Toolbox injection
│   ├── shellui/               Toolbox, Shell Menu and ShellUI hooks
│   │   └── src/aniketos_*/    Our ShellUI code: aniketos_shell (features), aniketos_theme (look), aniketos_ui (shared helpers)
│   ├── kbm_agent/             Keyboard and mouse agent injected into games
│   ├── ds4_agent/             DualShock 4 agent injected into PS5 games (ported from PoorDS4)
│   ├── bt_audio/              Bluetooth headphones: the engine ported from HearBridge-PS5 and its glue, built into util
│   ├── i18n/                  Toolbox, Shell Menu and notification catalogs
│   ├── unpacker/              Final AniketosHEN payload wrapper
│   ├── libonion_*/            Shared in-tree libraries (settings, IPC, plugins, SPRX, KBM…)
│   ├── libhijacker/, libNineS/, libNidResolver/   Process hijack, ShellUI injection, NID lookup
│   ├── include/               Shared headers, incl. onion/distribution.h (project identity)
│   ├── common/, cmake/        Shared low-level code and CMake helpers
│   └── platform/ps5/stubs/    PS5 system-library link stubs
├── third_party/               External source, archives, submodules and licenses/ (license texts)
├── tools/                     Repository-side generators
├── build/                     Generated build outputs (ignored)
└── .cache/dependencies/       Downloaded external inputs (ignored)
```

See [docs/arch.md](docs/arch.md) for the complete module and IPC map, and
[docs/README.md](docs/README.md) for the other technical notes.

<br>

# Troubleshooting

1. Before loading AniketosHEN, make sure the external `elfldr` is reachable on port **9021**.
2. Make sure the payload was built for this firmware with a complete PS5 Payload SDK.
3. If the Toolbox does not appear, wait for `util → kstuff → daemon` to finish and check the logs.
4. If the build cannot get `kstuff.elf`, run `./scripts/sync_dependencies.sh` again or initialize the submodule.
5. When you report a problem, include firmware, exploit host, SDK version, build type, logs, and steps to reproduce.

<br>

# Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md).

<br>

# Credits

AniketosHEN is a fork of
[OnionHEN](https://github.com/aydencharles/onionHEN). The code it started from
is the work of 麒麟/0xp0co and the OnionHEN contributors, built in turn
on etaHEN by LightningMods; the copyright notices in the upstream source files
are theirs and are unchanged. What the fork changed is listed in
[NOTICE.md](NOTICE.md).

### Added by AniketosHEN — not part of OnionHEN

Everything that OnionHEN does not have is credited to its original authors:

- **AlexZero** — author and maintainer of AniketosHEN: the Aniketos Shell Menu
  and its PS5/PUI implementations of every menu style, System look and Home
  screen customization, the HEN button menu, Home tabs, custom font
  and avatars (with automatic fitting of large animated avatars), Hide App, controller tools, keyboard and mouse for games, mouse control,
  the Visual Cheats Menu, game Information and trophy tools, error reports,
  the OnionHEN import and the AniketosHEN artwork.
- **Andriushka.exe** (negus_fire) — co-author and maintainer of AniketosHEN: the
  Payload Manager (catalog, installs and updates, included payloads, Add
  payload), the HEN Update Manager and the release flow, configurable
  Home tabs with system icons, and the Toolbox reorganisation.
- Designs the Shell Menu styles are recreated from (no code or assets of
  these projects are included):
  - **Akari** — [kernaltrap8/Akari](https://github.com/kernaltrap8/Akari), by kernaltrap8, original author **jordywastaken**; the order of the menu motion easings also follows Akari
  - **Anomaly** — the PS3 VSH menu by **Tazhys**, itself built on Akari
  - **Apparition** — [CF4x99/Apparition](https://github.com/CF4x99/Apparition), by **CF4x99**
  - **Kabuki** — a card in the style of [Kabuki](https://github.com/stupiditytries/kabuki-ps5) by **stupiditytries**, drawn with the console's own font, icons, switches, glass focus and sounds; where it cannot be drawn, the PS5 system's own pop-up menu by Sony Interactive Entertainment
- Toggle-switch styles, after switches published on [Uiverse.io](https://uiverse.io):
  Indicator and Indicator Light by **Admin12121**, Classic by **zanina-yassine**,
  Metal by **ashif_6672**; Skull is also from Uiverse.io (its author is not
  yet identified). Uiverse.io designs are MIT licensed.

### Based on

- [OnionHEN](https://github.com/aydencharles/onionHEN) — 麒麟/0xp0co and contributors; the project this one is forked from
- [etaHEN](https://github.com/LightningMods/etaHEN) — LightningMods and contributors; source base of OnionHEN
- [GoldHEN](https://github.com/GoldHEN/GoldHEN) — SiSTR0 and contributors; the PS4 all-in-one HEN this project takes after

### Referenced

- [kstuff-lite](https://github.com/EchoStretch/kstuff-lite) — EchoStretch, sleirsgoevy, and contributors; Rest Mode Toolbox recovery follows its SceSysCore `NOTE_EXEC` watch for `NPXS40087` and wait for `libSceNpTrophy.sprx` / `libSceNpTrophy2.sprx`
- [HEN-Cheats-Collection](https://github.com/TeeKay87/HEN-Cheats-Collection) — TeeKay87; the community cheat collection downloaded by the built-in cheat sync, with PS5_Xiexiyu's Chinese mirror
- [PHU Games Tools](https://github.com/ArkSama) — ArkSama; the in-game FPS counter follows PHU Games Tools skip-hook sampling

### Used or embedded

- [PS5 Payload SDK](https://github.com/ps5-payload-dev/sdk) — Prospero toolchain and headers
- [elfldr](https://github.com/ps5-payload-dev/elfldr) — John Törnblom; the private loader on port 9020 is built on its code; the external 9021 loader is not shipped
- [kstuff-lite](https://github.com/EchoStretch/kstuff-lite) — EchoStretch, sleirsgoevy, and contributors; optional `kstuff.elf`
- [ShadowMountPlus](https://github.com/drakmor/ShadowMountPlus) — drakmor and contributors; unmodified 1.7beta12 `shadowmountplus.elf`, GPL-3.0, loaded after `kstuff`
- [ps5debug-NG](https://github.com/Pharaoh2k/ps5debug-NG) — Pharaoh2k; unmodified 1.3.3 release ELF, GPL-3.0, optional, started after the Toolbox
- [PS5 Web File Manager](https://github.com/owendswang/ps5-web-file-manager) — owendswang; unmodified v1.15b release ELF, GPL-3.0, optional, started after ps5debug-NG
- [nanoDNS](https://github.com/drakmor/nanoDNS) — drakmor; x5Guard™'s Built-in DNS is a port of its code into the util daemon, GPL-3.0
- [PoorDS4](https://github.com/ItsBlurf/PoorDS4) — ItsBlurf, building on [Ghostcontrol](https://github.com/StonedModder/Ghostcontrol-PS5-USB-Controller-Patcher) by StonedModder; DualShock 4 in PS5 games is a port of its controller bridge into the HEN (ShellUI, the daemon and an agent in the game), GPL-3.0-or-later
- [Kabuki](https://github.com/stupiditytries/kabuki-ps5) — stupiditytries; the Kabuki-style ShellUI menus (card, veil and focus skins, the console's glass focus and sounds, one layout for the console and a PC preview) are a port of its code, GPL-3.0-or-later
- [ZhiThemes](https://github.com/itsRealZhi/ZhiThemes) — **ZhiThemes by Zhi - modified for AniketosHEN**; Themes are a port of its theme format, fields, page-script looks (folders and top-bar buttons included), focus-frame shape, power menu and web editor (Home preview, folders and mosaics, picture pickers, avatar maker) into AniketosHEN's injector, native Home features and Connect editor, GPL-3.0-or-later with a section 7(b) attribution term ([docs/licenses/ZhiThemes-NOTICE.txt](docs/licenses/ZhiThemes-NOTICE.txt)); ZhiThemes itself builds on OnionHEN and on parts of AniketosHEN
- [HearBridge-PS5](https://github.com/X-F1REBALL-X/HearBridge-PS5) — X-F1REBALL-X, with ZiZc3 (MediaTek fixes) and jamesst20 (USB adapters, Realtek uploader); Bluetooth headphones is a port of its code into the util daemon, GPL-3.0-or-later
- [onionHEN-ftpsrv-plugin](https://github.com/OnionBuddies/onionHEN-ftpsrv-plugin) — optional external FTP server plugin based on drakmor/ftpsrv
- [onionHEN-shadowmountplus-plugin](https://github.com/OnionBuddies/onionHEN-shadowmountplus-plugin) — optional external ShadowMount+ plugin based on Drakmor's project
- [libhijacker](https://github.com/astrelsky/libhijacker) — astrelsky; process hijack and kernel R/W
- [NineS](https://github.com/buzzer-re/NineS) — buzzer-re; ShellUI injection
- [cJSON](https://github.com/DaveGamble/cJSON) — JSON parsing
- [7-Zip LZMA SDK](https://www.7-zip.org/sdk.html) — unpacker decompression
- [miniz](https://github.com/richgel999/miniz) — cheat-file decompression
- [Keystone](https://www.keystone-engine.org/) — cheat engine assembler
- [stb_image and stb_image_resize2](https://github.com/nothings/stb) — Sean Barrett, Jeff Roberts, Jorge L. Rodriguez and contributors; avatar decoding and resizing
- [msf_gif](https://github.com/notnullnotvoid/msf_gif) — Miles Fogle; avatar GIF encoding
- [inih](https://github.com/benhoyt/inih) — Ben Hoyt; INI parsing (BSD-3-Clause)
- hde64 — Vyacheslav Patkov; instruction length decoding for detours
- [libNidResolver](https://github.com/astrelsky/libNidResolver) — astrelsky; NID symbol resolution
- [tiny-AES-c](https://github.com/kokke/tiny-AES-c) — kokke; cheat-file decryption
- SHA-1 by Steve Reid, base64 by Jouni Malinen, SHA-256 by Brad Conte
- libcurl, OpenSSL, libpsl, zstd, zlib and the Mozilla CA bundle — HTTPS, from the PS5 payload SDK's packages

Licenses, copyright lines and upstreams of everything above are in
[THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).

AniketosHEN exists because of the PS5 homebrew and reverse-engineering
community.

<br>

# Name and redistribution

The AniketosHEN artwork ([`assets/logo.png`](assets/logo.png) and
`source/bootstrapper/assets/aniketoshen_sicon.png`, which is built into the
HEN) is part of the program: its copyright is AlexZero's, and it is licensed
under the GPL-3.0-or-later like the rest of AniketosHEN. What the GPL does not
give are trademark rights. As an additional term under section 7(e) of the
GPLv3, no rights are granted under trademark law to use the names
**AniketosHEN**, **Aniketos** and **x5Guard**, or the AniketosHEN logo as a
mark that identifies a product:

- **Do not distribute this HEN, modified or not, under the AniketosHEN,
  Aniketos or x5Guard name, or with the logo as its brand,** without written
  permission from the maintainers, AlexZero and Andriushka.exe. Builds
  published under these names come only from the maintainers.
- A fork, rebuild or redistribution must use its own name and its own logo.
  The project identity is defined in one place,
  [`source/include/onion/distribution.h`](source/include/onion/distribution.h),
  together with the data folder, log names and build output name.
- Keep the credits: the copyright notices, [NOTICE.md](NOTICE.md) and the
  [Credits](#credits) above — including the authors of everything added by
  AniketosHEN — must stay with any copy (GPLv3 section 7(b)).

Everything else the GPL allows — using, studying, changing and sharing the
code and the artwork under a different name — stays allowed.

<br>

# License

AniketosHEN is free software under the
[GNU General Public License, version 3](LICENSE) or, at your option, any later
version (GPL-3.0-or-later) — the terms OnionHEN and etaHEN, from which it is
forked, are published under, as their source file headers state, with the
naming term above. Third-party components keep their own licenses and notices;
they are listed in [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md).
[NOTICE.md](NOTICE.md) records what this fork changed, as section 5 of the
license requires, and the complete corresponding source is this repository.

> AniketosHEN is an unofficial homebrew project and is not affiliated with Sony Interactive Entertainment, OnionHEN or etaHEN.
> Use it only on hardware you own and at your own risk. No warranty is provided.
