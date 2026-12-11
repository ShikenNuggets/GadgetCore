#include <source_location>
#include <stdexcept>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/FatalError.hpp>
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
}

TEST_CASE("FatalError::ThrowFatalError", "[fatal_error]")
{
	REQUIRE_THROWS_MATCHES(
		FatalError::ThrowFatalError("unrecoverable error"),
		std::runtime_error,
		Catch::Matchers::Message("unrecoverable error")
	);
}

TEST_CASE("GADGET_FATAL_ERROR", "[gadget_fatal_error]")
{
	const ScopedLoggerCleanup cleanup;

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

	SECTION("Logs FatalError and throws std::runtime_error for zero-argument messages")
	{
		REQUIRE_THROWS_MATCHES(
			([&]() { GADGET_FATAL_ERROR("fatal failure"); }()),
			std::runtime_error,
			Catch::Matchers::Message("fatal failure")
		);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).severity == Logger::Severity::FatalError);
		REQUIRE(captured.at(0).message.contains("[GCORE][FATAL] fatal failure [FatalErrorTests.cpp:"));
	#else
		REQUIRE(captured.empty());
	#endif
	}

	SECTION("Logs FatalError and throws std::runtime_error for formatted messages")
	{
		REQUIRE_THROWS_MATCHES(
			([&]() { GADGET_FATAL_ERROR("fatal code {} ({})", 42, "ctx"); }()),
			std::runtime_error,
			Catch::Matchers::Message("fatal code 42 (ctx)")
		);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).severity == Logger::Severity::FatalError);
		REQUIRE(captured.at(0).message.contains("[GCORE][FATAL] fatal code 42 (ctx) [FatalErrorTests.cpp:"));
	#else
		REQUIRE(captured.empty());
	#endif
	}

	SECTION("Expands cleanly inside unbraced if/else branches")
	{
		bool reachedElse = false;
		const bool branch = false;

		// NOLINTBEGIN(readability-braces-around-statements,google-readability-braces-around-statements)
		if (branch)
			GADGET_FATAL_ERROR("unreachable {}", 1);
		else
			reachedElse = true;
		// NOLINTEND(readability-braces-around-statements,google-readability-braces-around-statements)

		REQUIRE(reachedElse);
		REQUIRE(captured.empty());
	}
}
