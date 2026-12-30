#include <atomic>
#include <cstddef>
#include <string>

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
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

	struct ScopedSDLAllocTracker
	{
		struct State
		{
			SDL_malloc_func prevMalloc = nullptr;
			SDL_calloc_func prevCalloc = nullptr;
			SDL_realloc_func prevRealloc = nullptr;
			SDL_free_func prevFree = nullptr;
			std::atomic<size_t> allocCount = 0;
			std::atomic<size_t> freeCount = 0;
		};

		bool installed = false;

		static State& GetState() noexcept
		{
			static State state{};
			return state;
		}

		static void* SDLCALL TrackMalloc(size_t size)
		{
			auto& state = GetState();
			if (state.prevMalloc == nullptr)
			{
				return nullptr;
			}
			void* ptr = state.prevMalloc(size); // NOLINT(misc-const-correctness)
			if (ptr != nullptr)
			{
				state.allocCount.fetch_add(1, std::memory_order_relaxed);
			}
			return ptr;
		}

		static void* SDLCALL TrackCalloc(size_t nmemb, size_t size)
		{
			auto& state = GetState();
			if (state.prevCalloc == nullptr)
			{
				return nullptr;
			}
			void* ptr = state.prevCalloc(nmemb, size); // NOLINT(misc-const-correctness)
			if (ptr != nullptr)
			{
				state.allocCount.fetch_add(1, std::memory_order_relaxed);
			}
			return ptr;
		}

		static void* SDLCALL TrackRealloc(void* mem, size_t size)
		{
			auto& state = GetState();
			if (state.prevRealloc == nullptr)
			{
				return nullptr;
			}
			void* ptr = state.prevRealloc(mem, size); // NOLINT(misc-const-correctness)
			if (mem == nullptr && ptr != nullptr)
			{
				state.allocCount.fetch_add(1, std::memory_order_relaxed);
			}
			return ptr;
		}

		static void SDLCALL TrackFree(void* mem)
		{
			auto& state = GetState();
			if (mem != nullptr)
			{
				state.freeCount.fetch_add(1, std::memory_order_relaxed);
			}
			if (state.prevFree != nullptr)
			{
				state.prevFree(mem);
			}
		}

		ScopedSDLAllocTracker()
		{
			auto& state = GetState();
			state.allocCount.store(0, std::memory_order_relaxed);
			state.freeCount.store(0, std::memory_order_relaxed);
			SDL_GetMemoryFunctions(&state.prevMalloc, &state.prevCalloc, &state.prevRealloc, &state.prevFree);
			if (SDL_SetMemoryFunctions(TrackMalloc, TrackCalloc, TrackRealloc, TrackFree))
			{
				installed = true;
			}
		}

		~ScopedSDLAllocTracker()
		{
			if (installed)
			{
				auto& state = GetState();
				SDL_SetMemoryFunctions(state.prevMalloc, state.prevCalloc, state.prevRealloc, state.prevFree);
			}
		}

		ScopedSDLAllocTracker(const ScopedSDLAllocTracker&) = delete;
		ScopedSDLAllocTracker(ScopedSDLAllocTracker&&) = delete;
		ScopedSDLAllocTracker& operator=(const ScopedSDLAllocTracker&) = delete;
		ScopedSDLAllocTracker& operator=(ScopedSDLAllocTracker&&) = delete;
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

	SECTION("GetText frees SDL-allocated buffer")
	{
		REQUIRE(Clipboard::SetText("Hello, GadgetCore!") == ErrorCode::OK);

		const ScopedSDLAllocTracker allocTracker;
		REQUIRE(allocTracker.installed);

		const auto text = Clipboard::GetText();
		const size_t allocs = ScopedSDLAllocTracker::GetState().allocCount.load(std::memory_order_relaxed);
		const size_t frees = ScopedSDLAllocTracker::GetState().freeCount.load(std::memory_order_relaxed);

		REQUIRE(text.has_value());
		if (text.has_value())
		{
			REQUIRE(*text == "Hello, GadgetCore!");
		}
		REQUIRE(allocs > 0);
		REQUIRE(frees == allocs);
		REQUIRE(capture.logs.empty());
	}

	// Clean up clipboard state after the test.
	REQUIRE(Clipboard::SetText("") == ErrorCode::OK);
}

TEST_CASE("Clipboard::SetText returns SDL_Error when video is not initialized", "[clipboard]")
{
	const TestUtils::ScopedLoggerReset loggerReset;
	const TestUtils::ScopedLogCapture capture;

	REQUIRE(SDL_WasInit(SDL_INIT_VIDEO) == 0);
	REQUIRE(Clipboard::SetText("Hello, GadgetCore!") == ErrorCode::SDL_Error);

#ifndef GADGET_BUILD_NO_LOGGING
	REQUIRE(capture.logs.size() == 1);
	REQUIRE(capture.logs.at(0).severity == Logger::Severity::Error);
#else
	REQUIRE(capture.logs.empty());
#endif
}
