/* Copyright (C) 2025 OnionHEN / LightningMods — OnPress system settings domain */
#include <onion/distribution.h>
#include "onpress.hpp"
#include "toolbox_i18n.hpp"
#include <onion/notify_i18n.h>
#include "x5guard/diag.hpp"
#include "x5guard/dumper.hpp"
#include "aniketos_shell/rn_scripts/rn_reload.hpp"
#include <cstdlib>

#ifndef ONION_REPORT_URL
#define ONION_REPORT_URL ""
#endif

static OnPressResult id_start_opt(OnPressContext &ctx) {
  char *end = nullptr;
  const long selected = std::strtol(ctx.value.c_str(), &end, 10);
  if (end == ctx.value.c_str() || *end != '\0' ||
      (selected != onion::kStartupOpenNone &&
       selected != onion::kStartupOpenHomeMenu)) {
    LOG_WARN("Rejected unsupported startup destination: %s",
             ctx.value.c_str());
    return OnPressResult::EarlyReturn;
  }

  const int destination = static_cast<int>(selected);
  if (destination == g_settings.startup_open_after_load) {
    return OnPressResult::EarlyReturn;
  }

  g_settings.startup_open_after_load = destination;
  LOG_INFO("Startup destination: %s",
           destination == onion::kStartupOpenHomeMenu ? "home_menu" : "none");
  return OnPressResult::Handled;
}

static OnPressResult id_log_level(OnPressContext &ctx) {
  char *end = nullptr;
  const long selected = std::strtol(ctx.value.c_str(), &end, 10);
  if (end == ctx.value.c_str() || *end != '\0' ||
      selected < onion::kLogLevelOff ||
      selected > static_cast<long>(ONION_LOG_COMPILE_LEVEL)) {
    LOG_WARN("Rejected unsupported log level: %s", ctx.value.c_str());
    return OnPressResult::EarlyReturn;
  }

  const int level = static_cast<int>(selected);
  if (level == g_settings.log_level) {
    return OnPressResult::EarlyReturn;
  }

  LOG_INFO("Changing log level from %s to %s",
           onion_log_level_name(
               static_cast<onion_log_level>(g_settings.log_level)),
           onion_log_level_name(static_cast<onion_log_level>(level)));
  g_settings.log_level = level;
  ctx.reload_main = true;
  ctx.reload_util = true;
  return OnPressResult::Handled;
}

static OnPressResult id_debug_jb(OnPressContext &ctx) {
  if (atoi(ctx.value.c_str()) == g_settings.debug_app_jb_msg) {
    LOG_WARN("Debug JB already %s",
                g_settings.debug_app_jb_msg ? "Enabled" : "Disabled");
    return OnPressResult::EarlyReturn;
  }
  g_settings.debug_app_jb_msg = !g_settings.debug_app_jb_msg;
  ctx.reload_main = true;
  return OnPressResult::Handled;
}

static OnPressResult id_debug_plugins(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.pluginloader_notify)
    return OnPressResult::EarlyReturn;
  g_settings.pluginloader_notify = enabled;
  ctx.reload_main = true;
  return OnPressResult::Handled;
}

static OnPressResult id_x5guard_psn_blocker(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.x5guard_psn_blocker)
    return OnPressResult::EarlyReturn;
  g_settings.x5guard_psn_blocker = enabled;
  LOG_INFO("x5Guard PlayStation Network Blocker: %s", enabled ? "on" : "off");
  return OnPressResult::Handled;
}

static OnPressResult id_x5guard_diag_auto(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.x5guard_diag_send)
    return OnPressResult::EarlyReturn;
  g_settings.x5guard_diag_send = enabled;
  return OnPressResult::Handled;
}

static OnPressResult id_x5guard_alerts(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.x5guard_alerts)
    return OnPressResult::EarlyReturn;
  g_settings.x5guard_alerts = enabled;
  return OnPressResult::Handled;
}

static OnPressResult id_x5guard_dns(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.x5guard_dns)
    return OnPressResult::EarlyReturn;
  g_settings.x5guard_dns = enabled;
  ctx.reload_util = true; /* util starts or stops the DNS server on the reload */
  LOG_INFO("x5Guard built-in DNS: %s", enabled ? "on" : "off");
  return OnPressResult::Handled;
}

static OnPressResult id_x5guard_dump(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.x5guard_dumper)
    return OnPressResult::EarlyReturn;
  g_settings.x5guard_dumper = enabled;
  LOG_INFO("[X5GUARD:DUMP] System UI Dumper %s, folder %s", enabled ? "on" : "off",
           X5Guard::Dumper::Folder());
  return OnPressResult::Handled;
}

