/* log.hpp */
#pragma once

#include <cstdio>
#include <string>
#include <string_view>
#include <type_traits>

#define _a1_log_str(x) #x
#define _a1_log_xstr(x) _a1_log_str(x)
#define _a1_log_location __FILE__ ":" _a1_log_xstr(__LINE__) ": "

#ifndef _a1_log_target
#define _a1_log_target 0
#endif /* _a1_log_target */

#define _a1_log_on_a1 1
#define _a1_log_on_a1ctl 1
#define _a1_log_on_a1mod 1
#define _a1_log_on_a1pm 1
#define _a1_log_on_a1test 1
#define _a1_log_on_a1tool 1

#define _a1_log_cat(a, b) _a1_log_cat_(a, b)
#define _a1_log_cat_(a, b) a##b
#define _a1_log_flag _a1_log_cat(_a1_log_on_, _a1_log_target)

namespace a1::log {
	inline void put(FILE *fp, char v)
	{
		std::fputc(v, fp);
	}

	inline void put(FILE *fp, signed char v)
	{
		std::fprintf(fp, "%hhd", v);
	}

	inline void put(FILE *fp, unsigned char v)
	{
		std::fprintf(fp, "%hhu", v);
	}

	inline void put(FILE *fp, short v)
	{
		std::fprintf(fp, "%hd", v);
	}

	inline void put(FILE *fp, unsigned short v)
	{
		std::fprintf(fp, "%hu", v);
	}

	inline void put(FILE *fp, int v)
	{
		std::fprintf(fp, "%d", v);
	}

	inline void put(FILE *fp, unsigned int v)
	{
		std::fprintf(fp, "%u", v);
	}

	inline void put(FILE *fp, long v)
	{
		std::fprintf(fp, "%ld", v);
	}

	inline void put(FILE *fp, unsigned long v)
	{
		std::fprintf(fp, "%lu", v);
	}

	inline void put(FILE *fp, long long v)
	{
		std::fprintf(fp, "%lld", v);
	}

	inline void put(FILE *fp, unsigned long long v)
	{
		std::fprintf(fp, "%llu", v);
	}

	inline void put(FILE *fp, float v)
	{
		std::fprintf(fp, "%.9g", (double)v);
	}

	inline void put(FILE *fp, double v)
	{
		std::fprintf(fp, "%.17g", v);
	}

	inline void put(FILE *fp, long double v)
	{
		std::fprintf(fp, "%.21Lg", v);
	}

	inline void put(FILE *fp, bool v)
	{
		std::fputs(v ? "true" : "false", fp);
	}

	inline void put(FILE *fp, const char *v)
	{
		std::fputs(v ? v : "(null)", fp);
	}

	inline void put(FILE *fp, char *v)
	{
		std::fputs(v ? v : "(null)", fp);
	}

	inline void put(FILE *fp, const std::string &v)
	{
		std::fwrite(v.data(), 1, v.size(), fp);
	}

	inline void put(FILE *fp, std::string_view v)
	{
		std::fwrite(v.data(), 1, v.size(), fp);
	}

	template <typename T> inline void put(FILE *fp, const T &v)
	{
		if constexpr (std::is_enum_v<T>)
			put(fp, static_cast<std::underlying_type_t<T>>(v));
		else
			std::fprintf(fp, "%p", (const void *)&v);
	}

	inline void emit(FILE *fp)
	{}

	template <typename T, typename... Rest>
	inline void emit(FILE *fp, const T &first, const Rest &...rest)
	{
		put(fp, first);
		emit(fp, rest...);
	}

	template <typename... Args> inline void print(const Args &...args)
	{
		::flockfile(stdout);
		emit(stdout, args...);
		::funlockfile(stdout);
	}

	template <typename... Args> inline void println(const Args &...args)
	{
		::flockfile(stdout);
		emit(stdout, args...);
		::fputc('\n', stdout);
		::funlockfile(stdout);
	}

	template <typename... Args> inline void perr(const Args &...args)
	{
		::flockfile(stderr);
		emit(stderr, args...);
		::funlockfile(stderr);
	}

	template <typename... Args> inline void perrln(const Args &...args)
	{
		::flockfile(stderr);
		emit(stderr, args...);
		::fputc('\n', stderr);
		::funlockfile(stderr);
	}

} /* namespace a1::log */

#if defined(_a1_log_flag) && (_a1_log_flag)
#define a1_log(...)                                \
	do {                                           \
		::flockfile(stdout);                       \
		std::fprintf(stdout,                       \
		             "[%s]->%s",                   \
		             _a1_log_xstr(_a1_log_target), \
		             _a1_log_location);            \
		a1::log::emit(stdout, __VA_ARGS__);        \
		std::fputc('\n', stdout);                  \
		::funlockfile(stdout);                     \
	} while (0)
#define a1_err_log(...)                            \
	do {                                           \
		::flockfile(stderr);                       \
		std::fprintf(stderr,                       \
		             "[%s]->%s",                   \
		             _a1_log_xstr(_a1_log_target), \
		             _a1_log_location);            \
		a1::log::emit(stderr, __VA_ARGS__);        \
		std::fputc('\n', stderr);                  \
		::funlockfile(stderr);                     \
	} while (0)
#else /* !(defined(_a1_log_flag) && (_a1_log_flag)) */
#define a1_log(...) ((void)0)
#define a1_err_log(...) ((void)0)
#endif /* defined(_a1_log_flag) && (_a1_log_flag) */
