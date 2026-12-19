// version.hpp
#pragma once
#include <string>
#include <string_view>

namespace a1::_coreapi::version {
	inline constexpr std::string_view a1 = "2.0.0.341";
	inline constexpr std::string_view a1ctl = "2.0.0.259";
	inline constexpr std::string_view a1mod = "2.0.0.247";
	inline constexpr std::string_view a1pm = "2.0.0.235";
	inline constexpr std::string_view a1gui = "0.1.3.157";
	inline constexpr std::string_view gui = a1gui;
	inline constexpr std::string_view general = "2.1.1.7";
} // namespace a1::_coreapi::version

namespace a1::version {
	using _coreapi::version::a1;
	using _coreapi::version::a1ctl;
	using _coreapi::version::a1gui;
	using _coreapi::version::a1mod;
	using _coreapi::version::a1pm;
	using _coreapi::version::general;
	using _coreapi::version::gui;
} // namespace a1::version