/* The dumper on, then Home, Control Center and the notification overlay
   loaded again so the system decrypts their bundles now (the presence dot's
   safe reload: on the UI thread, never into an app still starting). The
   overlay goes last, after this toast has been shown, since it draws it. */
static OnPressResult id_x5guard_dump_now(OnPressContext &ctx) {
  ctx.dirty = !g_settings.x5guard_dumper;
  g_settings.x5guard_dumper = true;
  LOG_INFO("[X5GUARD:DUMP] dump now: reloading Home, Control Center and the "
           "notification overlay");
  shellui_request_presence_reload(0, true);
  shellui_request_overlay_reload(6000);
  notify("%s", toolbox_i18n::format("x5guard.dump.reloading_fmt",
                                    X5Guard::Dumper::Folder()).c_str());
  return OnPressResult::Consumed;
}

/* Asked to confirm by the button itself (toolbox_xml.cpp). */
static OnPressResult id_x5guard_dump_delete(OnPressContext &ctx) {
  ctx.dirty = false;
  unsigned long long bytes = 0;
  int files = 0;
  const char *key = "x5guard.dump.delete_failed";
  if (X5Guard::Dumper::FolderUsage(&bytes, &files) && files == 0)
    key = "x5guard.dump.delete_empty";
  else if (X5Guard::Dumper::DeleteAll())
    key = "x5guard.dump.deleted";
  notify("%s", toolbox_i18n::tr(key));
  return OnPressResult::Consumed;
}

/* Util asks the relay what it has and uploads the rest; its toast says how
   it went. Never started by itself. */
static OnPressResult id_x5guard_dump_send(OnPressContext &ctx) {
  ctx.dirty = false;
  if (!ONION_REPORT_URL[0]) {
    notify("%s", toolbox_i18n::tr("x5guard.dump.send_unavailable"));
    return OnPressResult::Consumed;
  }
  unsigned long long bytes = 0;
  int files = 0;
  if (X5Guard::Dumper::FolderUsage(&bytes, &files) && files == 0) {
    notify("%s", toolbox_i18n::tr("x5guard.dump.send_none"));
    return OnPressResult::Consumed;
  }
  std::string state;
  const char *key =
      !IPC_Client::getInstance(true).IPCSendCommand(BREW_UTIL_SEND_DUMPS, state)
          ? "x5guard.dump.send_failed"
      : state == "queued" ? "x5guard.dump.sending"
      : state == "busy"   ? "x5guard.dump.send_busy"
      : state == "off"    ? "x5guard.dump.send_unavailable"
                          : "x5guard.dump.send_failed";
  notify("%s", toolbox_i18n::tr(key));
  return OnPressResult::Consumed;
}

/* Shown to players: the /data view of the report diag.cpp writes. */
static constexpr const char *kDiagReportPath =
    ONION_DIST_DATA_ROOT "/x5guard_diag.json";

static OnPressResult id_x5guard_diag_write(OnPressContext &ctx) {
  ctx.dirty = false;
  if (X5Guard::Diag::WriteReport().empty())
    notify("%s", toolbox_i18n::tr("x5guard.diag.write_failed"));
  else
    notify("%s", toolbox_i18n::format("x5guard.diag.written_fmt",
                                      kDiagReportPath).c_str());
  return OnPressResult::Consumed;
}

/* Util packs and sends it through the error report relay. */
static OnPressResult id_x5guard_diag_send(OnPressContext &ctx) {
  ctx.dirty = false;
  if (!ONION_REPORT_URL[0]) {
    notify("%s", toolbox_i18n::format("x5guard.diag.no_relay_fmt",
                                      kDiagReportPath).c_str());
    return OnPressResult::Consumed;
  }
  if (!g_settings.x5guard_diag_send) {
    notify("%s", toolbox_i18n::tr("x5guard.diag.send_off"));
    return OnPressResult::Consumed;
  }
  if (X5Guard::Diag::WriteReport().empty())
    LOG_WARN("x5Guard report not rewritten; sending the last one");
  std::string state;
  if (!IPC_Client::getInstance(true).IPCSendCommand(
          BREW_UTIL_SEND_X5GUARD_DIAG, state)) {
    notify("%s", toolbox_i18n::tr("x5guard.diag.send_failed"));
    return OnPressResult::Consumed;
  }
  const char *key = state == "queued" ? "x5guard.diag.sending"
                    : state == "busy"  ? "x5guard.diag.busy"
                    : state == "limit" ? "x5guard.diag.limit"
                                       : nullptr;
  if (key)
    notify("%s", toolbox_i18n::tr(key));
  else /* "off": config.ini changed under the Toolbox */
    notify("%s", toolbox_i18n::tr("x5guard.diag.send_off"));
  return OnPressResult::Consumed;
}

