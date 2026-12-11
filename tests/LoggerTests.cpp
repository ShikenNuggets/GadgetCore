#include <atomic>
#include <latch>
#include <source_location>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Logger.hpp>

using namespace Gadget;

namespace
{
	struct ScopedLoggerCleanup
	{
		ScopedLoggerCleanup() = default;

		~ScopedLoggerCleanup()
		{
			Logger::Init({});
		}

		ScopedLoggerCleanup(const ScopedLoggerCleanup&) = delete;
		ScopedLoggerCleanup(ScopedLoggerCleanup&&) = delete;
		ScopedLoggerCleanup& operator=(const ScopedLoggerCleanup&) = delete;
		ScopedLoggerCleanup& operator=(ScopedLoggerCleanup&&) = delete;
	};

	void JoinThreads(std::vector<std::thread>& threads)
	{
		for (auto& thread : threads)
		{
			if (thread.joinable())
			{
				thread.join();
			}
		}
	}
}

TEST_CASE("Logger::SeverityToString", "[logger_severity_to_string]")
{
	REQUIRE(std::string(Logger::SeverityToString(Logger::Severity::FatalError)) == "FATAL");
	REQUIRE(std::string(Logger::SeverityToString(Logger::Severity::Error)) == "ERROR");
	REQUIRE(std::string(Logger::SeverityToString(Logger::Severity::Warning)) == "WARNING");
	REQUIRE(std::string(Logger::SeverityToString(Logger::Severity::Info)) == "INFO");
	REQUIRE(std::string(Logger::SeverityToString(Logger::Severity::Verbose)) == "VERBOSE");
	REQUIRE(std::string(Logger::SeverityToString(Logger::Severity::None)).empty());
	REQUIRE(std::string(Logger::SeverityToString(static_cast<Logger::Severity>(255))) == Logger::SeverityToString(Logger::Severity::None));
}

TEST_CASE("Logger::Init", "[logger_init]")
{
	const ScopedLoggerCleanup cleanup;

	SECTION("Registers, replaces, and clears callback")
	{
		size_t firstCalls = 0;
		size_t secondCalls = 0;

		Logger::Init([&](Logger::Severity, const std::string&)
		{
			++firstCalls;
		});
		GADGET_LOG_INFO("first");
	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(firstCalls == 1);
	#else
		REQUIRE(firstCalls == 0);
	#endif

		Logger::Init([&](Logger::Severity, const std::string&)
		{
			++secondCalls;
		});
		GADGET_LOG_INFO("second");
	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(firstCalls == 1);
		REQUIRE(secondCalls == 1);
	#else
		REQUIRE(firstCalls == 0);
		REQUIRE(secondCalls == 0);
	#endif

		Logger::Init({});
		GADGET_LOG_INFO("ignored when unset");
	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(firstCalls == 1);
		REQUIRE(secondCalls == 1);
	#else
		REQUIRE(firstCalls == 0);
		REQUIRE(secondCalls == 0);
	#endif
	}

	SECTION("Allows re-entrant Init inside callback without deadlocking")
	{
		size_t callCount = 0;
		Logger::Init([&](Logger::Severity, const std::string&)
		{
			++callCount;
			Logger::Init({});
		});

		GADGET_LOG_INFO("triggers re-entrant reset");
		GADGET_LOG_INFO("should not reach cleared callback");
	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(callCount == 1);
	#else
		REQUIRE(callCount == 0);
	#endif
	}

	SECTION("Synchronizes concurrent Init and logging calls")
	{
		constexpr size_t numLogThreads = 4;
		constexpr size_t logsPerThread = 64;

		std::atomic<size_t> totalReceived = 0;
		auto makeCallback = [&]() -> Logger::CallbackFunc
		{
			return [&](Logger::Severity, const std::string&)
			{
				totalReceived.fetch_add(1, std::memory_order_relaxed);
			};
		};

		Logger::Init(makeCallback());

		std::latch startGate(1);
		std::vector<std::thread> workers;
		workers.reserve(numLogThreads + 1);

		for (size_t t = 0; t < numLogThreads; ++t)
		{
			workers.emplace_back([&]()
			{
				startGate.wait();
				for (size_t i = 0; i < logsPerThread; ++i)
				{
					GADGET_LOG_INFO("concurrent message {}", i);
				}
			});
		}

		workers.emplace_back([&]()
		{
			startGate.wait();
			for (size_t i = 0; i < logsPerThread; ++i)
			{
				Logger::Init(makeCallback());
			}
		});

		startGate.count_down();
		JoinThreads(workers);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(totalReceived.load() == numLogThreads * logsPerThread);
	#else
		REQUIRE(totalReceived.load() == 0);
	#endif
	}
}

