#!/usr/bin/env bash
# Sync / build external dependencies for AniketosHEN.
#
# Embedded payload input: kstuff.elf
# Also embedded: shadowmountplus.elf (ShadowMountPlus 1.7beta12, GPL-3.0)
# Also embedded: ps5debug.elf (ps5debug-NG 1.3.3, GPL-3.0) and
#   web-file-mgr.elf (PS5 Web File Manager v1.15b, GPL-3.0)
# Also built from source: onion_elfldr.elf (private 9020 runtime loader)
# Removed: external elfldr.elf (9021 service), ps5-app-dumper, Byepervisor/hen.bin
#
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TP="${ROOT}/third_party"
CACHE="${ONIONHEN_CACHE_DIR:-${ROOT}/.cache/dependencies}"

PS5_PAYLOAD_SDK="${PS5_PAYLOAD_SDK:-}"
FROM_SOURCE=0
STUB_MISSING=0
INIT_SUBMODULES=0
FORCE_DOWNLOAD=0

# kstuff-ng v1.04 (local build), which supports firmware 1.00-13.60. Was
# kstuff-lite v1.11 upstream. Keep ONION_KSTUFF_MAX_FIRMWARE
# in source/bootstrapper/source/bootstrap_safety.cpp
# in step with this version.
KSTUFF_VERSION="v1.04"
KSTUFF_URL="https://github.com/EchoStretch/kstuff-ng/releases/download/${KSTUFF_VERSION}/kstuff.elf"
# Pinned: an upstream file that changed after review is refused, not embedded.
KSTUFF_SHA256="e026e08c000faba8a9efc22e37380f689f4978133ed2bfaff7f2f7d863bb0d00"
KSTUFF_SOURCE_DIR="${TP}/kstuff-lite"
# Real release blob is hundreds of KB+; stubs are tiny markers.
KSTUFF_MIN_BYTES=65536

# ShadowMountPlus 1.7beta12, loaded after kstuff and before the daemon.
SHADOWMOUNT_VERSION="1.7beta12"
SHADOWMOUNT_URL="https://github.com/drakmor/ShadowMountPlus/releases/download/${SHADOWMOUNT_VERSION}/shadowmountplus.elf"
SHADOWMOUNT_SHA256="8755172ec9bef1bff5453ea75606e0caf7c41b5963f94f5a1087e7e8c6d9b1bd"
SHADOWMOUNT_MIN_BYTES=1048576
# ps5debug-NG and the PS5 Web File Manager: unmodified release ELFs, each
# started after the Toolbox when its autoload is on.
PS5DEBUG_VERSION="1.3.3"
PS5DEBUG_URL="https://github.com/Pharaoh2k/ps5debug-NG/releases/download/${PS5DEBUG_VERSION}/ps5debug-NG_v${PS5DEBUG_VERSION}.elf"
PS5DEBUG_SHA256="f1e78d611ac432a495815a7ef7cd88f5dd9bcb60e229974acbf1d6eb4531fb4c"
WFM_VERSION="v1.15b"
WFM_URL="https://github.com/owendswang/ps5-web-file-manager/releases/download/${WFM_VERSION}/web-file-mgr-${WFM_VERSION}.elf"
WFM_SHA256="3acdc0dd415ba6929fdca84d8c6698d92c72111847aae3f27c5a698d0235d8b5"
# Both releases are hundreds of KB or more; stubs are tiny markers.
INCLUDED_MIN_BYTES=65536

log()  { printf '\n\033[1;34m==>\033[0m %s\n' "$*"; }
ok()   { printf '\033[1;32m[ok]\033[0m %s\n' "$*"; }
warn() { printf '\033[1;33m[warn]\033[0m %s\n' "$*"; }
die()  { printf '\033[1;31m[error]\033[0m %s\n' "$*" >&2; exit 1; }

usage() {
  cat <<EOF
Sync AniketosHEN external dependencies from open-source upstreams.

Submodules (under third_party/):
  kstuff-lite      https://github.com/EchoStretch/kstuff-lite
  shadowmountplus  https://github.com/drakmor/ShadowMountPlus   GPL-3.0
Release ELFs (SHA-256 pinned):
  ps5debug-NG      https://github.com/Pharaoh2k/ps5debug-NG       GPL-3.0
  web-file-mgr     https://github.com/owendswang/ps5-web-file-manager GPL-3.0

Runtime-only external dependency:
  elfldr @ 9021    https://github.com/ps5-payload-dev/elfldr
                  Required only for initial bootstrap; AniketosHEN starts
                  onion_elfldr.elf @ 9020 for runtime launches.

Removed from AniketosHEN (not synced):
  external elfldr.elf (9021 service), ps5-app-dumper, Byepervisor/hen.bin

Options:
  --init-submodules   git submodule update --init --recursive
  --from-source       Require source checkouts; disable release fallbacks
  --stub-missing      Write tiny placeholders if download/build fails
  --force             Re-download/rebuild external dependencies
  -h, --help
EOF
}

