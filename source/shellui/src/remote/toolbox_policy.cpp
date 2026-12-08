#include "remote/toolbox_policy.hpp"

#include "toolbox_route.hpp"

namespace remote_toolbox {
namespace {

bool starts(std::string_view s, std::string_view prefix) {
  return s.substr(0, prefix.size()) == prefix;
}

bool in(std::string_view id, std::initializer_list<std::string_view> list) {
  for (std::string_view entry : list)
    if (id == entry)
      return true;
  return false;
}

bool any_prefix(std::string_view id,
                std::initializer_list<std::string_view> list) {
  for (std::string_view entry : list)
    if (starts(id, entry))
      return true;
  return false;
}

/* KBM ids end in the field: key capture reads the console's keyboard. */
bool kbm_console_only(std::string_view id) {
  if (!starts(id, "id_kbm-"))
    return false;
  return in(id.substr(id.rfind('-') + 1), {"input", "suspend"});
}

std::string unescape(std::string_view text) {
  static const std::pair<std::string_view, char> kEntities[] = {
      {"&amp;", '&'}, {"&lt;", '<'}, {"&gt;", '>'}, {"&quot;", '"'},
      {"&apos;", '\''}};
  std::string out;
  for (size_t at = 0; at < text.size();) {
    bool done = false;
    if (text[at] == '&')
      for (const auto &[name, c] : kEntities)
        if (text.substr(at, name.size()) == name) {
          out += c;
          at += name.size();
          done = true;
          break;
        }
    if (!done)
      out += text[at++];
  }
  return out;
}

} // namespace

RowClass classify(std::string_view id) {
  /* A browser must never grant itself trust: only a hand on the PS5 turns
     "Access without approval" on (or off), never the web remote. */
  if (id == "id_connect_trust_all")
    return RowClass::ConsoleOnly;
  if (in(id, {"id_connect_server", "id_connect_port", "id_connect_hostname",
              "id_connect_pin"}))
    return RowClass::Disconnects;
  if (in(id, {"id_download_cheats", "id_update_check", "id_update_download",
              "id_launcher_install",
              "id_pldc_install", "id_pldc_add_source", "id_pldc_search",
              "id_pldc_clear_filter", "id_pldc_post_done",
              "id_pldc_post_installed", "id_pin_unlock", "id_pin_set",
              "id_pin_remove", "id_np_env"}) ||
      any_prefix(id, {"id_external_plugin_run_", "id_payload_update_",
                      "id_pldc_add_pick_", "id_pldc_move_", "id_pldc_pick_"}) ||
      kbm_console_only(id))
    return RowClass::ConsoleOnly;
  if (in(id, {"id_x5guard_diag_write", "id_x5guard_diag_send",
              "id_x5guard_dump_delete", "id_x5guard_dump_now",
              "id_x5guard_dump_send",
              "id_plugin_delete_kstuff", "id_activate_account",
              "id_save_rp_info", "id_update_reboot", "id_update_delete",
              "id_pldc_refresh", "id_pldc_refresh_list", "id_pldc_clear_cache",
              "id_pldc_remove", "id_pldc_post_autostart", "id_remote_play"}) ||
      any_prefix(id, {"id_external_plugin_delete_", "id_payload_remove_",
                      "id_pldc_remove_source_", "id_find_me_",
                      "id_bt_audio_forget_"}))
    return RowClass::Confirm;
  if (in(id, {"id_plugin_kstuff_autoload", "id_plugin_shadowmount_autoload",
              "id_plugin_ps5debug_autoload", "id_plugin_wfm_autoload",
              "id_pldc_master", "id_app_jailbreak_enabled",
              "id_app_jailbreak_allow_all", "id_debug_jb",
              "id_disp_titleids"}) ||
      any_prefix(id, {"id_payload_run_", "id_external_sprx_",
                      "id_external_plugin_autostart_", kPluginUiPrefix}))
    return RowClass::Trusted;
  return RowClass::Plain;
}

std::vector<Row> rows(std::string_view xml) {
  std::vector<Row> out;
  for (size_t at = xml.find('<'); at != std::string_view::npos;
       at = xml.find('<', at)) {
    ++at;
    if (at >= xml.size() || xml[at] == '/' || xml[at] == '?' || xml[at] == '!')
      continue;
    size_t name_end = at;
    while (name_end < xml.size() && xml[name_end] != ' ' &&
           xml[name_end] != '/' && xml[name_end] != '>' &&
           xml[name_end] != '\n' && xml[name_end] != '\t')
      ++name_end;
    Row row;
    row.kind = std::string(xml.substr(at, name_end - at));
    /* attributes up to the tag's end; quoted values may hold '>' or '/' */
    size_t p = name_end;
    while (p < xml.size() && xml[p] != '>') {
      if (xml[p] == ' ' || xml[p] == '\n' || xml[p] == '\t' || xml[p] == '/') {
        ++p;
        continue;
      }
      const size_t eq = xml.find('=', p);
      if (eq == std::string_view::npos || eq + 1 >= xml.size() ||
          xml[eq + 1] != '"')
        return out; /* not the XML our builder writes */
      const std::string_view key = xml.substr(p, eq - p);
      const size_t close = xml.find('"', eq + 2);
      if (close == std::string_view::npos)
        return out;
      const std::string_view value = xml.substr(eq + 2, close - eq - 2);
      if (key == "id")
        row.id = unescape(value);
      else if (key == "title")
        row.title = unescape(value);
      p = close + 1;
    }
    at = p;
    if (!row.id.empty())
      out.push_back(std::move(row));
  }
  return out;
}

bool actionable(std::string_view kind) {
  return kind == "toggle_switch" || kind == "list" || kind == "text_field" ||
         kind == "button" || kind == "option";
}

std::string resource_for(std::string_view requested, std::string_view root) {
  if (requested.empty() || requested == "root")
    return std::string(root);
  if (toolbox::settings_plugins_relative(requested, nullptr))
    return std::string(requested);
  /* a plain file name: no path, no second module */
  if (requested.find('/') != std::string_view::npos ||
      requested.find("..") != std::string_view::npos ||
      requested.size() < 5 ||
      requested.substr(requested.size() - 4) != ".xml")
    return {};
  return std::string(toolbox::kSettingsPluginsPrefix) + std::string(requested);
}

} // namespace remote_toolbox
