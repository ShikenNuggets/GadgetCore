#pragma once

#include <cstdint>
#include <filesystem>
#include <format>
#include <functional>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>

namespace Gadget::Logger
{
	enum class Severity : uint8_t
	{
		None,
		FatalError,
		Error,
		Warning,
		Info,
		Verbose
	};

	enum class Mode : uint8_t
	{
		None,
		StdOut,
		FileOut,
		StdAndFile
	};

	using CallbackFunc = std::function<void(Severity, const std::string&)>;

	void Init(CallbackFunc callback_) noexcept;
	void SimpleInit(Mode mode_, Severity minSeverity_, const std::filesystem::path& path_);

	// Do not call this directly
	void OnProcessLogMessage_Internal(Severity severity_, const std::string& message_) noexcept;

	// TODO - Replace this with enum to string reflection in C++26
	inline constexpr const char* SeverityToString(Severity severity_) noexcept
	{
		switch (severity_)
		{
			case Severity::FatalError:
				return "FATAL";
			case Severity::Error:
				return "ERROR";
			case Severity::Warning:
				return "WARNING";
			case Severity::Info:
				return "INFO";
			case Severity::Verbose:
				return "VERBOSE";
			default:
				break;
		}

		return "";
	}

	inline void Log([[maybe_unused]] Severity severity, [[maybe_unused]] std::string_view message, [[maybe_unused]] std::source_location sourceLocation = std::source_location::current()) noexcept
	{
	#ifndef GADGET_BUILD_NO_LOGGING
		try
		{
			auto fmtMessage = std::format("[GCORE][{}] {} [{}:{}]",
				SeverityToString(severity),
				message,
				std::filesystem::path(sourceLocation.file_name()).filename().string(),
				sourceLocation.line()
			);

			OnProcessLogMessage_Internal(severity, fmtMessage);
		}
		catch (...)
		{
			// Logging must remain noexcept; swallow formatting or callback exceptions
			return;
		}
	#endif // !GADGET_BUILD_NO_LOGGING
	}

	template <Severity S, typename... Args>
	inline void LogFormatted([[maybe_unused]] std::source_location sourceLocation, [[maybe_unused]] std::format_string<Args...> fmt, [[maybe_unused]] Args&&... args) noexcept
	{
	#ifndef GADGET_BUILD_NO_LOGGING
		if constexpr (sizeof...(Args) == 0)
		{
			Log(S, fmt.get(), sourceLocation);
		}
		else
		{
			try
			{
				Log(S, std::format(fmt, std::forward<Args>(args)...), sourceLocation);
			}
			catch (...)
			{
				// Logging must remain noexcept; swallow formatting exceptions
				return;
			}
		}
	#endif // !GADGET_BUILD_NO_LOGGING
	}
}

#ifndef GADGET_LOG
	#define GADGET_LOG(severity, message, ...) do { Gadget::Logger::LogFormatted<Gadget::Logger::Severity::severity>(std::source_location::current(), message __VA_OPT__(,) __VA_ARGS__); } while (false)
#endif // !GADGET_LOG

#ifndef GADGET_LOG_INFO
	#define GADGET_LOG_INFO(message, ...) GADGET_LOG(Info, message __VA_OPT__(,) __VA_ARGS__)
#endif // !GADGET_LOG_INFO

#ifndef GADGET_LOG_WARNING
	#define GADGET_LOG_WARNING(message, ...) GADGET_LOG(Warning, message __VA_OPT__(,) __VA_ARGS__)
#endif // !GADGET_LOG_WARNING

#ifndef GADGET_LOG_ERROR
	#define GADGET_LOG_ERROR(message, ...) GADGET_LOG(Error, message __VA_OPT__(,) __VA_ARGS__)
#endif // !GADGET_LOG_ERROR

#ifndef GADGET_LOG_FATAL_ERROR
	#define GADGET_LOG_FATAL_ERROR(message, ...) GADGET_LOG(FatalError, message __VA_OPT__(,) __VA_ARGS__)
#endif // !GADGET_LOG_FATAL_ERROR
