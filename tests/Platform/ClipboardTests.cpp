#include <string>

#include <catch2/catch_all.hpp>

#include <GCore/Platform/Clipboard.hpp>
#include <GCore/Window.hpp>

#include "TestUtils.hpp"

using namespace Gadget;

namespace
{
	struct ScopedDummyVideoDriver
	{
		ScopedDummyVideoDriver()
		{
			SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
		}

		~ScopedDummyVideoDriver()
		{
			SDL_ResetHint(SDL_HINT_VIDEO_DRIVER);
		}

		ScopedDummyVideoDriver(const ScopedDummyVideoDriver&) = delete;
		ScopedDummyVideoDriver(ScopedDummyVideoDriver&&) = delete;
		ScopedDummyVideoDriver& operator=(const ScopedDummyVideoDriver&) = delete;
		ScopedDummyVideoDriver& operator=(ScopedDummyVideoDriver&&) = delete;
	};
}

TEST_CASE("Clipboard", "[clipboard]")
{
	const ScopedDummyVideoDriver dummyVideo;
	const TestUtils::ScopedLoggerReset loggerReset;
	const Window window(320, 240, RenderAPI::None);
	const TestUtils::ScopedLogCapture capture;

	// Start from a clean clipboard state.
	REQUIRE(Clipboard::SetText("") == ErrorCode::OK);
	REQUIRE_FALSE(Clipboard::HasText());
	REQUIRE_FALSE(Clipboard::GetText().has_value());

	SECTION("Round-trips ASCII text")
	{
		REQUIRE(Clipboard::SetText("Hello, GadgetCore!") == ErrorCode::OK);
		REQUIRE(Clipboard::HasText());

		const auto text = Clipboard::GetText();
		REQUIRE(text.has_value());
		REQUIRE(*text == "Hello, GadgetCore!");
		REQUIRE(capture.logs.empty());
	}

	SECTION("Round-trips multi-byte UTF-8 and multiline text")
	{
		const std::string utf8 = "caf\xC3\xA9\n\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E";
		REQUIRE(Clipboard::SetText(utf8) == ErrorCode::OK);
		REQUIRE(Clipboard::HasText());

		const auto text = Clipboard::GetText();
		REQUIRE(text.has_value());
		REQUIRE(*text == utf8);
		REQUIRE(capture.logs.empty());
	}

	SECTION("Overwriting replaces previous text and empty string clears clipboard")
	{
		REQUIRE(Clipboard::SetText("first") == ErrorCode::OK);
		REQUIRE(Clipboard::SetText("second") == ErrorCode::OK);

		const auto overwritten = Clipboard::GetText();
		REQUIRE(overwritten.has_value());
		REQUIRE(*overwritten == "second");

		REQUIRE(Clipboard::SetText("") == ErrorCode::OK);
		REQUIRE_FALSE(Clipboard::HasText());
		REQUIRE_FALSE(Clipboard::GetText().has_value());
		REQUIRE(capture.logs.empty());
	}

	// Clean up clipboard state after the test.
	REQUIRE(Clipboard::SetText("") == ErrorCode::OK);
}
