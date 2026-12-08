/* Copyright (C) 2025 OnionHEN / LightningMods

This program is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 3, or (at your option) any
later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING. If not, see
<http://www.gnu.org/licenses/>.
*/

#include "bootstrap_assets.h"
#include "bootstrap_config.h"
#include "bootstrap_filesystem.h"
#include "bootstrap_migration.h"
#include "bootstrap_notify.h"
#include "bootstrap_runtime.h"
#include "bootstrap_safety.h"
#include "launch_pipeline.h"
#include <onion/ready.h>
#include "payload_autostart.h"

#include <onion/conflict.h>
#include <onion/log.h>
#include <onion/proc_query.h>
#include <elfldr_remote.h>
#include <msg.hpp>
#include <cstdio>
#include <unistd.h>

extern "C" int sceSystemServiceGetAppIdOfRunningBigApp(void);

namespace {

/* Payloads and the late ShadowMountPlus go out once the Toolbox is in, not
   while the daemon has ShellUI stopped under ptrace (13.60 starts died
   there). Bounded: the daemon holds the injection back while a game runs. */
void wait_toolbox_ready() {
  constexpr int kWaitMs = 45 * 1000;
  bootstrap_step("toolbox wait");
  const pid_t shellui = onion_find_pid("SceShellUI");
  const bool ready =
      shellui > 1 ? onion_ready_wait_pid(ONION_READY_TOOLBOX, shellui, kWaitMs,
                                         250)
                  : onion_ready_wait(ONION_READY_TOOLBOX, kWaitMs, 250);
  if (!ready)
    LOG_WARN("Toolbox not ready after %d s; starting payloads anyway",
             kWaitMs / 1000);
}

/* The stack of an earlier start still runs, but its Toolbox is not in the
   ShellUI that runs now: that start crashed the system interface, which came
   back without our module, and the old daemon gave up on it. Its own
   shutdown (:9048, as scripts/shutdown_aniketoshen.py) stops util and the
   daemon and restarts ShellUI, so no copy of the module is left; kstuff
   stays. False, and this start refuses as before, when the Toolbox is up, a
   game is open, :9048 does not answer or the old daemon does not exit. */
bool unload_stale_stack() {
  /* inject ~75 s after the ShellUI restart: at 25-32 s the fat 13.42 froze,
     75-84 s was clean on both consoles; the rest of the start is ~10 s */
  constexpr unsigned kShellUiSettleSeconds = 65;
  const pid_t shellui = onion_find_pid("SceShellUI");
  if (shellui <= 1 || onion_ready_matches_pid(ONION_READY_TOOLBOX, shellui) ||
      sceSystemServiceGetAppIdOfRunningBigApp() >= 0)
    return false;
  /* A module copy claims its ShellUI first thing; with the claim there it
     runs even when its ready marker is missing (a full /system_tmp left the
     marker unwritten on the slim while the HEN worked). */
  char claim[64];
  snprintf(claim, sizeof(claim), ONION_READY_TOOLBOX_CLAIM_FMT, (int)shellui);
  if (onion_ready_is_set(claim)) {
    LOG_WARN("SceShellUI pid=%d holds a module copy's claim; not unloading",
             (int)shellui);
    return false;
  }
  /* a copy still starting in this ShellUI gets the daemon's own ready time */
  if (onion_ready_matches_pid(ONION_READY_TOOLBOX_LOADING, shellui) &&
      onion_ready_wait_pid(ONION_READY_TOOLBOX, shellui, 45 * 1000, 250))
    return false;
  LOG_WARN("running " ONION_DIST_NAME " has no Toolbox in SceShellUI pid=%d; "
           "unloading it",
           (int)shellui);
  bootstrap_notify("notify.boot.reload_stale");
  const uint32_t frame[2] = {ONION_CTRL_TCP_MAGIC, ONION_CTRL_TCP_CMD_SHUTDOWN};
  if (!elfldr_remote_send_bytes_to(ONION_CTRL_TCP_PORT,
                                   reinterpret_cast<const uint8_t *>(frame),
                                   sizeof(frame))) {
    LOG_ERROR("stale stack: the shutdown command was not taken");
    return false;
  }
  for (int ms = 0; ms < 15000 && bootstrap_stack_running(); ms += 250)
    usleep(250 * 1000);
  if (bootstrap_stack_running()) {
    LOG_ERROR("stale stack: the old daemon did not exit");
    bootstrap_notify("notify.boot.stale_stuck");
    return false;
  }
  LOG_INFO("stale stack unloaded; waiting %u s for the system interface",
           kShellUiSettleSeconds);
  for (unsigned left = kShellUiSettleSeconds; left;)
    left = sleep(left);
  /* the old daemon cannot clear the one-copy claim of a ShellUI pid any more */
  snprintf(claim, sizeof(claim), ONION_READY_TOOLBOX_CLAIM_FMT,
           (int)onion_find_pid("SceShellUI"));
  onion_ready_clear(claim);
  return true;
}

} // namespace

