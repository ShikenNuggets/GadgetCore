#include <stdexcept>

#include <catch2/catch_all.hpp>

#include <GCore/FatalError.hpp>
#include <GCore/Logger.hpp>

#include "TestUtils.hpp"

using namespace Gadget;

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
	const TestUtils::ScopedLogCapture capture;

	SECTION("Logs FatalError and throws std::runtime_error for zero-argument messages")
	{
		REQUIRE_THROWS_MATCHES(
			([&]() { GADGET_FATAL_ERROR("fatal failure"); }()),
			std::runtime_error,
			Catch::Matchers::Message("fatal failure")
		);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(capture.logs.size() == 1);
		REQUIRE(capture.logs.at(0).severity == Logger::Severity::FatalError);
		REQUIRE(capture.logs.at(0).message.contains("[GCORE][FATAL] fatal failure [FatalErrorTests.cpp:"));
	#else
		REQUIRE(capture.logs.empty());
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
		REQUIRE(capture.logs.size() == 1);
		REQUIRE(capture.logs.at(0).severity == Logger::Severity::FatalError);
		REQUIRE(capture.logs.at(0).message.contains("[GCORE][FATAL] fatal code 42 (ctx) [FatalErrorTests.cpp:"));
	#else
		REQUIRE(capture.logs.empty());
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
		REQUIRE(capture.logs.empty());
	}
}
