#pragma once

#include <string>

#include <SDL3/SDL.h>

namespace Gadget
{
	class InputDeviceHandle
	{
	public:
		explicit InputDeviceHandle(SDL_JoystickID id);
		~InputDeviceHandle();

		InputDeviceHandle(const InputDeviceHandle&) = delete;
		InputDeviceHandle(InputDeviceHandle&&) = delete;
		InputDeviceHandle& operator=(const InputDeviceHandle&) = delete;
		InputDeviceHandle& operator=(InputDeviceHandle&&) = delete;

		[[nodiscard]] std::string_view GetName() const;
		[[nodiscard]] std::string GetTypeName() const;
		[[nodiscard]] bool IsGamepad() const;

	private:
		SDL_Joystick* joystick;
		SDL_Gamepad* gamepad;
		SDL_JoystickID internalId;
		SDL_JoystickType type;
	};
}