int main(void) {
  BootstrapConfig config{};
  if (!bootstrap_config_load(&config))
    return -1;

  if (!bootstrap_runtime_prepare())
    return -1;
  bootstrap_runtime_enable_remote_logging();
  /* claims of ShellUI processes that are gone fill the small /system_tmp */
  const pid_t shellui_now = onion_find_pid("SceShellUI");
  if (const int stale = onion_ready_clear_stale_claims(shellui_now > 1 ? shellui_now : 0))
    LOG_INFO("removed %d stale Toolbox claim(s)", stale);

  if (!bootstrap_safety_lock())
    return 0;

  const char *conflict = onion_conflict_detect();
  if (conflict) {
    LOG_ERROR("refusing start: %s already running", conflict);
    bootstrap_notify("notify.boot.conflict", conflict);
    return 0;
  }

  /* The stack can be stopped from here, but the module of the running start
     stays in ShellUI, and a second one on top of it can panic the console:
     it has to be unloaded first. */
  if (bootstrap_stack_running() && !unload_stale_stack()) {
    LOG_ERROR("refusing start: " ONION_DIST_NAME " is already running");
    bootstrap_notify("notify.boot.conflict", ONION_DIST_NAME);
    return 0;
  }

  LOG_DEBUG("============== Spawner (Bootstrapper) Started =================");
  /* Before anything else is written: a start cut short by a restart left
     its logs, and they decide how cautious this start is. */
  const onion_boot_level level = bootstrap_safety_begin(config.firmware_text);

  /* Before anything creates files under the data root: an imported file must
     never lose to a freshly generated default. */
  if (level == ONION_BOOT_NORMAL)
    bootstrap_migrate_legacy_data();
  else
    LOG_WARN("%s start: data import skipped", onion_boot_level_name(level));
  bootstrap_filesystem_create_directories();
  if (!bootstrap_filesystem_mount_system()) {
    /* it stopped by itself: the next report must not call this a crash */
    onion_boot_guard_mark_ended(ONION_BOOT_STATE_PATH);
    return -1;
  }

  LOG_DEBUG("Writing embedded assets ...");
  const bool icon_ready = bootstrap_assets_write();
  bootstrap_notify_starting(icon_ready);
  bootstrap_safety_flush(icon_ready);
  LOG_DEBUG("   Written!");

  bootstrap_filesystem_disable_updates();

  const BootstrapLaunchPlan plan = {
      .shadowmount_autoload =
          config.shadowmount_autoload && level < ONION_BOOT_MINIMAL,
      .kstuff_autoload = config.kstuff_autoload && level < ONION_BOOT_MINIMAL,
      .kstuff_user_override = level == ONION_BOOT_NORMAL,
      .launch_daemon = level < ONION_BOOT_RECOVERY,
  };
  const int launch_result =
      bootstrap_launch_services(config.firmware_version, &plan);
  if (launch_result != 0) {
    onion_boot_guard_mark_ended(ONION_BOOT_STATE_PATH);
    return launch_result;
  }

  if (level == ONION_BOOT_NORMAL) {
    wait_toolbox_ready();
    bootstrap_payload_autostart(config.payload_autostart_enabled);
    bootstrap_launch_shadowmount_late(config.firmware_version);
    bootstrap_launch_included_services(config.ps5debug_autoload,
                                       config.wfm_autoload);
  } else
    LOG_WARN("%s start: payload autostart skipped",
             onion_boot_level_name(level));
  /* util counts the start as finished only this long after the last
     payload went out (a delayed autostart payload included). */
  bootstrap_step("done");
  onion_ready_signal(ONION_FLAG_BOOTSTRAP_DONE);
  LOG_DEBUG("============== Spawner (Bootstrapper) Finished =================");
  return 0;
}
