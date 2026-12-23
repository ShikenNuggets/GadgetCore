#pragma once

#include <filesystem>
#include <format>
#include <source_location>
#include <stdexcept>
#include <string>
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
				throw std::runtime_error(fmtLogMessage);
			#else
				PopupErrorMessage("Assertion Failed!", fmtMessage);
			#endif
		}
	}

	static_assert((Assert(true, "Should pass"), true));
	//static_assert((Assert(false, "Should fail"), true));

	template <typename... Args>
	inline constexpr void AssertFormatted(std::source_location sourceLocation, std::format_string<Args...> fmt, Args&&... args)
	{
		if constexpr (sizeof...(Args) == 0)
		{
			Assert(false, fmt.get(), sourceLocation);
		}
		else
		{
			Assert(false, std::format(fmt, std::forward<Args>(args)...), sourceLocation);
		}
	}

	namespace Internal
	{
		void PopupDebugErrorMessage(const std::string& title, const std::string& message);
		void PopupSimpleErrorMessage(const std::string& title, const std::string& message);
	}
}

#ifndef GADGET_ASSERT
	#define GADGET_ASSERT(cond, message, ...) \
		do \
		{ \
			if (!(cond)) [[unlikely]] \
			{ \
				Gadget::AssertFormatted(std::source_location::current(), message __VA_OPT__(,) __VA_ARGS__); \
			} \
		} while (false)
#endif // !GADGET_ASSERT

#ifndef GADGET_BASIC_ASSERT
	#define GADGET_BASIC_ASSERT(cond) GADGET_ASSERT((cond), "{}", #cond)
#endif // !GADGET_ASSERT_COND
