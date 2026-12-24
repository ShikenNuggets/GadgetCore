#include <array>
#include <stdexcept>
#include <string>
#include <utility>

#include <catch2/catch_all.hpp>

#include <GCore/Input/InputDeviceHandle.hpp>

#include "TestUtils.hpp"

using namespace Gadget;

namespace
{
	struct ScopedJoystickSubsystem
	{
		bool initialized = false;

		ScopedJoystickSubsystem()
		{
			SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
			initialized = SDL_InitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD);
		}

		~ScopedJoystickSubsystem()
		{
			if (initialized)
			{
				SDL_QuitSubSystem(SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD);
			}
			SDL_ResetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);
		}

		ScopedJoystickSubsystem(const ScopedJoystickSubsystem&) = delete;
		ScopedJoystickSubsystem(ScopedJoystickSubsystem&&) = delete;
		ScopedJoystickSubsystem& operator=(const ScopedJoystickSubsystem&) = delete;
		ScopedJoystickSubsystem& operator=(ScopedJoystickSubsystem&&) = delete;
	};

	struct ScopedVirtualJoystick
	{
		SDL_JoystickID id = 0;

		explicit ScopedVirtualJoystick(SDL_JoystickType type, const char* name = "TestVirtualJoystick")
		{
			SDL_VirtualJoystickDesc desc{};
			SDL_INIT_INTERFACE(&desc);
			desc.type = type;
			desc.naxes = 1;
			desc.nbuttons = 1;
			desc.nhats = 0;
			desc.name = name;

			id = SDL_AttachVirtualJoystick(&desc);
		}

		~ScopedVirtualJoystick()
		{
			if (id != 0)
			{
				SDL_DetachVirtualJoystick(id);
			}
		}

		ScopedVirtualJoystick(const ScopedVirtualJoystick&) = delete;
		ScopedVirtualJoystick(ScopedVirtualJoystick&&) = delete;
		ScopedVirtualJoystick& operator=(const ScopedVirtualJoystick&) = delete;
		ScopedVirtualJoystick& operator=(ScopedVirtualJoystick&&) = delete;
	};
}

TEST_CASE("InputDeviceHandle::InputDeviceHandle", "[input_device_handle_constructor]")
{
	const ScopedJoystickSubsystem joystickSubsystem;
	REQUIRE(joystickSubsystem.initialized);
	const TestUtils::ScopedLogSilencer silenceLogs;

	SECTION("Throws std::runtime_error for invalid joystick ID")
	{
		REQUIRE_THROWS_AS(InputDeviceHandle(0), std::runtime_error);
		REQUIRE_THROWS_AS(InputDeviceHandle(999999), std::runtime_error);
	}
}

TEST_CASE("InputDeviceHandle::GetName", "[input_device_handle_get_name]")
{
	const ScopedJoystickSubsystem joystickSubsystem;
	REQUIRE(joystickSubsystem.initialized);
	const TestUtils::ScopedLogSilencer silenceLogs;

	SECTION("Returns name of attached virtual joystick")
	{
		const ScopedVirtualJoystick virtualJoy(SDL_JOYSTICK_TYPE_FLIGHT_STICK, "GadgetFlightStick");
		REQUIRE(virtualJoy.id != 0);

		const InputDeviceHandle handle(virtualJoy.id);
		REQUIRE(handle.GetName() == "GadgetFlightStick");
	}

	SECTION("Handles null virtual joystick name gracefully")
	{
		const ScopedVirtualJoystick virtualJoy(SDL_JOYSTICK_TYPE_FLIGHT_STICK, nullptr);
		REQUIRE(virtualJoy.id != 0);

		const InputDeviceHandle handle(virtualJoy.id);
		REQUIRE(!handle.GetName().empty());
	}
}

TEST_CASE("InputDeviceHandle::GetTypeName", "[input_device_handle_get_type_name]")
{
	const ScopedJoystickSubsystem joystickSubsystem;
	REQUIRE(joystickSubsystem.initialized);
	const TestUtils::ScopedLogSilencer silenceLogs;

	struct TypeExpectation
	{
		SDL_JoystickType type;
		std::string expectedName;
	};

	const auto expectedTypes = std::array<TypeExpectation, 10>
	{{
#ifdef GADGET_PLATFORM_WEB
		// SDL3 compiles a catch-all "default" gamepad mapping on Emscripten, so SDL_GetJoystickType promotes UNKNOWN to GAMEPAD.
		{ .type = SDL_JOYSTICK_TYPE_UNKNOWN, .expectedName = "Gamepad" },
#else
		{ .type = SDL_JOYSTICK_TYPE_UNKNOWN, .expectedName = "Unknown" },
#endif
		{ .type = SDL_JOYSTICK_TYPE_GAMEPAD, .expectedName = "Gamepad" },
		{ .type = SDL_JOYSTICK_TYPE_WHEEL, .expectedName = "Wheel" },
		{ .type = SDL_JOYSTICK_TYPE_ARCADE_STICK, .expectedName = "Arcade Stick" },
		{ .type = SDL_JOYSTICK_TYPE_FLIGHT_STICK, .expectedName = "Flight Stick" },
		{ .type = SDL_JOYSTICK_TYPE_DANCE_PAD, .expectedName = "Dance Pad" },
		{ .type = SDL_JOYSTICK_TYPE_GUITAR, .expectedName = "Guitar" },
		{ .type = SDL_JOYSTICK_TYPE_DRUM_KIT, .expectedName = "Drum Kit" },
		{ .type = SDL_JOYSTICK_TYPE_ARCADE_PAD, .expectedName = "Arcade Pad" },
		{ .type = SDL_JOYSTICK_TYPE_THROTTLE, .expectedName = "Throttle" },
	}};

	for (const auto& entry : expectedTypes)
	{
		DYNAMIC_SECTION("Maps joystick type " << std::to_underlying(entry.type) << " to " << entry.expectedName)
		{
			const ScopedVirtualJoystick virtualJoy(entry.type);
			REQUIRE(virtualJoy.id != 0);

			const InputDeviceHandle handle(virtualJoy.id);
			REQUIRE(handle.GetTypeName() == entry.expectedName);
		}
	}
}

TEST_CASE("InputDeviceHandle::IsGamepad", "[input_device_handle_is_gamepad]")
{
	const ScopedJoystickSubsystem joystickSubsystem;
	REQUIRE(joystickSubsystem.initialized);
	const TestUtils::ScopedLogSilencer silenceLogs;

	SECTION("Returns false for non-gamepad joystick types")
	{
		const ScopedVirtualJoystick virtualJoy(SDL_JOYSTICK_TYPE_FLIGHT_STICK);
		REQUIRE(virtualJoy.id != 0);

		const InputDeviceHandle handle(virtualJoy.id);
		REQUIRE(!handle.IsGamepad());
	}

	SECTION("Returns true for virtual gamepad")
	{
		const ScopedVirtualJoystick virtualJoy(SDL_JOYSTICK_TYPE_GAMEPAD);
		REQUIRE(virtualJoy.id != 0);

		const InputDeviceHandle handle(virtualJoy.id);
		REQUIRE(handle.IsGamepad());
	}
}
