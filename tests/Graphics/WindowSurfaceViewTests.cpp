#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Graphics/WindowSurfaceView.hpp>
#include <GCore/Logger.hpp>

using namespace Gadget;

namespace
{
	struct ScopedSurface
	{
		SDL_Surface* surface = nullptr;

		ScopedSurface(int32_t width, int32_t height, SDL_PixelFormat format)
			: surface(SDL_CreateSurface(width, height, format))
		{
		}

		~ScopedSurface()
		{
			if (surface != nullptr)
			{
				SDL_DestroySurface(surface);
			}
		}

		ScopedSurface(const ScopedSurface&) = delete;
		ScopedSurface(ScopedSurface&&) = delete;
		ScopedSurface& operator=(const ScopedSurface&) = delete;
		ScopedSurface& operator=(ScopedSurface&&) = delete;
	};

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
}

TEST_CASE("WindowSurfaceView::Lock and Unlock", "[window_surface_view_lock]")
{
	const ScopedSurface surf(8, 8, SDL_PIXELFORMAT_RGBA8888);
	REQUIRE(surf.surface != nullptr);

	WindowSurfaceView view(surf.surface);
	view.Lock();
	view.Unlock();
	SUCCEED();
}

TEST_CASE("WindowSurfaceView::Width and Height", "[window_surface_view_dimensions]")
{
	const ScopedSurface surf(19, 11, SDL_PIXELFORMAT_RGBA8888);
	REQUIRE(surf.surface != nullptr);

	const WindowSurfaceView view(surf.surface);
	REQUIRE(view.Width() == 19);
	REQUIRE(view.Height() == 11);
}

TEST_CASE("WindowSurfaceView::Clear", "[window_surface_view_clear]")
{
	SECTION("Applies sRGB conversion and preserves alpha on 4bpp surfaces")
	{
		const ScopedSurface surf(4, 3, SDL_PIXELFORMAT_RGBA8888);
		REQUIRE(surf.surface != nullptr);

		WindowSurfaceView view(surf.surface);
		const Color linearGray(0.5f, 0.5f, 0.5f, 0.25f);
		view.Clear(linearGray);

		const Color expectedSrgb = linearGray.ToSRGB();
		const auto expectedPixel = SDL_MapSurfaceRGBA(
			surf.surface,
			static_cast<Uint8>(std::round(expectedSrgb.r * 255.0f)),
			static_cast<Uint8>(std::round(expectedSrgb.g * 255.0f)),
			static_cast<Uint8>(std::round(expectedSrgb.b * 255.0f)),
			static_cast<Uint8>(std::round(expectedSrgb.a * 255.0f))
		);

		const auto pixels = view.GetPixels();
		REQUIRE(pixels.size() >= static_cast<size_t>(surf.surface->w * surf.surface->h));
		for (int32_t y = 0; y < view.Height(); ++y)
		{
			for (int32_t x = 0; x < view.Width(); ++x)
			{
				const size_t idx = (static_cast<size_t>(y) * (static_cast<size_t>(surf.surface->pitch) / sizeof(uint32_t))) + static_cast<size_t>(x);
				REQUIRE(pixels[idx] == expectedPixel);
			}
		}
	}

	SECTION("Works cleanly on non-4bpp surfaces such as RGB24")
	{
		const ScopedSurface surf(4, 4, SDL_PIXELFORMAT_RGB24);
		REQUIRE(surf.surface != nullptr);

		WindowSurfaceView view(surf.surface);
		view.Clear(Color::Red());

		Uint8 r = 0;
		Uint8 g = 0;
		Uint8 b = 0;
		Uint8 a = 0;
		REQUIRE(SDL_ReadSurfacePixel(surf.surface, 2, 2, &r, &g, &b, &a));
		REQUIRE(r == 255);
		REQUIRE(g == 0);
		REQUIRE(b == 0);
		REQUIRE(a == 255);
	}
}

