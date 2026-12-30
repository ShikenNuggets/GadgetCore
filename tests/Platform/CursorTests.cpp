#include <stdexcept>

#include <catch2/catch_all.hpp>

#include <GCore/Logger.hpp>
#include <GCore/Platform/Cursor.hpp>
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

TEST_CASE("Cursor", "[cursor]")
{
	const ScopedDummyVideoDriver dummyVideo;
	const TestUtils::ScopedLoggerReset loggerReset;
	const Window window(320, 240, RenderAPI::None);
	const TestUtils::ScopedLogCapture capture;

	// Ensure tests start and end with default cursor state.
	REQUIRE(Cursor::SetVisible(true) == ErrorCode::OK);
	REQUIRE(Cursor::Reset() == ErrorCode::OK);

	SECTION("Toggles cursor visibility idempotently")
	{
		REQUIRE(Cursor::IsVisible());

		REQUIRE(Cursor::SetVisible(false) == ErrorCode::OK);
		REQUIRE_FALSE(Cursor::IsVisible());

		REQUIRE(Cursor::SetVisible(false) == ErrorCode::OK);
		REQUIRE_FALSE(Cursor::IsVisible());

		REQUIRE(Cursor::SetVisible(true) == ErrorCode::OK);
		REQUIRE(Cursor::IsVisible());

		REQUIRE(Cursor::SetVisible(true) == ErrorCode::OK);
		REQUIRE(Cursor::IsVisible());

		REQUIRE(capture.logs.empty());
	}

	SECTION("Reset restores default cursor without error")
	{
		REQUIRE(Cursor::Reset() == ErrorCode::OK);
		REQUIRE(SDL_GetCursor() == SDL_GetDefaultCursor());
		REQUIRE(capture.logs.empty());
	}

	SECTION("SetSystemCursor returns SDL_Error on dummy video driver")
	{
		REQUIRE(Cursor::SetSystemCursor(Cursor::SystemCursor::Text) == ErrorCode::SDL_Error);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(capture.logs.size() == 1);
		REQUIRE(capture.logs.at(0).severity == Logger::Severity::Error);
	#else
		REQUIRE(capture.logs.empty());
	#endif
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("SetSystemCursor asserts and throws for out-of-range cursor values")
	{
		REQUIRE_THROWS_AS(Cursor::SetSystemCursor(Cursor::SystemCursor::SystemCursor_MAX), std::runtime_error);
		REQUIRE_THROWS_AS(Cursor::SetSystemCursor(static_cast<Cursor::SystemCursor>(255)), std::runtime_error);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(capture.logs.size() == 2);
		REQUIRE(capture.logs.at(0).severity == Logger::Severity::FatalError);
		REQUIRE(capture.logs.at(1).severity == Logger::Severity::FatalError);
	#else
		REQUIRE(capture.logs.empty());
	#endif
	}
#endif

	SECTION("ClearCache is safe to call repeatedly")
	{
		Cursor::ClearCache();
		Cursor::ClearCache();
		REQUIRE(capture.logs.empty());
	}

	SECTION("Closing a second window preserves the active cursor")
	{
		const Uint8 data = 0;
		const Uint8 mask = 0;
		SDL_Cursor* customCursor = SDL_CreateCursor(&data, &mask, 8, 1, 0, 0);
		REQUIRE(customCursor != nullptr);
		REQUIRE(SDL_SetCursor(customCursor));
		REQUIRE(SDL_GetCursor() == customCursor);

		{
			const Window secondWindow(320, 240, RenderAPI::None);
		}

		CHECK(SDL_GetCursor() == customCursor);
		SDL_SetCursor(SDL_GetDefaultCursor());
		SDL_DestroyCursor(customCursor);
		REQUIRE(capture.logs.empty());
	}

	REQUIRE(Cursor::SetVisible(true) == ErrorCode::OK);
	Cursor::ClearCache();
}

TEST_CASE("Cursor::Reset returns InvalidState when video is not initialized", "[cursor]")
{
	const TestUtils::ScopedLoggerReset loggerReset;
	const TestUtils::ScopedLogCapture capture;

	REQUIRE(SDL_WasInit(SDL_INIT_VIDEO) == 0);
	REQUIRE(SDL_GetDefaultCursor() == nullptr);
	REQUIRE(Cursor::Reset() == ErrorCode::InvalidState);

#ifndef GADGET_BUILD_NO_LOGGING
	REQUIRE(capture.logs.size() == 1);
	REQUIRE(capture.logs.at(0).severity == Logger::Severity::Error);
#else
	REQUIRE(capture.logs.empty());
#endif
}
