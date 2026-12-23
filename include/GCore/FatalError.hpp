#pragma once

#include <format>
#include <source_location>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

#include "Logger.hpp"

namespace Gadget::FatalError
{
	[[noreturn]]
	inline void ThrowFatalError(std::string_view message) noexcept(false)
	{
		throw std::runtime_error(std::string(message));
	}

	template <typename... Args>
	[[noreturn]]
	inline void ThrowFatalErrorFormatted(std::source_location sourceLocation, std::format_string<Args...> fmt, Args&&... args) noexcept(false)
	{
		if constexpr (sizeof...(Args) == 0)
		{
			Logger::Log(Logger::Severity::FatalError, fmt.get(), sourceLocation);
			ThrowFatalError(fmt.get());
		}
		else
		{
			const auto formattedMessage = std::format(fmt, std::forward<Args>(args)...);
			Logger::Log(Logger::Severity::FatalError, formattedMessage, sourceLocation);
			ThrowFatalError(formattedMessage);
		}
	}
}

#ifndef GADGET_FATAL_ERROR
	#define GADGET_FATAL_ERROR(message, ...) do { Gadget::FatalError::ThrowFatalErrorFormatted(std::source_location::current(), message __VA_OPT__(,) __VA_ARGS__); } while (false)
#endif // !GADGET_FATAL_ERROR
