#pragma once

#include <optional>

#include <SDL3/SDL.h>

#include "GCore/ScreenCoordinate.hpp"
#include "GCore/Input/InputDefines.hpp"
#include "GCore/Math/Vector.hpp"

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
}