while [[ $# -gt 0 ]]; do
  case "$1" in
    --from-source) FROM_SOURCE=1; shift ;;
    --stub-missing) STUB_MISSING=1; shift ;;
    --init-submodules) INIT_SUBMODULES=1; shift ;;
    --force) FORCE_DOWNLOAD=1; shift ;;
    -h|--help) usage; exit 0 ;;
    *) die "unknown option: $1" ;;
  esac
done

download() {
  local url="$1" dest="$2"
  mkdir -p "$(dirname "${dest}")"
  if command -v curl >/dev/null 2>&1; then
    curl -fsSL --retry 3 -o "${dest}.tmp" "${url}"
  elif command -v wget >/dev/null 2>&1; then
    wget -q -O "${dest}.tmp" "${url}"
  else
    return 1
  fi
  mv -f "${dest}.tmp" "${dest}"
}

place() {
  local src="$1" dest="$2"
  mkdir -p "$(dirname "${dest}")"
  cp -f "${src}" "${dest}"
  ok "$(basename "${dest}") <- ${src}"
}

file_sha256() {
  local path="$1"
  if command -v sha256sum >/dev/null 2>&1; then
    sha256sum "${path}" | awk '{print $1}'
  else
    shasum -a 256 "${path}" | awk '{print $1}'
  fi
}

download_verified() {
  local url="$1" dest="$2" expected="$3"
  if ! download "${url}" "${dest}"; then
    return 1
  fi
  if [[ "$(file_sha256 "${dest}")" != "${expected}" ]]; then
    warn "checksum mismatch for $(basename "${dest}")"
    rm -f "${dest}"
    return 1
  fi
  return 0
}

stub() {
  local dest="$1" name="$2"
  mkdir -p "$(dirname "${dest}")"
  printf 'AniketosHEN-STUB:%s\0' "${name}" > "${dest}"
  warn "STUB ${dest} (not for real hardware)"
}

need_sdk() {
  [[ -n "${PS5_PAYLOAD_SDK}" && -d "${PS5_PAYLOAD_SDK}" ]] || \
    die "PS5_PAYLOAD_SDK required to build from source"
  export PS5_PAYLOAD_SDK
  export PATH="${PS5_PAYLOAD_SDK}/bin:${PATH}"
}

init_submodules() {
  log "git submodule update --init --recursive"
  git -C "${ROOT}" submodule update --init --recursive
  ok "submodules ready"
}

kstuff_looks_cached() {
  local path="$1"
  [[ -f "${path}" ]] || return 1
  local sz
  sz="$(wc -c < "${path}" | tr -d ' ')"
  # Reject empty / AniketosHEN-STUB placeholders from --stub-missing (and the
  # OnionHEN-STUB ones an older checkout may have left in the cache).
  if [[ "${sz}" -lt "${KSTUFF_MIN_BYTES}" ]]; then
    return 1
  fi
  if head -c 32 "${path}" 2>/dev/null | grep -Eq '(AniketosHEN|OnionHEN)-STUB'; then
    return 1
  fi
  # An older or unreviewed blob in the cache is replaced, not reused.
  [[ "$(file_sha256 "${path}")" == "${KSTUFF_SHA256}" ]]
}

sync_kstuff() {
  local dest="${CACHE}/kstuff.elf"

  # Default path: reuse local blob so every build.sh does not re-hit GitHub.
  if [[ "${FORCE_DOWNLOAD}" -eq 0 && "${FROM_SOURCE}" -eq 0 ]] &&
      kstuff_looks_cached "${dest}"; then
    ok "kstuff.elf already present ($(wc -c < "${dest}" | tr -d ' ') bytes) — skip download"
    return 0
  fi

  if [[ "${FROM_SOURCE}" -eq 0 && -n "${KSTUFF_URL}" ]]; then
    log "kstuff: download kstuff-ng ${KSTUFF_VERSION}"
    if download_verified "${KSTUFF_URL}" "${dest}" "${KSTUFF_SHA256}"; then
      ok "kstuff.elf (kstuff-ng ${KSTUFF_VERSION}, sha256 verified)"
      return 0
    fi
    warn "download failed, trying submodule build"
  fi

  if [[ -d "${KSTUFF_SOURCE_DIR}" ]]; then
    need_sdk
    log "kstuff: build third_party/kstuff-lite (best-effort)"
    if [[ -x "${KSTUFF_SOURCE_DIR}/ci-ps5-kstuff-ldr.sh" ]]; then
      (cd "${KSTUFF_SOURCE_DIR}" && bash ./ci-ps5-kstuff-ldr.sh) || true
    elif [[ -f "${KSTUFF_SOURCE_DIR}/Makefile" ]]; then
      make -C "${KSTUFF_SOURCE_DIR}" -j4 || true
    fi
    local found
    found="$(find "${KSTUFF_SOURCE_DIR}" -name 'kstuff.elf' 2>/dev/null | head -1 || true)"
    if [[ -n "${found}" ]]; then
      place "${found}" "${dest}"
      [[ "$(file_sha256 "${dest}")" == "${KSTUFF_SHA256}" ]] ||
        warn "kstuff.elf built here differs from the pinned build"
      return 0
    fi
  fi

  if [[ "${STUB_MISSING}" -eq 1 ]]; then
    stub "${dest}" "kstuff.elf"
    return 0
  fi
  die "kstuff.elf unavailable (prefer release download)"
}

