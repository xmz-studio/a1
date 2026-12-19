// start.hpp
#pragma once
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <signal.h>
#include <string>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#define _a1_log_target a1ctl
#include <a1/core/log.hpp>

#include <a1/core/a1/kill_pid.hpp>
#include <a1/core/config.hpp>
#include <a1/core/ctl/aux.hpp>
#include <a1/core/program_name.hpp>
#include <src/bin/bundle/bundle.hpp>

#include <libxmz/aux.hpp>
#include <libxmz/io.hpp>

namespace a1ctl {

	// forward declaration to prevent compilation errors
	inline int check_a1_running();
	inline int check_config_conflict();

	namespace _ {
		inline void close_fds_from(int from)
		{
			long maxfd = ::sysconf(_SC_OPEN_MAX);
			if (maxfd < 0)
				maxfd = 1024;
			for (int fd = from; fd < maxfd; ++fd)
				::close(fd);
		}

		inline void redirect_stdio(const std::string &log_dir)
		{
			int out_fd = ::open((log_dir + "/a1.log").c_str(),
			                    O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC,
			                    0644);
			if (out_fd >= 0) {
				::dup2(out_fd, STDOUT_FILENO);
				if (out_fd != STDOUT_FILENO)
					::close(out_fd);
			}
			int err_fd = ::open((log_dir + "/a1error.log").c_str(),
			                    O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC,
			                    0644);
			if (err_fd >= 0) {
				::dup2(err_fd, STDERR_FILENO);
				if (err_fd != STDERR_FILENO)
					::close(err_fd);
			}
			int null_fd = ::open("/dev/null", O_RDONLY | O_CLOEXEC);
			if (null_fd >= 0) {
				::dup2(null_fd, STDIN_FILENO);
				if (null_fd != STDIN_FILENO)
					::close(null_fd);
			}
		}

		inline int spawn_detached(const std::string &path,
		                          const std::string &progname,
		                          const std::string &log_dir,
		                          const char *env_jb = nullptr)
		{
			pid_t child1 = ::fork();
			if (child1 < 0)
				return -1;
			if (child1 == 0) {
				if (::setsid() < 0)
					_exit(1);

				pid_t grandchild = ::fork();
				if (grandchild < 0)
					_exit(1);
				if (grandchild > 0)
					_exit(0);

				::chdir("/");
				redirect_stdio(log_dir);
				close_fds_from(3);

				if (env_jb)
					::setenv("jb", env_jb, 1);
				::execl(path.c_str(), progname.c_str(), (char *)nullptr);
				_exit(127);
			}
			::waitpid(child1, nullptr, 0);
			return 0;
		}

		inline std::string resolve_backend(const a1::config::jb_path &g_jb,
		                                   bool &is_script)
		{
			std::string script = g_jb.jb + "/usr/local/bin/a1";
			if (xmz::aux::is_file(script)) {
				is_script = true;
				return script;
			}
			is_script = false;
			return g_jb.a1_dir + "/bin/cxxa1";
		}

	} /* namespace _ */

	inline int start_a1_impl(bool foreground)
	{
		a1::config::jb_path g_jb;
		if (foreground) {
			std::string script = g_jb.jb + "/usr/local/bin/a1";
			a1_log("start a1 optimization (foreground mode)...");
			a1::kill_pid();
			sleep(1);
			xmz::println("_______________________________________________");
			if (xmz::aux::is_file(script)) {
				::execl(script.c_str(),
				        a1::config::program_name::a1,
				        (char *)nullptr);
				a1_err_log("exec failed: ", std::strerror(errno));
				return 1;
			}
			a1_err_log("unable to find a1 script", script);
			return 1;
		}

		xmz::println("start a1 optimization...");

		if (check_a1_running() == 0) {
			xmz::println("a1 is already running");
			xmz::println("use 'a1ctl restart' to restart a1");
			return 1;
		}

		if (check_config_conflict() != 0) {
			a1_err_log("configuration conflict, startup has stopped");
			return 1;
		}

		a1::kill_pid();
		sleep(2);

		bool is_script = false;
		std::string backend = _::resolve_backend(g_jb, is_script);

		a1_log("pull up a1 service...");
		const char *env_jb =
		    (std::getenv("jb") != nullptr) ? nullptr : g_jb.jb.c_str();

		if (_::spawn_detached(
		        backend, a1::config::program_name::a1, g_jb.a1_dir, env_jb) !=
		    0) {
			a1_err_log("fork failed: ", std::strerror(errno));
			return 1;
		}

		sleep(2);

		int pid = a1::bin::bundle_pid("cxxa1");
		if (pid != -1) {
			a1_log("a1 has been activated(pid: ", pid, ")");
			return 0;
		}

		if (is_script) {
			a1_err_log(
			    "a1 startup failed via script, trying cxxa1 fallback...");
			std::string bin = g_jb.a1_dir + "/bin/cxxa1";
			if (_::spawn_detached(
			        bin, a1::config::program_name::a1, g_jb.a1_dir, env_jb) ==
			    0) {
				sleep(1);
				int pid2 = a1::bin::bundle_pid("cxxa1");
				if (pid2 != -1) {
					a1_log("a1 has been activated(pid: ", pid2, ")");
					return 0;
				}
			}
		}

		a1_err_log("a1 failed to start!");
		return 1;
	}

	inline void start_a1_service()
	{
		a1::config::jb_path g_jb;
		a1_log("check the configuration...");
		if (check_config_conflict() != 0) {
			a1_err_log("configuration conflict, startup has stopped");
			return;
		}

		a1::kill_pid();
		sleep(1);

		bool is_script = false;
		std::string backend = _::resolve_backend(g_jb, is_script);
		if (backend.empty()) {
			a1_err_log("a1 backend not found");
			return;
		}

		const char *env_jb =
		    (std::getenv("jb") != nullptr) ? nullptr : g_jb.jb.c_str();
		a1_log("pull up a1 service...");
		if (_::spawn_detached(
		        backend, a1::config::program_name::a1, g_jb.a1_dir, env_jb) !=
		    0) {
			a1_err_log("fork failed: ", std::strerror(errno));
			return;
		}

		sleep(2);
		int pid = a1::bin::bundle_pid("cxxa1");
		if (pid != -1)
			a1_log("a1 has been activated(pid: ", pid, ")");
		else
			a1_err_log("a1 startup failed");
	}

	inline int start_a1()
	{
		return start_a1_impl(/*foreground=*/false);
	}

	inline void start_a1_foreground()
	{
		(void)start_a1_impl(/*foreground=*/true);
	}
} /* namespace a1ctl */

#undef _a1_log_target
#undef _a1_log_flag