TEST_CASE("Logger::Log", "[logger_log]")
{
	const ScopedLoggerCleanup cleanup;

	SECTION("Formats severity, message, filename, and line")
	{
		struct CapturedLog
		{
			Logger::Severity severity;
			std::string message;
		};
		std::vector<CapturedLog> captured;

		Logger::Init([&](Logger::Severity severity, std::string message)
		{
			captured.push_back({ .severity = severity, .message = std::move(message) });
		});

		Logger::Log(Logger::Severity::Info, "plain message");
		Logger::Log(Logger::Severity::Warning, "warning message");
		Logger::Log(Logger::Severity::Error, "error message");

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(captured.size() == 3);
		if (captured.size() < 3)
		{
			return;
		}

		REQUIRE(captured.at(0).severity == Logger::Severity::Info);
		REQUIRE(captured.at(0).message.find("[GCORE][INFO] plain message [LoggerTests.cpp:") == 0);

		REQUIRE(captured.at(1).severity == Logger::Severity::Warning);
		REQUIRE(captured.at(1).message.find("[GCORE][WARNING] warning message [LoggerTests.cpp:") == 0);

		REQUIRE(captured.at(2).severity == Logger::Severity::Error);
		REQUIRE(captured.at(2).message.find("[GCORE][ERROR] error message [LoggerTests.cpp:") == 0);
	#else
		REQUIRE(captured.empty());
	#endif
	}

	SECTION("FatalError logs without throwing")
	{
		bool callbackInvoked = false;
		Logger::Severity callbackSeverity = Logger::Severity::None;
		std::string callbackMessage;

		Logger::Init([&](Logger::Severity severity, std::string message)
		{
			callbackInvoked = true;
			callbackSeverity = severity;
			callbackMessage = std::move(message);
		});

		static_assert(noexcept(Logger::Log(Logger::Severity::FatalError, std::declval<std::string_view>(), std::declval<std::source_location>())));
		REQUIRE_NOTHROW(Logger::Log(Logger::Severity::FatalError, "fatal failure"));

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(callbackInvoked);
		REQUIRE(callbackSeverity == Logger::Severity::FatalError);
		REQUIRE(callbackMessage.contains("fatal failure"));
	#else
		REQUIRE_FALSE(callbackInvoked);
		REQUIRE(callbackSeverity == Logger::Severity::None);
		REQUIRE(callbackMessage.empty());
	#endif
	}

	SECTION("Swallows exceptions thrown by callback")
	{
		Logger::Init([](Logger::Severity, const std::string&)
		{
			throw std::runtime_error("callback failure");
		});

		REQUIRE_NOTHROW(Logger::Log(Logger::Severity::Error, "error message"));
		REQUIRE_NOTHROW(([&]() { GADGET_LOG_ERROR("formatted error {}", 42); }()));
	}
}

