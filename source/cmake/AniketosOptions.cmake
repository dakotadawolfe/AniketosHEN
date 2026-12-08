# AniketosHEN build options, included by source/CMakeLists.txt.

set(ONIONHEN_SHADOWMOUNT_ELF "${ONIONHEN_ROOT}/.cache/dependencies/shadowmountplus.elf"
	CACHE FILEPATH "Path to the ShadowMountPlus ELF embedded by the bootstrapper")
set(ONIONHEN_PS5DEBUG_ELF "${ONIONHEN_ROOT}/.cache/dependencies/ps5debug.elf"
	CACHE FILEPATH "Path to the ps5debug-NG ELF embedded by the bootstrapper")
set(ONIONHEN_WFM_ELF "${ONIONHEN_ROOT}/.cache/dependencies/web-file-mgr.elf"
	CACHE FILEPATH "Path to the PS5 Web File Manager ELF embedded by the bootstrapper")

# Bug-report address shown in crash notifications (see <onion/distribution.h>).
# Left empty, the notification names the tracker without a link.
set(ANIKETOSHEN_ISSUES_URL "" CACHE STRING
	"Issue tracker URL shown in AniketosHEN crash notifications")
if(ANIKETOSHEN_ISSUES_URL)
	if(NOT ANIKETOSHEN_ISSUES_URL MATCHES "^https://[A-Za-z0-9._~:/?#@!$&'()*+,;=-]+$")
		message(FATAL_ERROR
			"ANIKETOSHEN_ISSUES_URL must be an https:// URL: ${ANIKETOSHEN_ISSUES_URL}")
	endif()
	add_compile_definitions(ONION_DIST_ISSUES_URL="${ANIKETOSHEN_ISSUES_URL}")
endif()
# Where util sends error reports (<onion/report.h>): the maintainers' relay,
# which forwards them to Discord. Empty (the default) builds without sending;
# reports then stay on the console. Never put a bot token here: the relay
# holds it, the payload only knows this URL.
set(ANIKETOSHEN_REPORT_URL "" CACHE STRING
	"http(s) URL of the error report relay (empty: do not send)")
if(ANIKETOSHEN_REPORT_URL)
	if(NOT ANIKETOSHEN_REPORT_URL MATCHES "^https?://[A-Za-z0-9._~:/?#@!$&'()*+,;=-]+$")
		message(FATAL_ERROR
			"ANIKETOSHEN_REPORT_URL must be an http(s):// URL: ${ANIKETOSHEN_REPORT_URL}")
	endif()
	add_compile_definitions(ONION_REPORT_URL="${ANIKETOSHEN_REPORT_URL}")
endif()
# Version shown to users (welcome notification, About page, Settings banner,
# error reports). Bump it for every build handed out. Empty falls back to the
# git tag, or dirty-<sha> for an untagged tree.
set(ANIKETOSHEN_VERSION "0.04v" CACHE STRING
	"Release version shown to users (empty: derive from git)")
# Updates must be signed with the release key (<onion/update_key.h>). Test
# builds may trust their own key instead: the 64 hex characters
# tools/gen_update_key.py prints. Never set either option for a release.
set(ANIKETOSHEN_UPDATE_PUBKEY "" CACHE STRING
	"Test builds only: Ed25519 public key (hex) trusted for updates instead of the release key")
option(ANIKETOSHEN_ALLOW_UNSIGNED_UPDATES
	"Test builds only: allow a Release build while the release key is still the placeholder" OFF)
if(ANIKETOSHEN_UPDATE_PUBKEY)
	if(NOT ANIKETOSHEN_UPDATE_PUBKEY MATCHES "^[0-9a-fA-F]+$")
		message(FATAL_ERROR "ANIKETOSHEN_UPDATE_PUBKEY must be 64 hex characters")
	endif()
	string(LENGTH "${ANIKETOSHEN_UPDATE_PUBKEY}" _update_key_length)
	if(NOT _update_key_length EQUAL 64)
		message(FATAL_ERROR "ANIKETOSHEN_UPDATE_PUBKEY must be 64 hex characters")
	endif()
	add_compile_definitions(ONION_UPDATE_PUBKEY_HEX="${ANIKETOSHEN_UPDATE_PUBKEY}")
	message(STATUS "Update key: test key ${ANIKETOSHEN_UPDATE_PUBKEY}")
else()
	file(STRINGS "${PROJECT_ROOT}/include/onion/update_key.h" _update_key
		REGEX "^  \"[0-9a-fA-F]+\"$")
	if(NOT _update_key MATCHES "\"([0-9a-fA-F]+)\"" OR CMAKE_MATCH_1 MATCHES "^0+$")
		if(CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT ANIKETOSHEN_ALLOW_UNSIGNED_UPDATES)
			message(FATAL_ERROR
				"The release update key in source/include/onion/update_key.h is "
				"still the placeholder. Set it, or configure a test build with "
				"ANIKETOSHEN_ALLOW_UNSIGNED_UPDATES=ON (it then rejects every update).")
		endif()
		message(STATUS "Update key: placeholder, every update is rejected")
	endif()
endif()
