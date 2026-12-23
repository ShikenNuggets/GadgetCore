#include "Logger.hpp"

#include <cstdio>
#include <memory>
#include <mutex>

#include "FileSystem.hpp"

using namespace Gadget;

namespace
{
	struct LoggerState
	{
		std::mutex callbackMutex;
		std::mutex ioMutex;
		Logger::CallbackFunc func;
	};

	inline LoggerState& GetLoggerState() noexcept
	{
		static LoggerState state;
		return state;
	}
}

void Logger::Init([[maybe_unused]] CallbackFunc callback_) noexcept
{
#ifndef GADGET_BUILD_NO_LOGGING
	auto& state = GetLoggerState();
	auto lock = std::scoped_lock(state.callbackMutex);
	state.func = std::move(callback_);
#endif // !GADGET_BUILD_NO_LOGGING
}

void Logger::SimpleInit([[maybe_unused]] Mode mode_, [[maybe_unused]] Severity minSeverity_, [[maybe_unused]] const std::filesystem::path& path_)
{
#ifndef GADGET_BUILD_NO_LOGGING
	CallbackFunc newFunc{};

	switch (mode_)
	{
		case Mode::StdOut:
			newFunc = [minSeverity_](Severity severity_, std::string message_)
			{
				const std::string msg = std::move(message_); // Suppresses an otherwise useful warning
				if (severity_ <= minSeverity_)
				{
					auto lock = std::scoped_lock(GetLoggerState().ioMutex);
					std::puts(msg.c_str());
				}
			};

			break;
		case Mode::FileOut:
		{
			auto sharedPath = std::make_shared<const std::filesystem::path>(path_);
			newFunc = [sharedPath = std::move(sharedPath), minSeverity_](Severity severity_, std::string message_)
			{
				const std::string msg = std::move(message_); // Suppresses an otherwise useful warning
				if (severity_ <= minSeverity_)
				{
					auto lock = std::scoped_lock(GetLoggerState().ioMutex);
					auto _ = FileSystem::WriteToFile(*sharedPath, msg, FileSystem::WriteType::AppendNewLine);
				}
			};

			break;
		}
		case Mode::StdAndFile:
		{
			auto sharedPath = std::make_shared<const std::filesystem::path>(path_);
			newFunc = [sharedPath = std::move(sharedPath), minSeverity_](Severity severity_, std::string message_)
			{
				const std::string msg = std::move(message_); // Suppresses an otherwise useful warning
				if (severity_ <= minSeverity_)
				{
					auto lock = std::scoped_lock(GetLoggerState().ioMutex);
					auto _ = FileSystem::WriteToFile(*sharedPath, msg, FileSystem::WriteType::AppendNewLine);
					std::puts(msg.c_str());
				}
			};

			break;
		}
		case Mode::None: [[fallthrough]];
		default:
			break;
	}

	Init(std::move(newFunc));
#endif // !GADGET_BUILD_NO_LOGGING
}

void Logger::OnProcessLogMessage_Internal([[maybe_unused]] Severity severity_, [[maybe_unused]] const std::string& message_) noexcept
{
#ifndef GADGET_BUILD_NO_LOGGING
	try
	{
		CallbackFunc logFunc;
		{
			auto& state = GetLoggerState();
			auto lock = std::scoped_lock(state.callbackMutex);
			logFunc = state.func;
		}

		if (logFunc)
		{
			logFunc(severity_, message_);
		}
	}
	catch (...)
	{
		// Logging must remain noexcept; swallow callback or mutex exceptions
		return;
	}
#endif // !GADGET_BUILD_NO_LOGGING
}
