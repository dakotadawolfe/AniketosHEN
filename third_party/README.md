# Third-party dependencies

Everything in this directory is maintained outside AniketosHEN. Keeping
external code here keeps `source/` for the project's own code (with the
exceptions listed below). Licenses, copyright lines and upstreams of every
component are in [THIRD_PARTY_LICENSES.md](../THIRD_PARTY_LICENSES.md); the
license texts are in [`licenses/`](licenses/) unless they sit next to the
component.

| Path | Form | Role in AniketosHEN | License |
|------|------|---------------------|---------|
| [`7zip_sdk/`](7zip_sdk/) | Vendored source, LZMA SDK 24.09 | LZMA decompression in the unpacker | public domain |
| [`cheat_support/`](cheat_support/) | Vendored source | `aes.c` + `mc4/aes.h` (tiny-AES-c), `base64.c` + `mc4/base64.h` (hostap), `miniz.*`, `sha256.*` (Brad Conte), used by the cheat parsers; `base64.c` and `sha256.c` also by the unpacker's update check | Unlicense, BSD-3-Clause, MIT, public domain |
| [`cjson/`](cjson/) | Vendored source, cJSON 1.7.17 (`onion_cjson.hpp` is the project's own wrapper) | JSON parsing and serialization | MIT |
| [`keystone/`](keystone/) | Headers + prebuilt archive | ShnExt cheat assembly; see [its README](keystone/README.md) | GPL-2.0 + FOSS License Exception |
| [`kstuff-lite/`](kstuff-lite/) | Pinned upstream release `v1.11` (Git submodule kept as a source fallback) | the embedded `kstuff.elf` | payload unlicensed; loader GPL-3.0-or-later |
| [`licenses/`](licenses/) | License texts | the texts THIRD_PARTY_LICENSES.md points to | — |
| [`msf_gif/`](msf_gif/) | Vendored header, msf_gif 2.4 | Animated GIF encoding for avatar fitting | MIT or public domain |
| [`qrcodegen/`](qrcodegen/) | Vendored source, QR Code generator 1.8.0 (C), unmodified | QR code of the address on the Toolbox page Connect from PC & Phone | MIT |
| [`sha1/`](sha1/) | Vendored header (Steve Reid's SHA-1, via libhijacker) | NID hashing in libhijacker | public domain |
| [`tweetnacl/`](tweetnacl/) | Vendored source, TweetNaCl 20140427, unmodified | Ed25519 signature check of a staged update in the unpacker | public domain |
| [`stb/`](stb/) | Vendored headers, stb_image 2.30, stb_image_resize2 2.50 | GIF decoding and resizing for avatar fitting | MIT or public domain |

Third-party code that lives under `source/` because it is built as one of the
project's static libraries or is a single header:

| Path | Origin | License |
|------|--------|---------|
| `source/libhijacker/` | astrelsky/libhijacker | GPL-2.0 ([LICENSE.txt](../source/libhijacker/LICENSE.txt)) |
| `source/libNidResolver/` | astrelsky/libNidResolver | GPL-2.0 ([LICENSE](../source/libNidResolver/LICENSE)) |
| `source/libNineS/`, `source/include/freebsd-helper.h` | buzzer-re/NineS | none published |
| `source/libonion_elfldr/` | John Törnblom's elfldr | GPL-3.0-or-later |
| `source/libonion_detour/` `hde64.*`, `table64.h` | hde64, Vyacheslav Patkov | BSD-2-Clause |
| `source/include/ini.h` | inih, Ben Hoyt | BSD-3-Clause |
| `tools/stubber/` | libhijacker's stub generator | GPL-2.0 ([LICENSE.txt](../tools/stubber/LICENSE.txt)) |
| `tools/bin2header.py` | AntumDeluge/bin2header | MIT |

Third-party file names retain their upstream spelling even when it differs
from the project's snake_case convention. This keeps upstream updates easy to
review.

## Downloaded or taken from the SDK at build time

- `ps5debug.elf` — ps5debug-NG 1.3.3 (GPL-3.0) and `web-file-mgr.elf` — PS5
  Web File Manager v1.15b (GPL-3.0), each downloaded and SHA-256 checked by
  `scripts/sync_dependencies.sh`, embedded unmodified.
- `shadowmountplus.elf` — ShadowMountPlus 1.7beta12 (GPL-3.0), downloaded and
  SHA-256 checked by `scripts/sync_dependencies.sh`, embedded unmodified.
- `kstuff.elf` — kstuff-lite `v1.11`, downloaded from its GitHub release and
  SHA-256 checked by `scripts/sync_dependencies.sh`, embedded unmodified (the
  submodule is only a fallback build).
- libcurl 8.18.0, OpenSSL 3.5.2, libpsl 0.21.5, zstd 1.5.6, zlib 1.3.2 and
  the Mozilla CA bundle `ca-bundle.crt`, from the PS5 payload SDK's pacbrew
  packages in `$PS5_PAYLOAD_SDK/target/user/homebrew`, statically linked into
  `util.elf` (the CA bundle is embedded with `.incbin`).
- The SDK's C runtime and LLVM libc++ (built by the SDK's `libcxx.sh`).

Source-built or downloaded fallback dependency blobs are cached in
`.cache/dependencies/` and ignored by Git. `scripts/sync_dependencies.sh`
stages the required bootstrapper input from that cache; generated blobs do not
belong in `source/`.

```bash
git submodule update --init --recursive
./scripts/sync_dependencies.sh
```

## Runtime-only external dependency

[ps5-payload-dev/elfldr](https://github.com/ps5-payload-dev/elfldr) on port 9021
is supplied by the runtime environment for the initial bootstrap; it is not
shipped.