TEST_CASE("WindowSurfaceView::AssignPixel", "[window_surface_view_assign_pixel]")
{
	const ScopedSurface surf(6, 5, SDL_PIXELFORMAT_RGBA8888);
	REQUIRE(surf.surface != nullptr);

	WindowSurfaceView view(surf.surface);
	view.Clear(Color::Black());

	SECTION("Writes raw Uint32 pixel at target coordinate without altering neighbors")
	{
		const Uint32 green = SDL_MapSurfaceRGBA(surf.surface, 0, 255, 0, 255);
		view.AssignPixel(2, 3, green);

		Uint8 r = 0;
		Uint8 g = 0;
		Uint8 b = 0;
		Uint8 a = 0;
		REQUIRE(SDL_ReadSurfacePixel(surf.surface, 2, 3, &r, &g, &b, &a));
		REQUIRE(r == 0);
		REQUIRE(g == 255);
		REQUIRE(b == 0);
		REQUIRE(a == 255);

		REQUIRE(SDL_ReadSurfacePixel(surf.surface, 1, 3, &r, &g, &b, &a));
		REQUIRE(r == 0);
		REQUIRE(g == 0);
		REQUIRE(b == 0);
		REQUIRE(a == 255);
	}

	SECTION("Matches Clear bit-for-bit when converting linear Color to sRGB")
	{
		const ScopedSurface clearedSurf(6, 5, SDL_PIXELFORMAT_RGBA8888);
		REQUIRE(clearedSurf.surface != nullptr);

		WindowSurfaceView clearedView(clearedSurf.surface);
		const Color sample(0.2f, 0.5f, 0.75f, 0.6f);
		clearedView.Clear(sample);
		view.AssignPixel(1, 2, sample);

		const auto pitchElems = static_cast<size_t>(surf.surface->pitch) / sizeof(uint32_t);
		const size_t idx = (2ULL * pitchElems) + 1ULL;
		REQUIRE(view.GetPixels()[idx] == clearedView.GetPixels()[idx]);
	}

	SECTION("Skips writing when alpha is zero")
	{
		view.Clear(Color::Blue());
		view.AssignPixel(0, 0, Color(1.0f, 0.0f, 0.0f, 0.0f));

		Uint8 r = 0;
		Uint8 g = 0;
		Uint8 b = 0;
		Uint8 a = 0;
		REQUIRE(SDL_ReadSurfacePixel(surf.surface, 0, 0, &r, &g, &b, &a));
		REQUIRE(r == 0);
		REQUIRE(g == 0);
		REQUIRE(b == 255);
		REQUIRE(a == 255);
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Throws on out-of-bounds coordinates when assertions log/throw")
	{
		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		REQUIRE_THROWS_AS(view.AssignPixel(-1, 0, Color::White()), std::runtime_error);
		REQUIRE_THROWS_AS(view.AssignPixel(6, 0, Color::White()), std::runtime_error);
		REQUIRE_THROWS_AS(view.AssignPixel(0, 5, 0xFFFFFFFFU), std::runtime_error);
	}
#endif
}

TEST_CASE("WindowSurfaceView::GetPixels", "[window_surface_view_get_pixels]")
{
	SECTION("Returns full span for valid 4bpp surfaces")
	{
		const ScopedSurface surf(7, 5, SDL_PIXELFORMAT_RGBA8888);
		REQUIRE(surf.surface != nullptr);

		const WindowSurfaceView view(surf.surface);
		const auto pixels = view.GetPixels();
		const size_t expectedCount = (static_cast<size_t>(surf.surface->pitch) / sizeof(uint32_t)) * static_cast<size_t>(surf.surface->h);
		REQUIRE(pixels.size() == expectedCount);
	}

	SECTION("Returns empty span and logs error for non-4bpp surfaces")
	{
		const ScopedSurface rgb24(4, 4, SDL_PIXELFORMAT_RGB24);
		REQUIRE(rgb24.surface != nullptr);

		const ScopedLoggerReset loggerReset;
		std::vector<Logger::Severity> severities;
		Logger::Init([&](Logger::Severity severity, const std::string&)
		{
			severities.push_back(severity);
		});

		const WindowSurfaceView view(rgb24.surface);
		const auto pixels = view.GetPixels();
		REQUIRE(pixels.empty());

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(severities.size() == 1);
		REQUIRE(severities.at(0) == Logger::Severity::Error);
	#else
		REQUIRE(severities.empty());
	#endif
	}
}
