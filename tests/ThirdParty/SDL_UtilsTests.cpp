#include <catch2/catch_all.hpp>

#include <GCore/ThirdParty/SDL_Utils.hpp>

#include "TestUtils.hpp"

using namespace Gadget;

TEST_CASE("SDL_Utils::KeycodeToButtonId", "[sdl_utils_keycode_to_button_id]")
{
	SECTION("Maps known keycodes")
	{
		REQUIRE(SDL_Utils::KeycodeToButtonId(SDLK_UNKNOWN) == ButtonId::Keyboard_Unknown);
		REQUIRE(SDL_Utils::KeycodeToButtonId(SDLK_A) == ButtonId::Keyboard_A);
		REQUIRE(SDL_Utils::KeycodeToButtonId(SDLK_Z) == ButtonId::Keyboard_Z);

		REQUIRE(SDL_Utils::KeycodeToButtonId(SDLK_0) == ButtonId::Keyboard_0);
		REQUIRE(SDL_Utils::KeycodeToButtonId(SDLK_9) == ButtonId::Keyboard_9);

		REQUIRE(SDL_Utils::KeycodeToButtonId(SDLK_F1) == ButtonId::Keyboard_F1);
		REQUIRE(SDL_Utils::KeycodeToButtonId(SDLK_F12) == ButtonId::Keyboard_F12);
	}

	SECTION("Returns ButtonId::None for unrecognized keycodes")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		REQUIRE(SDL_Utils::KeycodeToButtonId(static_cast<SDL_Keycode>(0x7FFFFFFF)) == ButtonId::None);
	}
}

TEST_CASE("SDL_Utils::MouseToButtonId", "[sdl_utils_mouse_to_button_id]")
{
	SECTION("Maps known mouse buttons")
	{
		REQUIRE(SDL_Utils::MouseToButtonId(SDL_BUTTON_LEFT) == ButtonId::Mouse_Left);
		REQUIRE(SDL_Utils::MouseToButtonId(SDL_BUTTON_MIDDLE) == ButtonId::Mouse_Middle);
		REQUIRE(SDL_Utils::MouseToButtonId(SDL_BUTTON_RIGHT) == ButtonId::Mouse_Right);
		REQUIRE(SDL_Utils::MouseToButtonId(SDL_BUTTON_X1) == ButtonId::Mouse_Button_4);
		REQUIRE(SDL_Utils::MouseToButtonId(SDL_BUTTON_X2) == ButtonId::Mouse_Button_5);
	}

	SECTION("Returns ButtonId::None for unrecognized mouse buttons")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		REQUIRE(SDL_Utils::MouseToButtonId(0) == ButtonId::None);
		REQUIRE(SDL_Utils::MouseToButtonId(255) == ButtonId::None);
	}
}

TEST_CASE("SDL_Utils::GamepadToAxisId", "[sdl_utils_gamepad_to_axis_id]")
{
	REQUIRE(SDL_Utils::GamepadToAxisId(SDL_GAMEPAD_AXIS_LEFTX) == AxisId::Gamepad_LeftStick_Horizontal);
	REQUIRE(SDL_Utils::GamepadToAxisId(SDL_GAMEPAD_AXIS_LEFTY) == AxisId::Gamepad_LeftStick_Vertical);
	REQUIRE(SDL_Utils::GamepadToAxisId(SDL_GAMEPAD_AXIS_RIGHTX) == AxisId::Gamepad_RightStick_Horizontal);
	REQUIRE(SDL_Utils::GamepadToAxisId(SDL_GAMEPAD_AXIS_RIGHTY) == AxisId::Gamepad_RightStick_Vertical);
	REQUIRE(SDL_Utils::GamepadToAxisId(SDL_GAMEPAD_AXIS_LEFT_TRIGGER) == AxisId::Gamepad_LeftTrigger);
	REQUIRE(SDL_Utils::GamepadToAxisId(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) == AxisId::Gamepad_RightTrigger);

	REQUIRE(SDL_Utils::GamepadToAxisId(SDL_GAMEPAD_AXIS_INVALID) == AxisId::None);
}

TEST_CASE("SDL_Utils::GamepadToButtonId", "[sdl_utils_gamepad_to_button_id]")
{
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_SOUTH) == ButtonId::Gamepad_Face_Down);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_EAST) == ButtonId::Gamepad_Face_Right);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_WEST) == ButtonId::Gamepad_Face_Left);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_NORTH) == ButtonId::Gamepad_Face_Up);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_BACK) == ButtonId::Gamepad_Select);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_GUIDE) == ButtonId::Gamepad_Home);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_START) == ButtonId::Gamepad_Start);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_LEFT_STICK) == ButtonId::Gamepad_AnalogClick_Left);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_RIGHT_STICK) == ButtonId::Gamepad_AnalogClick_Right);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) == ButtonId::Gamepad_Shoulder_L1);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) == ButtonId::Gamepad_Shoulder_R1);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_DPAD_UP) == ButtonId::Gamepad_Dpad_Up);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_DPAD_DOWN) == ButtonId::Gamepad_Dpad_Down);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_DPAD_LEFT) == ButtonId::Gamepad_Dpad_Left);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_DPAD_RIGHT) == ButtonId::Gamepad_Dpad_Right);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_MISC1) == ButtonId::Gamepad_Misc1);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1) == ButtonId::Gamepad_Paddle_Right1);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_LEFT_PADDLE1) == ButtonId::Gamepad_Paddle_Left1);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2) == ButtonId::Gamepad_Paddle_Right2);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_LEFT_PADDLE2) == ButtonId::Gamepad_Paddle_Left2);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_TOUCHPAD) == ButtonId::Gamepad_Touchpad);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_MISC2) == ButtonId::Gamepad_Misc2);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_MISC3) == ButtonId::Gamepad_Misc3);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_MISC4) == ButtonId::Gamepad_Misc4);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_MISC5) == ButtonId::Gamepad_Misc5);
	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_MISC6) == ButtonId::Gamepad_Misc6);

	REQUIRE(SDL_Utils::GamepadToButtonId(SDL_GAMEPAD_BUTTON_INVALID) == ButtonId::None);
}