static OnPressResult id_app_jailbreak_enabled(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.app_jailbreak_enabled) {
    LOG_WARN("App jailbreak listener already %s",
             enabled ? "Enabled" : "Disabled");
    return OnPressResult::EarlyReturn;
  }
  g_settings.app_jailbreak_enabled = enabled;
  ctx.reload_main = true;
  return OnPressResult::Handled;
}

static OnPressResult id_app_jailbreak_allow_all(OnPressContext &ctx) {
  const bool enabled = value_as_int(ctx);
  if (enabled == g_settings.app_jailbreak_allow_all) {
    LOG_WARN("Allow all app jailbreaks already %s",
             enabled ? "Enabled" : "Disabled");
    return OnPressResult::EarlyReturn;
  }
  g_settings.app_jailbreak_allow_all = enabled;
  ctx.reload_main = true;
  return OnPressResult::Handled;
}

static OnPressResult id_custom_game_opts(OnPressContext &ctx) {
  if (atoi(ctx.value.c_str()) == g_settings.onionhen_game_opts) {
    LOG_WARN(ONION_DIST_NAME " Game Options already %s",
                g_settings.onionhen_game_opts ? "Enabled" : "Disabled");
    return OnPressResult::EarlyReturn;
  }
  g_settings.onionhen_game_opts = !g_settings.onionhen_game_opts;
  LOG_DEBUG(ONION_DIST_NAME " Game Options: %s",
              g_settings.onionhen_game_opts ? "Enabled" : "Disabled");
  return OnPressResult::Handled;
}

static OnPressResult id_ui_lang(OnPressContext &ctx) {
  int v = atoi(ctx.value.c_str());
  if (v < onion::kUiLanguageSystem || v > onion::kUiLanguageTh)
    v = onion::kUiLanguageSystem;
  if (v == g_settings.ui_lang)
    return OnPressResult::EarlyReturn;
  g_settings.ui_lang = v;
  LOG_DEBUG("UI language: %s", onion::language_name(v));
  toolbox_i18n::apply_system_or_ui_lang(v);
  /* Language is process-local. This only re-reads config.ini in daemon/util
     (LoadSettings); it does not inject or restart SceShellUI. Cheat toasts
     are sent by util, so it must apply the new language too. */
  ctx.reload_main = true;
  ctx.reload_util = true;
  /* XML is built when the page opens; current tree stays in the old language. */
  notify("notify.lang.saved");
  return OnPressResult::Handled;
}

static OnPressResult id_rest_1(OnPressContext &ctx) {
  char *end = nullptr;
  const long selected = std::strtol(ctx.value.c_str(), &end, 10);
  if (end == ctx.value.c_str() || *end != '\0' ||
      selected < onion::kRestModeDelayMinSeconds ||
      selected > onion::kRestModeDelayMaxSeconds) {
    LOG_WARN("Rejected Rest Mode delay: %s", ctx.value.c_str());
    return OnPressResult::EarlyReturn;
  }
  const uint64_t delay = static_cast<uint64_t>(selected);
  if (delay == g_settings.rest_mode_delay_seconds) {
    return OnPressResult::EarlyReturn;
  }
  g_settings.rest_mode_delay_seconds = delay;
  ctx.reload_main = true;
  LOG_INFO("Rest Mode toolbox delay: %llu s",
           static_cast<unsigned long long>(delay));
  return OnPressResult::Handled;
}

static OnPressResult id_enable_fan_speed(OnPressContext &ctx) {
  if (atol(ctx.value.c_str()) == g_settings.enable_fan_speed) {
    LOG_WARN("Fan speed control already %s",
                g_settings.enable_fan_speed ? "Enabled" : "Disabled");
    return OnPressResult::EarlyReturn;
  }
  g_settings.enable_fan_speed = !g_settings.enable_fan_speed;
  IPC_Client::getInstance(false).Set_Fan_Threshold(g_settings.fan_threshold,
                                                   g_settings.enable_fan_speed);
  return OnPressResult::Handled;
}

static OnPressResult id_fan_speed(OnPressContext &ctx) {
  int &fan_speed = g_settings.fan_threshold;
  fan_speed = atoi(ctx.value.c_str());
  if (!g_settings.enable_fan_speed) {
    notify("notify.fan.not_enabled");
    return OnPressResult::EarlyReturn;
  }
  LOG_DEBUG("Setting fan speed to %d%%", fan_speed);
  IPC_Client::getInstance(false).Set_Fan_Threshold(fan_speed,
                                                   g_settings.enable_fan_speed);
  return OnPressResult::Handled;
}

