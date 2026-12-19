// adjust_process_auto.hpp
#pragma once
#include <string>
#include <cstdlib>
#include <cerrno>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <unistd.h>

#define _a1_log_target a1
#include <a1/core/log.hpp>

#include <a1/core/a1/set.hpp>
#include <src/bin/bundle/bundle.hpp>
#include <a1/core/a1cfg.hpp>

namespace a1 {
    inline int adjust_process_auto_impl(int pid, const char* process_name, const char* priority_str) {
        std::string proc_name;
        // process_name
        if (process_name == nullptr && pid <= 0) {
            a1_err_log("adjust_process_auto_impl: need either pid or process_name");
            return 1;
        }
    
        if (process_name != nullptr) { proc_name = process_name; }

        if (pid <= 0 && !proc_name.empty()) {
            pid = a1::bin::bundle_pid(proc_name.c_str());
            if (pid <= 0) {
                a1_err_log("cannot find pid for process: ", proc_name);
                return 1;
            }
        }

        if (proc_name.empty() && pid > 0) proc_name = a1::bin::pid_bundle(pid);

        if (priority_str == nullptr) {
            a1_err_log("adjust_process_auto_impl: need priority!");
            return 1;
        }
    
        int priority = DEFAULT_PRIORITY;
        try {
            priority = std::stoi(priority_str);
        } catch (...) {
            a1_err_log("invalid priority value: ", priority_str);
            return 1;
        }

        if (kill(pid, 0) == -1) {
            if (errno == ESRCH) {
                a1_err_log("process", pid, "does not exist");
                return 1;
            }
            a1_err_log("cannot access process", pid);
            return 1;
        }

        int renice_value = priority - 20;
        if (renice_value < -20) renice_value = -20;
        if (renice_value > 19) renice_value = 19;
    
        bool success = false;

        if (a1::set::priority_renice(pid, priority)) {
            a1_log("[auto]", proc_name, "(pid: ", pid, ") ->", priority);
            success = true;
        } else {
            a1_err_log("failed to set renice for pid", pid);
        }

        if (!success && a1::set::priority_jetsamctl(pid, priority)) {
            a1_log("[auto]", proc_name, "(pid: ", pid, ") -> jetsam", priority);
            success = true;
        } else if (!success) {
            a1_err_log("failed to set jetsam priority for pid", pid);
        }
    
        return success ? 0 : 1;
    }

    inline int adjust_process_auto(int pid, const char *priority) { return adjust_process_auto_impl(pid, nullptr, priority); }
    inline int adjust_process_auto(const char *process_name, const char *priority) { int pid = -1; return adjust_process_auto_impl(pid, process_name, priority); }
    inline int adjust_process_auto(int pid, const char *process_name, const char *priority) { return adjust_process_auto_impl(pid, process_name, priority); }
} /* namespace a1 */
#undef _a1_log_target
#undef _a1_log_flag

