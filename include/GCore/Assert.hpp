#pragma once

#include <filesystem>
#include <format>
#include <source_location>
#include <string_view>

#include "Logger.hpp"

namespace Gadget
{
	void PopupErrorMessage(const std::string& title, const std::string& message);

	inline constexpr void Assert(bool condition, std::string_view message, std::source_location sourceLocation = std::source_location::current())
	{
		if (!condition) [[unlikely]]
		{
			const auto fmtMessage = std::format("{}\n\n{}:{}", message, std::filesystem::path(sourceLocation.file_name()).filename().string(), sourceLocation.line());
			#ifdef GADGET_BUILD_NO_ASSERT
				const auto fmtLogMessage = std::format("Assert Failed: {}", fmtMessage);
				Logger::Log(Logger::Severity::FatalError, fmtLogMessage, sourceLocation);
			#else
				PopupErrorMessage("Assertion Failed!", fmtMessage);
			#endif
		}
	}

	static_assert((Assert(true, "Should pass"), true));
	//static_assert((Assert(false, "Should fail"), true));

	namespace Internal
	{
		void PopupDebugErrorMessage(const std::string& title, const std::string& message);
		void PopupSimpleErrorMessage(const std::string& title, const std::string& message);
	}
}

#ifndef GADGET_ASSERT
	#define GADGET_ASSERT(cond, message, ...) { Gadget::Assert((cond), std::format(message, ##__VA_ARGS__), std::source_location::current()); }
#endif // !GADGET_ASSERT

#ifndef GADGET_BASIC_ASSERT
	#define GADGET_BASIC_ASSERT(cond) { Gadget::Assert((cond), #cond); }
#endif // !GADGET_ASSERT_COND
