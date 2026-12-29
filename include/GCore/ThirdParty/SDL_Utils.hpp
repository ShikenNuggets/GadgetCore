#pragma once

#include <SDL3/SDL_video.h>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

#include <SDL3/SDL.h>

#include "GCore/ScreenCoordinate.hpp"
#include "GCore/Input/InputDefines.hpp"
#include "GCore/Math/CoreMath.hpp"
#include "GCore/Math/Rect.hpp"
#include "GCore/Math/Vector.hpp"
#include "GCore/Platform/Cursor.hpp"

namespace Gadget::SDL_Utils
{
	ButtonId KeycodeToButtonId(SDL_Keycode key);
	ButtonId ScancodeToButtonId(SDL_Scancode scancode);
	[[nodiscard]] KeyModifiers KeymodToKeyModifiers(SDL_Keymod mod) noexcept;
	[[nodiscard]] double NormalizeScrollDelta(double delta, SDL_MouseWheelDirection direction) noexcept;
	ButtonId MouseToButtonId(Uint8 button);

	AxisId GamepadToAxisId(Uint8 axis);
	ButtonId GamepadToButtonId(Uint8 button);
	
	AxisId JoystickToAxisId(Uint8 axis);
	AxisId JoystickHorizontalHatToAxisId(Uint8 hat);
	AxisId JoystickVerticalHatToAxisId(Uint8 hat);
	ButtonId JoystickToButtonId(Uint8 button);

	[[nodiscard]] std::optional<Vector2D> TouchToWindowCoordinates(const SDL_TouchFingerEvent& finger, const ScreenCoordinate& windowSize, SDL_TouchDeviceType deviceType) noexcept;
	[[nodiscard]] SDL_SystemCursor SystemCursorToSDLCursor(Cursor::SystemCursor cursor) noexcept;

	template <Math::FloatLike T>
	[[nodiscard]] std::optional<SDL_Rect> RectToSDLRect(const TRect<T>& rect) noexcept
	{
		if (!rect.IsValid())
		{
			return {};
		}

		if (rect.max.x < rect.min.x || rect.max.y < rect.min.y)
		{
			return {}; // SDL rect can't be inverted
		}

		const auto toClampedInt = [](T value) noexcept -> std::optional<int>
		{
			const auto d = static_cast<double>(value);
			constexpr auto minInt = static_cast<double>(std::numeric_limits<int>::min());
			constexpr auto maxInt = static_cast<double>(std::numeric_limits<int>::max());
			if (d < minInt || d > maxInt)
			{
				return {};
			}

			return static_cast<int>(std::lround(d));
		};

		const auto xMin = toClampedInt(rect.min.x);
		const auto yMin = toClampedInt(rect.min.y);
		const auto xMax = toClampedInt(rect.max.x);
		const auto yMax = toClampedInt(rect.max.y);
		if (!xMin || !yMin || !xMax || !yMax)
		{
			return {};
		}

		const int64_t width = static_cast<int64_t>(*xMax) - static_cast<int64_t>(*xMin);
		const int64_t height = static_cast<int64_t>(*yMax) - static_cast<int64_t>(*yMin);
		if (width > std::numeric_limits<int>::max() || height > std::numeric_limits<int>::max())
		{
			return {};
		}

		return SDL_Rect{
			.x = *xMin,
			.y = *yMin,
			.w = static_cast<int>(width),
			.h = static_cast<int>(height)
		};
	}

	[[nodiscard]] SDL_WindowID GetEventWindowID(const SDL_Event& e) noexcept;
}
