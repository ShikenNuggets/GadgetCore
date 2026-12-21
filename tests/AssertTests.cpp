#include <source_location>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Assert.hpp>
#include <GCore/Logger.hpp>

#include "TestUtils.hpp"

using namespace Gadget;

namespace
{
#ifdef GADGET_BUILD_NO_ASSERT
	void VerifyCapturedAssertLog(const std::vector<TestUtils::CapturedLog>& captured, [[maybe_unused]] std::string_view expectedSubstring)
	{
	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).message.contains(expectedSubstring));
	#else
		REQUIRE(captured.empty());
	#endif
	}
#endif

	consteval bool CheckConstexprPassAssert()
	{
		Assert(true, "constexpr assert");
		GADGET_ASSERT(true, "constexpr macro {}", 1);
		GADGET_BASIC_ASSERT(true);
		return true;
	}

	static_assert(CheckConstexprPassAssert());
}

TEST_CASE("Assert", "[assert]")
{
	SECTION("Passing condition succeeds at runtime and does not invoke logger")
	{
		const TestUtils::ScopedLoggerReset reset;
		bool logged = false;
		Logger::Init([&](Logger::Severity, const std::string&)
		{
			logged = true;
		});

		Assert(true, "should not fail");
		REQUIRE_FALSE(logged);
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Failing condition logs FatalError with message and source location and throws")
	{
		const TestUtils::ScopedLogCapture capture;

		const auto loc = std::source_location::current();
		REQUIRE_THROWS_MATCHES(
			Assert(false, "boom", loc),
			std::runtime_error,
			Catch::Matchers::MessageMatches(
				Catch::Matchers::ContainsSubstring("Assert Failed: boom")
				&& Catch::Matchers::ContainsSubstring("AssertTests.cpp")
			)
		);
	#ifndef GADGET_BUILD_NO_LOGGING
		VerifyCapturedAssertLog(capture.logs, "Assert Failed: boom");
		REQUIRE(capture.logs.at(0).severity == Logger::Severity::FatalError);
		REQUIRE(capture.logs.at(0).message.contains("AssertTests.cpp"));
	#else
		VerifyCapturedAssertLog(capture.logs, "Assert Failed: boom");
	#endif
	}
#endif
}

TEST_CASE("AssertFormatted", "[assert_formatted]")
{
#ifdef GADGET_BUILD_NO_ASSERT
	const TestUtils::ScopedLogCapture capture;

	SECTION("Handles zero-argument format strings")
	{
		REQUIRE_THROWS_MATCHES(
			AssertFormatted(std::source_location::current(), "plain assert"),
			std::runtime_error,
			Catch::Matchers::MessageMatches(Catch::Matchers::ContainsSubstring("plain assert"))
		);
		VerifyCapturedAssertLog(capture.logs, "plain assert");
	}

	SECTION("Formats variadic arguments cleanly")
	{
		REQUIRE_THROWS_MATCHES(
			AssertFormatted(std::source_location::current(), "bad value {} ({})", 42, "ctx"),
			std::runtime_error,
			Catch::Matchers::MessageMatches(Catch::Matchers::ContainsSubstring("bad value 42 (ctx)"))
		);
		VerifyCapturedAssertLog(capture.logs, "bad value 42 (ctx)");
	}
#else
	// AssertFormatted unconditionally triggers PopupErrorMessage (GUI dialog) when GADGET_BUILD_NO_ASSERT is off.
	SUCCEED();
#endif
}

TEST_CASE("GADGET_ASSERT", "[gadget_assert]")
{
	SECTION("Does not evaluate format arguments when condition passes")
	{
		bool evaluated = false;
		auto sideEffectArg = [&]() -> int
		{
			evaluated = true;
			return 123;
		};

		GADGET_ASSERT(true, "unused {}", sideEffectArg());
		REQUIRE_FALSE(evaluated);
	}

	SECTION("Expands cleanly inside unbraced if/else branches")
	{
		bool reachedElse = false;
		const bool branch = false;

		// NOLINTBEGIN(readability-braces-around-statements,google-readability-braces-around-statements)
		if (branch)
			GADGET_ASSERT(false, "unreachable branch");
		else
			reachedElse = true;
		// NOLINTEND(readability-braces-around-statements,google-readability-braces-around-statements)

		REQUIRE(reachedElse);
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Formats failure message and throws when condition fails")
	{
		const TestUtils::ScopedLogCapture capture;

		REQUIRE_THROWS_MATCHES(
			([&]() { GADGET_ASSERT(false, "macro failed: {}", 7); }()),
			std::runtime_error,
			Catch::Matchers::MessageMatches(Catch::Matchers::ContainsSubstring("macro failed: 7"))
		);
		VerifyCapturedAssertLog(capture.logs, "macro failed: 7");
	}
#endif
}

TEST_CASE("GADGET_BASIC_ASSERT", "[gadget_basic_assert]")
{
	struct BracedValue
	{
		int value{};
	};

	SECTION("Passing conditions with braces work cleanly")
	{
		GADGET_BASIC_ASSERT(BracedValue{ 1 }.value == 1);
		SUCCEED();
	}

	SECTION("Expands cleanly inside unbraced if/else branches")
	{
		bool reachedElse = false;
		const bool branch = false;

		// NOLINTBEGIN(readability-braces-around-statements,google-readability-braces-around-statements)
		if (branch)
			GADGET_BASIC_ASSERT(false);
		else
			reachedElse = true;
		// NOLINTEND(readability-braces-around-statements,google-readability-braces-around-statements)

		REQUIRE(reachedElse);
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Stringifies condition safely even when condition contains braces")
	{
		const TestUtils::ScopedLogCapture capture;

		REQUIRE_THROWS_MATCHES(
			([&]() { GADGET_BASIC_ASSERT(BracedValue{ 1 }.value == 99); }()),
			std::runtime_error,
			Catch::Matchers::MessageMatches(Catch::Matchers::ContainsSubstring("BracedValue{ 1 }.value == 99"))
		);
		VerifyCapturedAssertLog(capture.logs, "BracedValue{ 1 }.value == 99");
	}
#endif
}
