# Third-party licenses

AniketosHEN as a whole is distributed under the GNU General Public License,
version 3 or (at your option) any later version ([LICENSE](LICENSE)). This file
lists every component written by someone else that is either **built into the
release ELF** (`AniketosHEN.elf`, which carries the bootstrapper, `daemon.elf`,
`util.elf`, `shellui.elf`, the keyboard-and-mouse agent, `onion_elfldr.elf`,
`kstuff.elf` and `shadowmountplus.elf`) or **present in this repository**,
with its license, copyright line, upstream and where its license text is.

License texts that a license requires to accompany copies are kept in full:
in [LICENSE](LICENSE), under [`third_party/licenses/`](third_party/licenses/),
or next to the component (paths below). A copy of this file and of
`third_party/licenses/` belongs with every binary release.

Last reviewed: 2026-11-12.

## Built into the release ELF

| Component | Used for | License | Copyright | Upstream | License text |
|---|---|---|---|---|---|
| OnionHEN | the code base this fork started from | GPL-3.0-or-later | 麒麟/0xp0co and the OnionHEN contributors | <https://github.com/aydencharles/onionHEN> | [LICENSE](LICENSE) |
| etaHEN | source base of OnionHEN | GPL-3.0-or-later | LightningMods and the etaHEN contributors | <https://github.com/LightningMods/etaHEN> | [LICENSE](LICENSE) |
| elfldr / ps5-payload-dev code | `source/libonion_elfldr` (private loader), `bootstrapper/include/hbldr.h`, `util/include/pt.h` | GPL-3.0-or-later | John Törnblom | <https://github.com/ps5-payload-dev/elfldr> | [LICENSE](LICENSE) |
| PS5 payload SDK | C runtime, libc glue, system-library stubs; FreeBSD headers | GPL-3.0-or-later; `include/freebsd` BSD | John Törnblom and contributors; The FreeBSD Project | <https://github.com/ps5-payload-dev/sdk> | [LICENSE](LICENSE) |
| LLVM libc++, libc++abi, libunwind | C++ runtime (built by the SDK's `libcxx.sh`) | Apache-2.0 WITH LLVM-exception | LLVM Project contributors | <https://github.com/llvm/llvm-project> | [third_party/licenses/LLVM-libcxx-Apache-2.0-with-LLVM-exception.txt](third_party/licenses/LLVM-libcxx-Apache-2.0-with-LLVM-exception.txt) |
| libhijacker | `source/libhijacker`: process hijack, kernel R/W, ELF loading | GPL-2.0 | astrelsky | <https://github.com/astrelsky/libhijacker> | [source/libhijacker/LICENSE.txt](source/libhijacker/LICENSE.txt) |
| libNidResolver | `source/libNidResolver`: NID symbol resolution used by libhijacker's ELF loader | GPL-2.0 | astrelsky | <https://github.com/astrelsky/libNidResolver> | [source/libNidResolver/LICENSE](source/libNidResolver/LICENSE) |
| Kabuki | `source/shellui/include/aniketos_ui/kit`, `source/shellui/src/aniketos_ui/kit`: painted skins, UI3 glass focus, system sounds, layout backend; the menus drawn with them | GPL-3.0-or-later | stupiditytries | <https://github.com/stupiditytries/kabuki-ps5> | [LICENSE](LICENSE) |
| NineS | `source/libNineS` (ShellUI injection), `source/include/freebsd-helper.h` | as published by buzzer-re | buzzer-re | <https://github.com/buzzer-re/NineS> | — |
| Keystone | `util.elf`: assembles ShnExt cheat files | GPL-2.0-only with the Keystone FOSS License Exception; LLVM parts NCSA; regex BSD | Nguyen Anh Quynh and Keystone contributors; University of Illinois at Urbana-Champaign (LLVM Team); Henry Spencer, The Regents of the University of California | <https://github.com/keystone-engine/keystone> | [third_party/keystone/](third_party/keystone/) (`COPYING`, `EXCEPTIONS-CLIENT`, `LICENSE-LLVM.TXT`, `COPYRIGHT.regex`) |
| hde64 (Hacker Disassembler Engine 64) | `source/libonion_detour`: instruction lengths for detours | BSD-2-Clause | Copyright (c) 2008-2009, Vyacheslav Patkov | (original site gone; same code in <https://github.com/TsudaKageyu/minhook>) | [third_party/licenses/hde64-BSD-2-Clause.txt](third_party/licenses/hde64-BSD-2-Clause.txt) |
| inih | `source/include/ini.h`: INI parsing | BSD-3-Clause | Copyright (C) 2009-2020, Ben Hoyt | <https://github.com/benhoyt/inih> | [third_party/licenses/inih-BSD-3-Clause.txt](third_party/licenses/inih-BSD-3-Clause.txt) |
| tiny-AES-c | `third_party/cheat_support/aes.c`, `mc4/aes.h`: MC4/ShnExt decryption | Unlicense (public domain) | kokke | <https://github.com/kokke/tiny-AES-c> | [third_party/licenses/tiny-AES-c-Unlicense.txt](third_party/licenses/tiny-AES-c-Unlicense.txt) |
| base64 (hostap / wpa_supplicant) | `third_party/cheat_support/base64.c`, `mc4/base64.h` | BSD-3-Clause | Copyright (c) 2005-2011, Jouni Malinen | <https://w1.fi/hostap/> | [third_party/licenses/hostap-base64-BSD-3-Clause.txt](third_party/licenses/hostap-base64-BSD-3-Clause.txt) |
| miniz (MZ_VERSION 11.3.1) | `third_party/cheat_support/miniz.*`: cheat-file decompression; zip and unpack in Files of Connect from PC & Phone | MIT | Copyright 2013-2014 RAD Game Tools and Valve Software; Copyright 2010-2014 Rich Geldreich and Tenacious Software LLC | <https://github.com/richgel999/miniz> | [third_party/licenses/miniz-MIT.txt](third_party/licenses/miniz-MIT.txt) |
| SHA-256 (crypto-algorithms) | `third_party/cheat_support/sha256.*` (cheat parsers, update download and check) | public domain | Brad Conte | <https://github.com/B-Con/crypto-algorithms> | not required |
| cJSON 1.7.17 | `third_party/cjson`: JSON | MIT | Copyright (c) 2009-2017 Dave Gamble and cJSON contributors | <https://github.com/DaveGamble/cJSON> | [third_party/licenses/cJSON-MIT.txt](third_party/licenses/cJSON-MIT.txt) |
| SHA-1 in C | `third_party/sha1/sha1.hpp` (via libhijacker), `source/unpacker/source/sha1.c` | public domain | Steve Reid | — | not required |
| SHA-1 with x86 SHA extensions | `source/libNidResolver/source/sha1_x86.c` | public domain | Jeffrey Walton | <https://github.com/noloader/SHA-Intrinsics> | not required |
| TweetNaCl 20140427 | `third_party/tweetnacl`: Ed25519 check of a downloaded update in the unpacker | public domain | Daniel J. Bernstein, Wesley Janssen, Tanja Lange, Peter Schwabe, Sjaak Smetsers | <https://tweetnacl.cr.yp.to/> | not required |
| LZMA SDK 24.09 | `third_party/7zip_sdk`: unpacker decompression | public domain | Igor Pavlov | <https://www.7-zip.org/sdk.html> | not required |
| stb_image 2.30, stb_image_resize2 2.50 | `third_party/stb`: avatar decoding and resizing | MIT or public domain (used under the public-domain alternative); text at the end of each header | Sean Barrett; Jeff Roberts, Jorge L. Rodriguez | <https://github.com/nothings/stb> | in the headers |
| msf_gif 2.4 | `third_party/msf_gif`: avatar GIF encoding | MIT or public domain (used under the public-domain alternative); text at the end of the header | Copyright (c) 2025 Miles Fogle | <https://github.com/notnullnotvoid/msf_gif> | in the header |
| QR Code generator library 1.8.0 (C) | `third_party/qrcodegen`, unmodified: QR code of the address on the Toolbox page Connect from PC & Phone | MIT | Copyright (c) Project Nayuki | <https://github.com/nayuki/QR-Code-generator> (tag `v1.8.0`) | [third_party/licenses/qrcodegen-MIT.txt](third_party/licenses/qrcodegen-MIT.txt) |
| libcurl 8.18.0 | `util.elf`: HTTPS (cheat catalog, Payload Manager, updates) | curl (MIT-style) | Copyright (c) 1996 - 2025, Daniel Stenberg and contributors | <https://curl.se/> | [third_party/licenses/curl-COPYING.txt](third_party/licenses/curl-COPYING.txt) |
| OpenSSL 3.5.2 | `util.elf`: TLS for libcurl | Apache-2.0 | The OpenSSL Project Authors | <https://www.openssl.org/> | [third_party/licenses/OpenSSL-Apache-2.0.txt](third_party/licenses/OpenSSL-Apache-2.0.txt) |
| libpsl 0.21.5 | `util.elf`: public-suffix checks for libcurl cookies | MIT; the Public Suffix List data, where built in, MPL-2.0 | Copyright (C) 2014-2024 Tim Rühsen; Mozilla Foundation (list) | <https://github.com/rockdaboot/libpsl>, <https://publicsuffix.org/> | [third_party/licenses/libpsl-MIT.txt](third_party/licenses/libpsl-MIT.txt), [third_party/licenses/MPL-2.0.txt](third_party/licenses/MPL-2.0.txt) |
| zstd 1.5.6 | `util.elf`: libcurl content decoding | BSD-3-Clause (dual BSD/GPL-2.0; used under BSD) | Copyright (c) Meta Platforms, Inc. and affiliates | <https://github.com/facebook/zstd> | [third_party/licenses/zstd-BSD-3-Clause.txt](third_party/licenses/zstd-BSD-3-Clause.txt) |
| zlib 1.3.2 | `util.elf`: libcurl content decoding | Zlib | (C) 1995-2026 Jean-loup Gailly and Mark Adler | <https://zlib.net/> | [third_party/licenses/zlib-LICENSE.txt](third_party/licenses/zlib-LICENSE.txt) |
| Mozilla CA certificate bundle (`ca-bundle.crt`, data of 2026-08-23) | `util.elf`: embedded trust store for HTTPS | MPL-2.0 | Mozilla Foundation and contributors; extracted by curl's `mk-ca-bundle.pl` | <https://curl.se/docs/caextract.html>, source: Mozilla NSS `certdata.txt` | [third_party/licenses/MPL-2.0.txt](third_party/licenses/MPL-2.0.txt) |
| kstuff-lite (`kstuff.elf`, submodule commit `aaf921e`) | fSELF/fPKG support, embedded binary | payload as published by its authors; loader `ps5-kstuff-ldr` GPL-3.0-or-later | EchoStretch, sleirsgoevy and contributors; John Törnblom (loader) | <https://github.com/EchoStretch/kstuff-lite> | [LICENSE](LICENSE) for the loader |
| ↳ BearSSL (in `kstuff.elf`) | crypto in the kstuff payload | MIT | Copyright (c) 2016 Thomas Pornin | <https://www.bearssl.org/> | [third_party/licenses/BearSSL-MIT.txt](third_party/licenses/BearSSL-MIT.txt) |
| ↳ isa-l_crypto (in `kstuff.elf`) | SHA-256 in the kstuff payload | BSD-3-Clause | Copyright(c) 2011-2024 Intel Corporation | <https://github.com/intel/isa-l_crypto> | [third_party/licenses/isa-l_crypto-BSD-3-Clause.txt](third_party/licenses/isa-l_crypto-BSD-3-Clause.txt) |
| ↳ zlib, SQLite (in `kstuff.elf`, from the SDK's packages) | loader | Zlib; public domain | see zlib above; D. Richard Hipp (SQLite) | <https://zlib.net/>, <https://sqlite.org/> | [third_party/licenses/zlib-LICENSE.txt](third_party/licenses/zlib-LICENSE.txt) |
| ps5debug-NG 1.3.3 (`ps5debug.elf`) | embedded unmodified release binary, SHA-256 pinned in `scripts/sync_dependencies.sh` | GPL-3.0 | Pharaoh2k and contributors | <https://github.com/Pharaoh2k/ps5debug-NG> (tag `1.3.3`, commit `8c399cf`) | [LICENSE](LICENSE) |
| PS5 Web File Manager v1.15b (`web-file-mgr.elf`) | embedded unmodified release binary, SHA-256 pinned in `scripts/sync_dependencies.sh` | GPL-3.0 | owendswang and contributors | <https://github.com/owendswang/ps5-web-file-manager> (tag `v1.15b`, commit `e51a85b`) | [LICENSE](LICENSE) |
| ShadowMountPlus 1.7beta12 (`shadowmountplus.elf`) | embedded unmodified release binary, SHA-256 pinned in `scripts/sync_dependencies.sh` | GPL-3.0 | drakmor and contributors; based on ShadowMount by VoidWhisper | <https://github.com/drakmor/ShadowMountPlus> (tag `1.7beta12`, commit `30c5a2b`) | [LICENSE](LICENSE); its bundled notices in [third_party/licenses/shadowmountplus/](third_party/licenses/shadowmountplus/) |
| ↳ statically linked into it | json-c (MIT), libmicrohttpd (LGPL-2.1-or-later), libsmb2 (LGPL-2.1-or-later), libpng (libpng license), libjpeg-turbo (BSD-3-Clause / IJG / Zlib), zlib, SQLite (public domain) | as listed | their authors | see ShadowMountPlus's `Makefile` and `licenses/` | [third_party/licenses/shadowmountplus/](third_party/licenses/shadowmountplus/) (includes the LGPL-2.1 text) |
| nanoDNS 0.4 (ported source) | `source/util/source/x5guard_dns.cpp`, `x5guard_dns_service.cpp`, `source/util/include/x5guard_dns*.hpp`: x5Guard's built-in DNS, rewritten in C++ from `main.c` (rules file format, mask matching, answers, server loop) | GPL-3.0 | (c) Drakmor | <https://github.com/drakmor/nanoDNS> (commit `fc48a51`) | [LICENSE](LICENSE) |
| PoorDS4 0.2.0 (ported source) | `source/include/onion/ds4_bridge.hpp`, `source/ds4_agent/source/main.cpp`, `source/daemon/source/ds4_service.cpp`, `source/shellui/src/aniketos_shell/controller/ds4_source.cpp`: DualShock 4 in PS5 games, rewritten in C++ from `payload/wireless_ds4.c`, `game_pad_bridge_main.c` and `source_device_discovery.h` (which pad calls are answered and how, controller identity, sample rules, drop-out grace) | GPL-3.0-or-later | ItsBlurf (its files carry an SPDX notice and name no copyright holder); developed from Ghostcontrol by StonedModder | <https://github.com/ItsBlurf/PoorDS4> (commit `aa568a5`), <https://github.com/StonedModder/Ghostcontrol-PS5-USB-Controller-Patcher> | [LICENSE](LICENSE) |
| HearBridge-PS5 1.4.0 (ported source) | `source/bt_audio/engine`, `bt`, `a2dp`: the Bluetooth headphones engine in `util.elf` (USB HCI transport, L2CAP/SDP/AVDTP/AVRCP/HFP, SBC encoder, libSceAvcap2 capture), run by `source/bt_audio/glue/service.cpp`; the Realtek ROM uploader follows Linux's `btrtl` driver; no firmware blob is included | GPL-3.0-or-later | Copyright © 2026 X-F1REBALL-X; contributions by ZiZc3 and jamesst20 | <https://github.com/X-F1REBALL-X/HearBridge-PS5> (commit `215abfc`) | [LICENSE](LICENSE) |
| ZhiThemes (ported source) | Themes: the `.ztheme` format, field catalog, pack layout and the reading of its folder and picture choices (`source/themes`), the theme page-script looks incl. folders, tab icons and group, top-bar buttons, moved-icon focus and custom tiles (`source/shellui/src/aniketos_shell/rn_scripts/themes`), the theme values on native features and the Power menu calls (`source/shellui/src/aniketos_theme/themes/look_map.cpp`, `theme_actions.cpp`), the font-style mapping (`aniketos_theme/custom_font.cpp`), the focus-frame shape (`aniketos_theme/tiles/home_tiles.cpp`), the avatar crop (`aniketos_shell/system_ui/avatar_codec.c`), the particle dots (`aniketos_shell/home/home_particles.cpp`), pack and SteamGridDB/motionbgs host checks (`source/util/source/connect/api/themes*.cpp`) and the editor (Connect site `js/tabs/console/themes.js` and `themes/`: field labels, Home preview, layout manager and folder mosaics, picture pickers, avatar maker and GIF encoder, code view); credited as "ZhiThemes by Zhi - modified for AniketosHEN"; no ZhiThemes file, picture, font or ready-made theme is shipped (its `ui_empty_box.png`, CC BY 3.0, is not used) | GPL-3.0-or-later with a GPLv3 section 7(b) attribution term (keep "ZhiThemes by Zhi" in the start notification, editor, logs and documentation; say it is modified) | Copyright (C) 2026 Zhi | <https://github.com/itsRealZhi/ZhiThemes> (commit `d62582d`) | [LICENSE](LICENSE); notice: [docs/licenses/ZhiThemes-NOTICE.txt](docs/licenses/ZhiThemes-NOTICE.txt) |
| Material Symbols Rounded (filled), `@material-symbols/svg-400` 0.48.3 | UI icons of the remote-control website (`source/util/assets/connect_site/js/ui/icons.js`, inline SVG path data, served by `util.elf`) | Apache-2.0 | Copyright Google LLC | <https://fonts.google.com/icons>, <https://github.com/google/material-design-icons>, <https://github.com/marella/material-symbols> | [third_party/licenses/OpenSSL-Apache-2.0.txt](third_party/licenses/OpenSSL-Apache-2.0.txt) (the same Apache License 2.0 text) |
| Lucide 1.49.0 | the five section-tab icons of the remote-control website (`source/util/assets/connect_site/js/ui/icons.js`, inline SVG markup, served by `util.elf`) | ISC; icons derived from Feather MIT | Copyright (c) 2026 Lucide Icons and Contributors; Copyright (c) 2013-present Cole Bemis (Feather) | <https://lucide.dev>, <https://github.com/lucide-icons/lucide> | [third_party/licenses/Lucide-ISC.txt](third_party/licenses/Lucide-ISC.txt) |
| Rajdhani (500, 700) | text font of the remote-control website (`source/util/assets/connect_site/fonts/rajdhani-*.woff2`, served by `util.elf`) | OFL-1.1 | Copyright Indian Type Foundry | <https://fonts.google.com/specimen/Rajdhani> | SIL Open Font License 1.1, <https://openfontlicense.org> |
| Geist Mono | numbers and code text of the remote-control website (`source/util/assets/connect_site/fonts/geist-mono.woff2`, served by `util.elf`) | OFL-1.1 | Copyright Vercel, in collaboration with basement.studio | <https://github.com/vercel/geist-font> | SIL Open Font License 1.1, <https://openfontlicense.org> |
| Poggers | the ANIKETOS wordmark of the remote-control website (`source/util/assets/connect_site/fonts/poggers.ttf`, served by `util.elf`) | as published by its author on dafont.com | Travis Howell, Creative Grenade | <https://www.dafont.com>, <http://www.creativegrenade.com> | the font's page on dafont.com |
| Simple Icons 13.21.0 | five social-network glyphs in `source/bootstrapper/assets/icons/icon_xml_social_*.svg` | CC0-1.0 | Simple Icons contributors; the marks belong to their owners | <https://simpleicons.org/> | not required |
| Uiverse.io switch designs | toggle-switch styles in `source/shellui/src/aniketos_theme/toggle_styles.cpp` (redrawn with the system's panels, no CSS copied) | MIT | Admin12121 (Indicator, Indicator Light: `uiverse.io/Admin12121/massive-dodo-67`), zanina-yassine (Classic), ashif_6672 (Metal), author of Skull not yet identified | <https://uiverse.io>, <https://github.com/uiverse-io/galaxy> | [third_party/licenses/Uiverse-MIT.txt](third_party/licenses/Uiverse-MIT.txt) |

## Only in the repository (not in the release ELF)

| Component | Path | License | Copyright | Upstream | License text |
|---|---|---|---|---|---|
| libhijacker `stubber` | `tools/stubber` (link-stub generator) | GPL-2.0 | astrelsky | <https://github.com/astrelsky/libhijacker/tree/master/stubber> | [tools/stubber/LICENSE.txt](tools/stubber/LICENSE.txt) |
| bin2header 0.3.1 | `tools/bin2header.py` | MIT | Copyright © 2017-2022 Jordan Irwin (AntumDeluge) | <https://github.com/AntumDeluge/bin2header> | [third_party/licenses/bin2header-MIT.txt](third_party/licenses/bin2header-MIT.txt) |
| Keystone headers | `third_party/keystone/include` | as Keystone | as Keystone | as Keystone | [third_party/keystone/](third_party/keystone/) |
| kstuff-lite sources | `third_party/kstuff-lite` (submodule) | as kstuff above; its `libtomcrypt` submodule (public domain / Unlicense) is not linked into `kstuff.elf` | as above | as above | in the submodule |

Payloads listed in the Payload Center catalog (`payloads.json`) are downloaded
on the user's request and are not part of this repository or the release ELF;
see [NOTICE.md](NOTICE.md#payload-center-catalog).

## Notes

### Source for embedded GPL binaries

`shadowmountplus.elf`, `ps5debug.elf`, `web-file-mgr.elf` and `kstuff.elf`
(loader part) are GPL-3.0 object code
conveyed inside the release ELF. GPLv3 section 6(d) allows pointing to the
source on another server only while that source stays available; their
corresponding source is ShadowMountPlus tag `1.7beta12`, ps5debug-NG tag
`1.3.3`, PS5 Web File Manager tag `v1.15b` and kstuff-lite commit
`aaf921e` (this repository's submodule). Attaching those source archives to
each release (or mirroring them) keeps that obligation met if upstream
removes them.
