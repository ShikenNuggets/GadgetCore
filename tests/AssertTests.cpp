#include <source_location>
#include <stdexcept>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Assert.hpp>
#include <GCore/Logger.hpp>

using namespace Gadget;

namespace
{
	struct ScopedLoggerReset
	{
		ScopedLoggerReset() = default;

		~ScopedLoggerReset()
		{
			Logger::Init({});
		}

		ScopedLoggerReset(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset(ScopedLoggerReset&&) = delete;
		ScopedLoggerReset& operator=(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset& operator=(ScopedLoggerReset&&) = delete;
	};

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
		const ScopedLoggerReset reset;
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
		const ScopedLoggerReset reset;
		std::vector<std::string> captured;
		Logger::Severity capturedSeverity = Logger::Severity::None;

		Logger::Init([&](Logger::Severity severity, const std::string& message)
		{
			capturedSeverity = severity;
			captured.push_back(message);
		});

		const auto loc = std::source_location::current();
		REQUIRE_THROWS_AS(Assert(false, "boom", loc), std::runtime_error);
		REQUIRE(capturedSeverity == Logger::Severity::FatalError);
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).contains("Assert Failed: boom"));
		REQUIRE(captured.at(0).contains("AssertTests.cpp"));
	}
#endif
}

TEST_CASE("AssertFormatted", "[assert_formatted]")
{
#ifdef GADGET_BUILD_NO_ASSERT
	const ScopedLoggerReset reset;
	std::vector<std::string> captured;
	Logger::Init([&](Logger::Severity, const std::string& message)
	{
		captured.push_back(message);
	});

	SECTION("Handles zero-argument format strings")
	{
		REQUIRE_THROWS_AS(AssertFormatted(std::source_location::current(), "plain assert"), std::runtime_error);
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).contains("plain assert"));
	}

	SECTION("Formats variadic arguments cleanly")
	{
		REQUIRE_THROWS_AS(AssertFormatted(std::source_location::current(), "bad value {} ({})", 42, "ctx"), std::runtime_error);
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).contains("bad value 42 (ctx)"));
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
		const ScopedLoggerReset reset;
		std::vector<std::string> captured;
		Logger::Init([&](Logger::Severity, const std::string& message)
		{
			captured.push_back(message);
		});

		REQUIRE_THROWS_AS(([&]() { GADGET_ASSERT(false, "macro failed: {}", 7); }()), std::runtime_error);
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).contains("macro failed: 7"));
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
		const ScopedLoggerReset reset;
		std::vector<std::string> captured;
		Logger::Init([&](Logger::Severity, const std::string& message)
		{
			captured.push_back(message);
		});

		REQUIRE_THROWS_AS(([&]() { GADGET_BASIC_ASSERT(BracedValue{ 1 }.value == 99); }()), std::runtime_error);
		REQUIRE(captured.size() == 1);
		REQUIRE(captured.at(0).contains("BracedValue{ 1 }.value == 99"));
	}
#endif
}
