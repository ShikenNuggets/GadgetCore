#include "Graphics/WindowSurfaceView.hpp"

#include <format>
#include <span>

#include "Assert.hpp"
#include "Logger.hpp"

using namespace Gadget;

WindowSurfaceView::WindowSurfaceView(SDL_Surface* surface_) : surface(surface_)
{
	GADGET_BASIC_ASSERT(surface_ != nullptr);
}

void WindowSurfaceView::Lock()
{
	GADGET_BASIC_ASSERT(surface != nullptr);
	if (surface == nullptr)
	{
		return;
	}

	const bool success = SDL_LockSurface(surface);
	GADGET_ASSERT(success, "Failed to lock SDL Surface. SDL Error: {}", SDL_GetError());
}

void WindowSurfaceView::Unlock()
{
	GADGET_BASIC_ASSERT(surface != nullptr);
	if (surface == nullptr)
	{
		return;
	}

	SDL_UnlockSurface(surface);
}

void WindowSurfaceView::Clear(const Gadget::Color& color)
{
	GADGET_BASIC_ASSERT(surface != nullptr);
	if (surface == nullptr)
	{
		return;
	}

	const Color sRGB = color.ToSRGB();
	const bool success = SDL_ClearSurface(surface, sRGB.r, sRGB.g, sRGB.b, sRGB.a);
	if (!success)
	{
		GADGET_LOG_ERROR("SDL_ClearSurface failed! SDL Error: {}", SDL_GetError());
	}
}

void WindowSurfaceView::AssignPixel(int32_t x, int32_t y, Uint32 color)
{
	GADGET_BASIC_ASSERT(surface != nullptr);
	if (surface == nullptr)
	{
		return;
	}

	if (surface->pixels == nullptr)
	{
		Logger::Log(Logger::Severity::Warning, "SDL_Surface->pixels was null, cannot assign pixel");
		return;
	}

	if (!IsValid4BppSurface())
	{
		GADGET_LOG_ERROR("Tried to assign a pixel for an invalid surface, or a surface with an invalid pixel format");
		return;
	}

	GADGET_BASIC_ASSERT(x >= 0 && x < surface->w);
	GADGET_BASIC_ASSERT(y >= 0 && y < surface->h);
	if (x < 0 || x >= surface->w || y < 0 || y >= surface->h)
	{
		GADGET_LOG_WARNING("Tried to assign pixel at ({},{}), max width/height is ({},{})", x, y, surface->w, surface->h);
		return;
	}

	GetPixel(x, y) = color;
}

void WindowSurfaceView::AssignPixel(int32_t x, int32_t y, const Color& color)
{
	GADGET_BASIC_ASSERT(surface != nullptr);
	if (surface == nullptr)
	{
		return;
	}

	GADGET_BASIC_ASSERT(x >= 0 && x < surface->w);
	GADGET_BASIC_ASSERT(y >= 0 && y < surface->h);
	if (x < 0 || x >= surface->w || y < 0 || y >= surface->h)
	{
		GADGET_LOG_WARNING("Tried to assign pixel at ({},{}), max width/height is ({},{})", x, y, surface->w, surface->h);
		return;
	}

	if (Math::IsNearZero(color.a) || color.a <= 0.0f)
	{
		return;
	}

	const Color sRGB = color.ToSRGB();
	const auto finalColor = SDL_MapSurfaceRGBA(surface,
		static_cast<Uint8>(std::round(sRGB.r * 255.0f)),
		static_cast<Uint8>(std::round(sRGB.g * 255.0f)),
		static_cast<Uint8>(std::round(sRGB.b * 255.0f)),
		static_cast<Uint8>(std::round(sRGB.a * 255.0f))
	);
	
	AssignPixel(x, y, finalColor);
}

int32_t WindowSurfaceView::Width() const
{
	GADGET_BASIC_ASSERT(surface != nullptr);
	if (surface == nullptr)
	{
		return -1;
	}

	return surface->w;
}

int32_t WindowSurfaceView::Height() const
{
	GADGET_BASIC_ASSERT(surface != nullptr);
	if (surface == nullptr)
	{
		return -1;
	}

	return surface->h;
}

bool WindowSurfaceView::IsValid4BppSurface() const noexcept
{
	return surface != nullptr && surface->pixels != nullptr
		&& surface->w > 0 && surface->h > 0 && surface->pitch > 0
		&& SDL_BYTESPERPIXEL(surface->format) == sizeof(uint32_t)
		&& (static_cast<size_t>(surface->pitch) % sizeof(uint32_t)) == 0;
}

uint64_t WindowSurfaceView::GetPixelPitch() const
{
	GADGET_BASIC_ASSERT(surface->pitch > 0);
	return surface->pitch / sizeof(uint32_t);
}

std::span<uint32_t> WindowSurfaceView::GetPixels() const
{
	if (!IsValid4BppSurface())
	{
		GADGET_LOG_ERROR("Tried to get pixels from an invalid surface, or a surface with an invalid pixel format");
		return {};
	}

	return std::span(static_cast<uint32_t*>(surface->pixels), GetPixelPitch() * surface->h);
}

std::span<uint32_t> WindowSurfaceView::GetPixelRow(int32_t y) const
{
	return GetPixels().subspan(y * GetPixelPitch(), surface->w);
}

uint32_t& WindowSurfaceView::GetPixel(int32_t x, int32_t y)
{
	GADGET_BASIC_ASSERT(x >= 0 && x < surface->w);
	GADGET_BASIC_ASSERT(y >= 0 && y < surface->h);
	return GetPixelRow(y)[x];
}