shadowmount_looks_cached() {
  local path="$1"
  [[ -f "${path}" ]] || return 1
  local sz
  sz="$(wc -c < "${path}" | tr -d ' ')"
  if [[ "${sz}" -lt "${SHADOWMOUNT_MIN_BYTES}" ]]; then
    return 1
  fi
  if head -c 32 "${path}" 2>/dev/null | grep -Eq '(AniketosHEN|OnionHEN)-STUB'; then
    return 1
  fi
  [[ "$(file_sha256 "${path}")" == "${SHADOWMOUNT_SHA256}" ]]
}

sync_shadowmount() {
  local dest="${CACHE}/shadowmountplus.elf"

  if [[ "${FORCE_DOWNLOAD}" -eq 0 ]] &&
      shadowmount_looks_cached "${dest}"; then
    ok "shadowmountplus.elf already present ($(wc -c < "${dest}" | tr -d ' ') bytes) -- skip download"
    return 0
  fi

  log "shadowmount: download ShadowMountPlus ${SHADOWMOUNT_VERSION}"
  if download_verified "${SHADOWMOUNT_URL}" "${dest}" "${SHADOWMOUNT_SHA256}"; then
    ok "shadowmountplus.elf (ShadowMountPlus ${SHADOWMOUNT_VERSION}, sha256 verified)"
    return 0
  fi

  if [[ "${STUB_MISSING}" -eq 1 ]]; then
    stub "${dest}" "shadowmountplus.elf"
    return 0
  fi
  die "shadowmountplus.elf unavailable (release download failed)"
}

# A pinned release ELF: reused from the cache while its checksum matches.
sync_pinned() {
  local name="$1" label="$2" url="$3" sha="$4"
  local dest="${CACHE}/${name}"
  if [[ "${FORCE_DOWNLOAD}" -eq 0 && -f "${dest}" ]] &&
      [[ "$(wc -c < "${dest}" | tr -d ' ')" -ge "${INCLUDED_MIN_BYTES}" ]] &&
      [[ "$(file_sha256 "${dest}")" == "${sha}" ]]; then
    ok "${name} already present ($(wc -c < "${dest}" | tr -d ' ') bytes) -- skip download"
    return 0
  fi
  log "${name}: download ${label}"
  if download_verified "${url}" "${dest}" "${sha}"; then
    ok "${name} (${label}, sha256 verified)"
    return 0
  fi
  if [[ "${STUB_MISSING}" -eq 1 ]]; then
    stub "${dest}" "${name}"
    return 0
  fi
  die "${name} unavailable (release download failed)"
}

main() {
  log "AniketosHEN dependency sync"
  echo "  third_party = ${TP}"
  echo "  cache       = ${CACHE}"

  mkdir -p "${CACHE}"

  if [[ "${INIT_SUBMODULES}" -eq 1 ]]; then
    init_submodules
  elif [[ ! -d "${TP}/kstuff-lite" ]]; then
    warn "submodules not checked out — run: git submodule update --init --recursive"
    warn "kstuff release downloads still work without submodules"
  fi

  sync_kstuff
  sync_shadowmount
  sync_pinned ps5debug.elf "ps5debug-NG ${PS5DEBUG_VERSION}" "${PS5DEBUG_URL}" "${PS5DEBUG_SHA256}"
  sync_pinned web-file-mgr.elf "PS5 Web File Manager ${WFM_VERSION}" "${WFM_URL}" "${WFM_SHA256}"

  log "Dependency sync done"
  ls -lah "${CACHE}/kstuff.elf" "${CACHE}/shadowmountplus.elf" \
    "${CACHE}/ps5debug.elf" "${CACHE}/web-file-mgr.elf" 2>/dev/null || true
}

main