static OnPressResult id_cheats_mirror(OnPressContext &ctx) {
  char *end = nullptr;
  const long selected = std::strtol(ctx.value.c_str(), &end, 10);
  if (end == ctx.value.c_str() || *end != '\0' ||
      (selected != onion::kCheatsMirrorAuto &&
       selected != onion::kCheatsMirrorGithub &&
       selected != onion::kCheatsMirrorCnb)) {
    LOG_WARN("Rejected unsupported cheats mirror: %s", ctx.value.c_str());
    return OnPressResult::EarlyReturn;
  }
  const int mirror = static_cast<int>(selected);
  if (mirror == g_settings.cheats_mirror) {
    return OnPressResult::EarlyReturn;
  }
  g_settings.cheats_mirror = mirror;
  ctx.reload_util = true;
  LOG_INFO("Cheats mirror: %d", mirror);
  return OnPressResult::Handled;
}

static OnPressResult id_cheats_shortcut(OnPressContext &ctx) {
  if (atoi(ctx.value.c_str()) == g_settings.cheats_shortcut_opt) {
    LOG_WARN("Cheats_shortcut already %i", g_settings.cheats_shortcut_opt);
    return OnPressResult::EarlyReturn;
  }
  Cheats_Shortcut opt = (Cheats_Shortcut)atoi(ctx.value.c_str());
  if (opt == CHEATS_SINGLE_SHARE) {
    if (g_settings.toolbox_shortcut_opt == TOOLBOX_SINGLE_SHARE) {
      notify("notify.shortcut.toolbox_cheats");
      return OnPressResult::EarlyReturn;
    }
  } else if (opt == CHEATS_LONG_SHARE) {
    if (g_settings.toolbox_shortcut_opt == TOOLBOX_LONG_SHARE) {
      notify("notify.shortcut.toolbox_cheats_long");
      return OnPressResult::EarlyReturn;
    }
  }
  g_settings.cheats_shortcut_opt = static_cast<int>(opt);
  return OnPressResult::Handled;
}

static OnPressResult id_toolbox_shortcut(OnPressContext &ctx) {
  if (atoi(ctx.value.c_str()) == g_settings.toolbox_shortcut_opt) {
    LOG_WARN("toolbox_shortcut_opt already %i",
                g_settings.toolbox_shortcut_opt);
    return OnPressResult::EarlyReturn;
  }
  Toolbox_Shortcut opt = (Toolbox_Shortcut)atoi(ctx.value.c_str());
  if (opt == TOOLBOX_SINGLE_SHARE) {
    if (g_settings.cheats_shortcut_opt == CHEATS_SINGLE_SHARE) {
      notify("notify.shortcut.cheats_toolbox");
      return OnPressResult::EarlyReturn;
    }
  } else if (opt == TOOLBOX_LONG_SHARE) {
    if (g_settings.cheats_shortcut_opt == CHEATS_LONG_SHARE) {
      notify("notify.shortcut.cheats_toolbox_long");
      return OnPressResult::EarlyReturn;
    }
  }
  g_settings.toolbox_shortcut_opt = static_cast<int>(opt);
  return OnPressResult::Handled;
}

static const OnPressExactEntry kExact[] = {
    {"id_start_opt", id_start_opt},
    {"id_log_level", id_log_level},
    {"id_app_jailbreak_enabled", id_app_jailbreak_enabled},
    {"id_app_jailbreak_allow_all", id_app_jailbreak_allow_all},
    {"id_debug_jb", id_debug_jb},
    {"id_debug_plugins", id_debug_plugins},
    {"id_x5guard_psn_blocker", id_x5guard_psn_blocker},
    {"id_x5guard_alerts", id_x5guard_alerts},
    {"id_x5guard_dns", id_x5guard_dns},
    {"id_x5guard_diag_auto", id_x5guard_diag_auto},
    {"id_x5guard_diag_write", id_x5guard_diag_write},
    {"id_x5guard_diag_send", id_x5guard_diag_send},
    {"id_x5guard_dump", id_x5guard_dump},
    {"id_x5guard_dump_now", id_x5guard_dump_now},
    {"id_x5guard_dump_delete", id_x5guard_dump_delete},
    {"id_x5guard_dump_send", id_x5guard_dump_send},
    {"id_custom_game_opts", id_custom_game_opts},
    {"id_ui_lang", id_ui_lang},
    {"id_rest_1", id_rest_1},
    {"id_enable_fan_speed", id_enable_fan_speed},
    {"id_fan_speed", id_fan_speed},
    {"id_cheats_mirror", id_cheats_mirror},
    {"id_cheats_shortcut", id_cheats_shortcut},
    {"id_toolbox_shortcut", id_toolbox_shortcut},
};

const OnPressExactEntry *onpress_system_exact(size_t *count) {
  *count = sizeof(kExact) / sizeof(kExact[0]);
  return kExact;
}