TEST_CASE("GADGET_LOG", "[gadget_log]")
{
	const ScopedLoggerCleanup cleanup;

	SECTION("Formats variadic and non-variadic macro messages")
	{
		struct CapturedLog
		{
			Logger::Severity severity;
			std::string message;
		};
		std::vector<CapturedLog> captured;

		Logger::Init([&](Logger::Severity severity, std::string message)
		{
			captured.push_back({ .severity = severity, .message = std::move(message) });
		});

		GADGET_LOG_INFO("plain message");
		GADGET_LOG_WARNING("value {} and {}", 42, "text");
		GADGET_LOG_ERROR("error detail: {}", 7);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(captured.size() == 3);
		if (captured.size() < 3)
		{
			return;
		}

		REQUIRE(captured.at(0).severity == Logger::Severity::Info);
		REQUIRE(captured.at(0).message.contains("[GCORE][INFO] plain message [LoggerTests.cpp:"));

		REQUIRE(captured.at(1).severity == Logger::Severity::Warning);
		REQUIRE(captured.at(1).message.contains("[GCORE][WARNING] value 42 and text [LoggerTests.cpp:"));

		REQUIRE(captured.at(2).severity == Logger::Severity::Error);
		REQUIRE(captured.at(2).message.contains("[GCORE][ERROR] error detail: 7 [LoggerTests.cpp:"));

		static_assert(noexcept(Logger::LogFormatted<Logger::Severity::Error>(std::declval<std::source_location>(), std::declval<std::format_string<int>>(), 7)));
		REQUIRE_NOTHROW(([&]() { GADGET_LOG_FATAL_ERROR("fatal failure {}", 99); }()));
		REQUIRE(captured.size() == 4);
		REQUIRE(captured.at(3).severity == Logger::Severity::FatalError);
		REQUIRE(captured.at(3).message.contains("fatal failure 99"));
	#else
		REQUIRE(captured.empty());

		REQUIRE_NOTHROW(([&]() { GADGET_LOG_FATAL_ERROR("fatal failure {}", 99); }()));
		REQUIRE(captured.empty());
	#endif
	}

	SECTION("Macros expand cleanly inside unbraced if/else branches")
	{
		std::vector<std::string> captured;
		Logger::Init([&](Logger::Severity, std::string message)
		{
			captured.push_back(std::move(message));
		});

		const bool branch = false;
		// NOLINTBEGIN(readability-braces-around-statements,google-readability-braces-around-statements)
		// Lack of braces is intentional here. This is what we're testing!
		if (branch)
			GADGET_LOG_INFO("taken");
		else
			GADGET_LOG_WARNING("fallback {}", 1);
		// NOLINTEND(readability-braces-around-statements,google-readability-braces-around-statements)

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).contains("fallback 1"));
	#else
		REQUIRE(captured.empty());

		const auto runUnbracedFatalElse = [&]()
		{
			// NOLINTBEGIN(readability-braces-around-statements,google-readability-braces-around-statements)
			if (branch)
				GADGET_LOG_INFO("taken");
			else
				GADGET_LOG_FATAL_ERROR("fallback {}", 1);
			// NOLINTEND(readability-braces-around-statements,google-readability-braces-around-statements)
		};
		REQUIRE_NOTHROW(runUnbracedFatalElse());
		REQUIRE(captured.empty());
	#endif
	}
}

TEST_CASE("Logger::SimpleInit", "[logger_simple_init]")
{
	const ScopedLoggerCleanup cleanup;

	SECTION("Mode::None clears any previous logger callback")
	{
		size_t callCount = 0;
		Logger::Init([&](Logger::Severity, const std::string&)
		{
			++callCount;
		});

		Logger::SimpleInit(Logger::Mode::None, Logger::Severity::Verbose, {});
		GADGET_LOG_INFO("should be ignored");
		REQUIRE(callCount == 0);
	}

	SECTION("Mode::StdOut replaces custom callback and does not throw on FatalError")
	{
		size_t customCalls = 0;
		Logger::Init([&](Logger::Severity, const std::string&)
		{
			++customCalls;
		});

		// Severity::None filters out non-fatal logs before stdout without touching disk.
		Logger::SimpleInit(Logger::Mode::StdOut, Logger::Severity::None, {});
		GADGET_LOG_INFO("filtered out");
		REQUIRE(customCalls == 0);

		REQUIRE_NOTHROW(([&]() { GADGET_LOG_FATAL_ERROR("fatal stdout"); }()));
	}

	SECTION("Mode::StdOut handles concurrent logging safely")
	{
		constexpr size_t numThreads = 4;
		constexpr size_t logsPerThread = 16;

		Logger::SimpleInit(Logger::Mode::StdOut, Logger::Severity::None, {});

		std::latch startGate(1);
		std::vector<std::thread> workers;
		workers.reserve(numThreads);

		for (size_t t = 0; t < numThreads; ++t)
		{
			workers.emplace_back([&, t]()
			{
				startGate.wait();
				for (size_t i = 0; i < logsPerThread; ++i)
				{
					GADGET_LOG_INFO("thread {} msg {}", t, i);
				}
			});
		}

		startGate.count_down();
		JoinThreads(workers);
		REQUIRE(true);
	}
}
