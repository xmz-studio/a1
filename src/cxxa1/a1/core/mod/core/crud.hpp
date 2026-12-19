// curd.hpp
#pragma once
#include <string>
#include <algorithm>

#include <libxmz/io.hpp>
#include <libxmz/str.hpp>
#include <libxmz/time.hpp>

#define _a1_log_target a1mod
#include <a1/core/log.hpp>

#include <a1/core/config.hpp>
#include <a1/core/myini.hpp>
#include <a1/core/mod/core/define.hpp>
#include <a1/core/mod/core/save_db.hpp>

namespace a1mod {
    // add module to database
    inline void add_to_db(const module_entry& entry) {
        g_module_db.modules[entry.package] = entry;
        g_module_db.last_updated           = xmz::get_time_str();
        g_module_db.enabled_modules.push_back(entry.package);
        a1_log("added to database: ", entry.package);
        save_db_to_file();
    }
    // remove module from database
    inline bool remove_from_db(const std::string& package) {
        auto it = g_module_db.modules.find(package);
        if (it == g_module_db.modules.end()) {
            a1_err_log("module not found: ", package);
            return false;
        }
        g_module_db.modules.erase(it);
        // remove from enabled/disabled lists
        auto& enabled = g_module_db.enabled_modules;
        enabled.erase(std::remove(enabled.begin(), enabled.end(), package),
					  enabled.end());
        auto& disabled = g_module_db.disabled_modules;
        disabled.erase(std::remove(disabled.begin(), disabled.end(), package),
					   disabled.end());
        g_module_db.last_updated = xmz::get_time_str();
        save_db_to_file();
        return true;
    }
    // list modules
    inline void list_modules() {
        a1::config::jb_path g_jb;
        a1::ini::ini_parser parser;
        std::string db_path = g_jb.mod_dir + "/module.db.ini";
        if (!parser.parse_file(db_path)) {
            a1_err_log("failed to parse module database");
            return;
        }
        auto sections = parser.get_sec();
        if (sections.empty()) {
            a1_err_log("  no modules installed");
            return;
        }
        xmz::println("installed modules");
        for (const auto& section : sections) {
            if (section.empty()) continue;
            std::string name			= parser.get(section, "name", "");
            std::string version			= parser.get(section, "version", "");
            std::string author			= parser.get(section, "author", "");
            std::string maintainer		= parser.get(section, "maintainer", "");
            std::string description		= parser.get(section, "description", "");
            std::string depends_str		= parser.get(section, "depends", "");
            std::string depends_apt_str = parser.get(section, "depends_apt", "");
            std::string enabled_str		= parser.get(section, "enabled", "true");
            xmz::println("");
			xmz::println("  " + section + ":" + name + " (v" + version + ")");
			xmz::println("    author:" + author + ", maintainer: " + maintainer);
			xmz::println("    description:" + description);
            if (!depends_str.empty()) {
				xmz::println("    dependencies:");
                auto deps = xmz::str::split(depends_str, ",");
                for (const auto& dep : deps) {
                    std::string trimmed = xmz::str::trim(dep);
                    if (!trimmed.empty()) xmz::println("      - " + trimmed);
                }
            }
            if (!depends_apt_str.empty()) {
                xmz::println("    system dependencies:");
                auto deps_apt = xmz::str::split(depends_apt_str, ",");
                for (const auto& dep : deps_apt) {
                    std::string trimmed = xmz::str::trim(dep);
                    if (!trimmed.empty()) xmz::println("      - " + trimmed);
                }
            }
            bool enabled = (enabled_str == "true" || enabled_str == "1" || enabled_str == "yes");
            xmz::println("    Status:" + std::string(enabled ? "Enabled" : "Disabled"));
        }
    }
    // enable module
    inline void enable_module(const std::string& package) {
        auto& disabled = g_module_db.disabled_modules;
        auto it = std::find(disabled.begin(), disabled.end(), package);
        if (it != disabled.end()) disabled.erase(it);
        if (!g_module_db.is_enabled(package))
			g_module_db.enabled_modules.push_back(package);
        a1_log("module enabled: ", package);
    }
    // disable module
    inline void disable_module(const std::string& package) {
        auto& enabled = g_module_db.enabled_modules;
        auto it = std::find(enabled.begin(), enabled.end(), package);
        if (it != enabled.end()) enabled.erase(it);
        if (!g_module_db.is_disabled(package))
			g_module_db.disabled_modules.push_back(package);
        a1_log("module disabled:", package);
    }
} /* namespace a1mod */
#undef _a1_log_target
#undef _a1_log_flag


