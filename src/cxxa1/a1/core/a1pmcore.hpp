// a1pmcore.hpp
#pragma once

#include <string>

#include <libxmz/fs.hpp>
#include <libxmz/io.hpp>
#include <libxmz/time.hpp>

#define _a1_log_target a1pm
#include <a1/core/log.hpp>

#include <a1/core/myini.hpp>
#include <a1/core/pm/a1pm_config.hpp>
#include <a1/core/pm/all.hpp>

namespace a1pm {
	inline void add_repo(const std::string &url)
	{
		a1pm::config cfg;
		a1::ini::ini_parser pini;
		if (url.empty()) {
			a1_err_log("the url cannot be empty");
			return;
		}

		std::string name = url_to_repo_name(url);
		pini.parse_file(cfg.repo_f);
		if (!pini.get(url, url).empty()) {
			a1_err_log("repo: ", url, "already exists, will update the time");
			std::string time = xmz::get_time_str();
			pini.set(url, "last_sync", time);
			xmz::println("already exists, updated last_sync");
		} else {
			std::string time = xmz::get_time_str();
			std::string repo_text = "[" + url + "]\n" + "url: " + url + "\n" +
			                        "last_sync: " + time + "\n";
			xmz::fs::append(repo_text, cfg.repo_f);
			xmz::println("added successfully");
		}
	}

	inline void remove_repo(const std::string &url)
	{
		a1pm::config cfg;
		a1::ini::ini_parser pini;
		if (!url.empty()) {
			pini.parse_file(cfg.repo_f);
			pini.rmkey(url, "last_sync");
			pini.rmkey(url, url);
			pini.rmsec(url);
			a1_log("repo: ", url, "deleted");
		} else {
			a1_err_log("the url cannot be empty");
			return;
		}
	}

	inline void list_repos()
	{
		a1pm::config cfg;
		xmz::println("current source list");
		xmz::println(xmz::fs::readfile_str(cfg.repo_f));
	}
} /* namespace a1pm */

#undef _a1_log_target
#undef _a1_log_flag