TEST_CASE("SDL_Utils::JoystickToAxisId", "[sdl_utils_joystick_to_axis_id]")
{
	SECTION("Maps valid joystick axes")
	{
		REQUIRE(SDL_Utils::JoystickToAxisId(0) == AxisId::Joystick_Raw_Axis0);
		REQUIRE(SDL_Utils::JoystickToAxisId(1) == AxisId::Joystick_Raw_Axis1);
		REQUIRE(SDL_Utils::JoystickToAxisId(2) == AxisId::Joystick_Raw_Axis2);
		REQUIRE(SDL_Utils::JoystickToAxisId(3) == AxisId::Joystick_Raw_Axis3);
		REQUIRE(SDL_Utils::JoystickToAxisId(4) == AxisId::Joystick_Raw_Axis4);
		REQUIRE(SDL_Utils::JoystickToAxisId(5) == AxisId::Joystick_Raw_Axis5);
		REQUIRE(SDL_Utils::JoystickToAxisId(6) == AxisId::Joystick_Raw_Axis6);
		REQUIRE(SDL_Utils::JoystickToAxisId(7) == AxisId::Joystick_Raw_Axis7);
	}

	SECTION("Returns AxisId::None for out-of-range axes")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		REQUIRE(SDL_Utils::JoystickToAxisId(Input::Bounds::maxJoystickAxes) == AxisId::None);
		REQUIRE(SDL_Utils::JoystickToAxisId(255) == AxisId::None);
	}
}

TEST_CASE("SDL_Utils::JoystickHorizontalHatToAxisId", "[sdl_utils_joystick_horizontal_hat_to_axis_id]")
{
	SECTION("Maps valid horizontal joystick hats")
	{
		REQUIRE(SDL_Utils::JoystickHorizontalHatToAxisId(0) == AxisId::Joystick_Raw_Hat0_Horizontal);
		REQUIRE(SDL_Utils::JoystickHorizontalHatToAxisId(1) == AxisId::Joystick_Raw_Hat1_Horizontal);
		REQUIRE(SDL_Utils::JoystickHorizontalHatToAxisId(2) == AxisId::Joystick_Raw_Hat2_Horizontal);
		REQUIRE(SDL_Utils::JoystickHorizontalHatToAxisId(3) == AxisId::Joystick_Raw_Hat3_Horizontal);
	}

	SECTION("Returns AxisId::None for out-of-range hats")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		REQUIRE(SDL_Utils::JoystickHorizontalHatToAxisId(Input::Bounds::maxJoystickHats) == AxisId::None);
		REQUIRE(SDL_Utils::JoystickHorizontalHatToAxisId(255) == AxisId::None);
	}
}

TEST_CASE("SDL_Utils::JoystickVerticalHatToAxisId", "[sdl_utils_joystick_vertical_hat_to_axis_id]")
{
	SECTION("Maps valid vertical joystick hats")
	{
		REQUIRE(SDL_Utils::JoystickVerticalHatToAxisId(0) == AxisId::Joystick_Raw_Hat0_Vertical);
		REQUIRE(SDL_Utils::JoystickVerticalHatToAxisId(1) == AxisId::Joystick_Raw_Hat1_Vertical);
		REQUIRE(SDL_Utils::JoystickVerticalHatToAxisId(2) == AxisId::Joystick_Raw_Hat2_Vertical);
		REQUIRE(SDL_Utils::JoystickVerticalHatToAxisId(3) == AxisId::Joystick_Raw_Hat3_Vertical);
	}

	SECTION("Returns AxisId::None for out-of-range hats")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		REQUIRE(SDL_Utils::JoystickVerticalHatToAxisId(Input::Bounds::maxJoystickHats) == AxisId::None);
		REQUIRE(SDL_Utils::JoystickVerticalHatToAxisId(255) == AxisId::None);
	}
}

TEST_CASE("SDL_Utils::JoystickToButtonId", "[sdl_utils_joystick_to_button_id]")
{
	SECTION("Maps valid joystick buttons")
	{
		for (Uint8 button = 0; button < Input::Bounds::maxJoystickButtons; ++button)
		{
			const auto expected = static_cast<ButtonId>(static_cast<uint16_t>(ButtonId::Joystick_Raw_Button00) + button);
			REQUIRE(SDL_Utils::JoystickToButtonId(button) == expected);
		}
	}

	SECTION("Returns ButtonId::None for out-of-range buttons")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		REQUIRE(SDL_Utils::JoystickToButtonId(Input::Bounds::maxJoystickButtons) == ButtonId::None);
		REQUIRE(SDL_Utils::JoystickToButtonId(255) == ButtonId::None);
	}
}
