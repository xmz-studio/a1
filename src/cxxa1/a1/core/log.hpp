/* log.hpp */
#pragma once
#define LIBXMZ_IO_NO_AUTO_SPACE 1
#include <libxmz/log.hpp>
#define _a1_log_str(x)				#x
#define _a1_log_xstr(x)				_a1_log_str(x)
#define _a1_log_location			__FILE__ ":" _a1_log_xstr(__LINE__) ": "

#ifndef _a1_log_target
#define _a1_log_target		0
#endif

#define _a1_log_on_a1		1
#define _a1_log_on_a1ctl	1
#define _a1_log_on_a1mod	1
#define _a1_log_on_a1pm		1
#define _a1_log_on_a1test	1
#define _a1_log_on_a1tool	1

#define _a1_log_cat(a, b)		_a1_log_cat_(a, b)
#define _a1_log_cat_(a, b)		a##b
#define _a1_log_flag			_a1_log_cat(_a1_log_on_, _a1_log_target)

#if defined(_a1_log_flag) && (_a1_log_flag)
#		define a1_log(...) \
				xmz::log::custom(1, _a1_log_xstr(_a1_log_target), "->", _a1_log_location, __VA_ARGS__)
#		define a1_err_log(...) \
				xmz::log::custom(2, _a1_log_xstr(_a1_log_target), "->", _a1_log_location, __VA_ARGS__)
#else
#		define a1_log(...)				((void)0)
#		define a1_err_log(...)			((void)0)
#endif
#undef LIBXMZ_IO_NO_AUTO_SPACE

