#include <SDL3/SDL_mouse.h>
#include <catch2/catch_test_macros.hpp>
#include <limits>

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

TEST_CASE("SDL_Utils::TouchToWindowCoordinates", "[sdl_utils_touch_to_window_coordinates]")
{
	using Catch::Approx;

	SDL_TouchFingerEvent finger{};
	finger.x = 0.25f;
	finger.y = 0.75f;

	SECTION("Scales normalized coordinates for direct and invalid/synthetic touch devices")
	{
		const auto directPos = SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(800, 600), SDL_TOUCH_DEVICE_DIRECT);
		REQUIRE(directPos.has_value());
		if (directPos.has_value())
		{
			REQUIRE(directPos->x == Approx(200.0));
			REQUIRE(directPos->y == Approx(450.0));
		}

		const auto invalidPos = SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(800, 600), SDL_TOUCH_DEVICE_INVALID);
		REQUIRE(invalidPos.has_value());
		if (invalidPos.has_value())
		{
			REQUIRE(invalidPos->x == Approx(200.0));
			REQUIRE(invalidPos->y == Approx(450.0));
		}

		finger.x = 0.0f;
		finger.y = 1.0f;
		const auto cornerPos = SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(1280, 720), SDL_TOUCH_DEVICE_DIRECT);
		REQUIRE(cornerPos.has_value());
		if (cornerPos.has_value())
		{
			REQUIRE(cornerPos->x == Approx(0.0));
			REQUIRE(cornerPos->y == Approx(720.0));
		}
	}

	SECTION("Returns nullopt for indirect touch devices")
	{
		REQUIRE_FALSE(SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(800, 600), SDL_TOUCH_DEVICE_INDIRECT_ABSOLUTE).has_value());
		REQUIRE_FALSE(SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(800, 600), SDL_TOUCH_DEVICE_INDIRECT_RELATIVE).has_value());
	}

	SECTION("Returns nullopt for non-positive window dimensions")
	{
		REQUIRE_FALSE(SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(0, 600), SDL_TOUCH_DEVICE_DIRECT).has_value());
		REQUIRE_FALSE(SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(800, 0), SDL_TOUCH_DEVICE_DIRECT).has_value());
		REQUIRE_FALSE(SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(-800, 600), SDL_TOUCH_DEVICE_DIRECT).has_value());
		REQUIRE_FALSE(SDL_Utils::TouchToWindowCoordinates(finger, ScreenCoordinate(800, -600), SDL_TOUCH_DEVICE_DIRECT).has_value());
	}
}

TEST_CASE("SDL_Utils::ScancodeToButtonId", "[sdl_utils_scancode_to_button_id]")
{
	SECTION("Maps known scancodes")
	{
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_UNKNOWN) == ButtonId::Keyboard_Unknown);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_A) == ButtonId::Keyboard_A);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_W) == ButtonId::Keyboard_W);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_Z) == ButtonId::Keyboard_Z);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_1) == ButtonId::Keyboard_1);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_0) == ButtonId::Keyboard_0);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_LCTRL) == ButtonId::Keyboard_LeftCtrl);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_RSHIFT) == ButtonId::Keyboard_RightShift);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_F1) == ButtonId::Keyboard_F1);
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_F12) == ButtonId::Keyboard_F12);
	}

	SECTION("Returns ButtonId::None for unrecognized scancodes")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		REQUIRE(SDL_Utils::ScancodeToButtonId(SDL_SCANCODE_COUNT) == ButtonId::None);
	}
}

TEST_CASE("SDL_Utils::KeymodToKeyModifiers", "[sdl_utils_keymod_to_key_modifiers]")
{
	SECTION("Maps none and individual modifier flags")
	{
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_NONE) == KeyModifiers::None);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_LSHIFT) == KeyModifiers::LeftShift);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_RSHIFT) == KeyModifiers::RightShift);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_LCTRL) == KeyModifiers::LeftCtrl);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_RCTRL) == KeyModifiers::RightCtrl);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_LALT) == KeyModifiers::LeftAlt);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_RALT) == KeyModifiers::RightAlt);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_LGUI) == KeyModifiers::LeftSuper);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_RGUI) == KeyModifiers::RightSuper);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_NUM) == KeyModifiers::NumLock);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_CAPS) == KeyModifiers::CapsLock);
		REQUIRE(SDL_Utils::KeymodToKeyModifiers(SDL_KMOD_SCROLL) == KeyModifiers::ScrollLock);
	}

	SECTION("Combines multiple modifier flags and matches composite masks")
	{
		const auto mods = SDL_Utils::KeymodToKeyModifiers(static_cast<SDL_Keymod>(SDL_KMOD_LCTRL | SDL_KMOD_RSHIFT | SDL_KMOD_CAPS));
		REQUIRE(HasModifier(mods, KeyModifiers::LeftCtrl));
		REQUIRE(HasModifier(mods, KeyModifiers::Ctrl));
		REQUIRE(HasModifier(mods, KeyModifiers::RightShift));
		REQUIRE(HasModifier(mods, KeyModifiers::Shift));
		REQUIRE(HasModifier(mods, KeyModifiers::CapsLock));
		REQUIRE_FALSE(HasModifier(mods, KeyModifiers::RightCtrl));
		REQUIRE_FALSE(HasModifier(mods, KeyModifiers::Alt));
		REQUIRE_FALSE(HasModifier(mods, KeyModifiers::Super));
	}
}

TEST_CASE("SDL_Utils::NormalizeScrollDelta", "[sdl_utils_normalize_scroll_delta]")
{
	using Catch::Approx;

	REQUIRE(SDL_Utils::NormalizeScrollDelta(1.5, SDL_MOUSEWHEEL_NORMAL) == Approx(1.5));
	REQUIRE(SDL_Utils::NormalizeScrollDelta(-2.0, SDL_MOUSEWHEEL_NORMAL) == Approx(-2.0));
	REQUIRE(SDL_Utils::NormalizeScrollDelta(1.5, SDL_MOUSEWHEEL_FLIPPED) == Approx(-1.5));
	REQUIRE(SDL_Utils::NormalizeScrollDelta(-2.0, SDL_MOUSEWHEEL_FLIPPED) == Approx(2.0));
}

TEST_CASE("SDL_Utils::RectToSDLRect", "[sdl_utils_rect_to_sdl_rect]")
{
	SECTION("Converts valid float and double rects")
	{
		const RectF floatRect(10.0f, 20.0f, 110.0f, 70.0f);
		const auto floatResult = SDL_Utils::RectToSDLRect(floatRect);
		REQUIRE(floatResult.has_value());
		if (floatResult.has_value())
		{
			REQUIRE(floatResult->x == 10);
			REQUIRE(floatResult->y == 20);
			REQUIRE(floatResult->w == 100);
			REQUIRE(floatResult->h == 50);
		}

		const RectD doubleRect(-15.0, -5.0, 25.0, 15.0);
		const auto doubleResult = SDL_Utils::RectToSDLRect(doubleRect);
		REQUIRE(doubleResult.has_value());
		if (doubleResult.has_value())
		{
			REQUIRE(doubleResult->x == -15);
			REQUIRE(doubleResult->y == -5);
			REQUIRE(doubleResult->w == 40);
			REQUIRE(doubleResult->h == 20);
		}
	}

	SECTION("Rounds edges without drifting width or height")
	{
		const RectD fractional(0.6, 1.4, 10.4, 11.6);
		const auto result = SDL_Utils::RectToSDLRect(fractional);
		REQUIRE(result.has_value());
		if (result.has_value())
		{
			REQUIRE(result->x == 1);
			REQUIRE(result->y == 1);
			REQUIRE(result->w == 9);
			REQUIRE(result->h == 11);
		}
	}

	SECTION("Allows zero-width and zero-height rects")
	{
		const RectF caretRect(50.0f, 25.0f, 50.0f, 45.0f);
		const auto result = SDL_Utils::RectToSDLRect(caretRect);
		REQUIRE(result.has_value());
		if (result.has_value())
		{
			REQUIRE(result->x == 50);
			REQUIRE(result->y == 25);
			REQUIRE(result->w == 0);
			REQUIRE(result->h == 20);
		}

		const RectF pointRect(12.0f, 34.0f, 12.0f, 34.0f);
		const auto pointResult = SDL_Utils::RectToSDLRect(pointRect);
		REQUIRE(pointResult.has_value());
		if (pointResult.has_value())
		{
			REQUIRE(pointResult->x == 12);
			REQUIRE(pointResult->y == 34);
			REQUIRE(pointResult->w == 0);
			REQUIRE(pointResult->h == 0);
		}
	}

	SECTION("Returns nullopt for default-constructed, NaN, infinite, inverted, or out-of-range rects")
	{
		const RectF defaultRect;
		REQUIRE_FALSE(SDL_Utils::RectToSDLRect(defaultRect).has_value());

		const float nan = std::numeric_limits<float>::quiet_NaN();
		const RectF nanRect(nan, 0.0f, 10.0f, 10.0f);
		REQUIRE_FALSE(SDL_Utils::RectToSDLRect(nanRect).has_value());

		const double inf = std::numeric_limits<double>::infinity();
		const RectD infRect(0.0, 0.0, inf, 10.0);
		REQUIRE_FALSE(SDL_Utils::RectToSDLRect(infRect).has_value());

		const RectF invertedX(20.0f, 0.0f, 10.0f, 10.0f);
		REQUIRE_FALSE(SDL_Utils::RectToSDLRect(invertedX).has_value());

		const RectF invertedY(0.0f, 20.0f, 10.0f, 10.0f);
		REQUIRE_FALSE(SDL_Utils::RectToSDLRect(invertedY).has_value());

		const RectD spanOverflow(-2'000'000'000.0, 0.0, 2'000'000'000.0, 10.0);
		REQUIRE_FALSE(SDL_Utils::RectToSDLRect(spanOverflow).has_value());

		const RectD coordOverflow(0.0, 0.0, 3'000'000'000.0, 10.0);
		REQUIRE_FALSE(SDL_Utils::RectToSDLRect(coordOverflow).has_value());
	}
}

TEST_CASE("SDL_Utils::SystemCursorToSDLCursor", "[sdl_utils_system_cursor_to_sdl_cursor]")
{
	SECTION("Maps all known system cursors")
	{
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::Default) == SDL_SYSTEM_CURSOR_DEFAULT);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::Text) == SDL_SYSTEM_CURSOR_TEXT);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::Wait) == SDL_SYSTEM_CURSOR_WAIT);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::Crosshair) == SDL_SYSTEM_CURSOR_CROSSHAIR);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::Progress) == SDL_SYSTEM_CURSOR_PROGRESS);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeNWSE) == SDL_SYSTEM_CURSOR_NWSE_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeNESW) == SDL_SYSTEM_CURSOR_NESW_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeEW) == SDL_SYSTEM_CURSOR_EW_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeNS) == SDL_SYSTEM_CURSOR_NS_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::Move) == SDL_SYSTEM_CURSOR_MOVE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::NotAllowed) == SDL_SYSTEM_CURSOR_NOT_ALLOWED);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::Pointer) == SDL_SYSTEM_CURSOR_POINTER);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeNW) == SDL_SYSTEM_CURSOR_NW_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeN) == SDL_SYSTEM_CURSOR_N_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeNE) == SDL_SYSTEM_CURSOR_NE_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeE) == SDL_SYSTEM_CURSOR_E_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeSE) == SDL_SYSTEM_CURSOR_SE_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeS) == SDL_SYSTEM_CURSOR_S_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeSW) == SDL_SYSTEM_CURSOR_SW_RESIZE);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::ResizeW) == SDL_SYSTEM_CURSOR_W_RESIZE);
	}

	SECTION("Returns default for invalid cursor enum values")
	{
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(Cursor::SystemCursor::SystemCursor_MAX) == SDL_SYSTEM_CURSOR_DEFAULT);
		REQUIRE(SDL_Utils::SystemCursorToSDLCursor(static_cast<Cursor::SystemCursor>(255)) == SDL_SYSTEM_CURSOR_DEFAULT);
	}
}

TEST_CASE("SDL_Utils::GetEventWindowID", "[sdl_utils_get_event_window_id]")
{
	struct ScopedDummyWindow
	{
		bool didInit = false;
		SDL_Window* window = nullptr;
		SDL_WindowID windowId = 0;

		ScopedDummyWindow()
		{
			SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
			didInit = SDL_InitSubSystem(SDL_INIT_VIDEO);
			if (didInit)
			{
				window = SDL_CreateWindow("SDL_UtilsTestWindow", 320, 240, 0);
				if (window != nullptr)
				{
					windowId = SDL_GetWindowID(window);
				}
			}
		}

		~ScopedDummyWindow()
		{
			if (window != nullptr)
			{
				SDL_DestroyWindow(window);
			}

			if (didInit)
			{
				SDL_QuitSubSystem(SDL_INIT_VIDEO);
				if (SDL_WasInit(0) == 0)
				{
					SDL_Quit();
				}
			}

			SDL_ResetHint(SDL_HINT_VIDEO_DRIVER);
		}

		ScopedDummyWindow(const ScopedDummyWindow&) = delete;
		ScopedDummyWindow(ScopedDummyWindow&&) = delete;
		ScopedDummyWindow& operator=(const ScopedDummyWindow&) = delete;
		ScopedDummyWindow& operator=(ScopedDummyWindow&&) = delete;
	};

	const ScopedDummyWindow dummy;
	REQUIRE(dummy.didInit);
	REQUIRE(dummy.window != nullptr);
	REQUIRE(dummy.windowId != 0);

	SECTION("Extracts windowID for live window across windowed event types")
	{
		SDL_Event windowEvent{};
		windowEvent.type = SDL_EVENT_WINDOW_RESIZED;
		windowEvent.window.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(windowEvent) == dummy.windowId);

		windowEvent.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
		windowEvent.window.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(windowEvent) == dummy.windowId);

		SDL_Event keyEvent{};
		keyEvent.type = SDL_EVENT_KEY_DOWN;
		keyEvent.key.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(keyEvent) == dummy.windowId);

		SDL_Event textInputEvent{};
		textInputEvent.type = SDL_EVENT_TEXT_INPUT;
		textInputEvent.text.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(textInputEvent) == dummy.windowId);

		SDL_Event textEditEvent{};
		textEditEvent.type = SDL_EVENT_TEXT_EDITING;
		textEditEvent.edit.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(textEditEvent) == dummy.windowId);

		SDL_Event motionEvent{};
		motionEvent.type = SDL_EVENT_MOUSE_MOTION;
		motionEvent.motion.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(motionEvent) == dummy.windowId);

		SDL_Event buttonEvent{};
		buttonEvent.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
		buttonEvent.button.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(buttonEvent) == dummy.windowId);

		SDL_Event wheelEvent{};
		wheelEvent.type = SDL_EVENT_MOUSE_WHEEL;
		wheelEvent.wheel.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(wheelEvent) == dummy.windowId);

		SDL_Event fingerEvent{};
		fingerEvent.type = SDL_EVENT_FINGER_MOTION;
		fingerEvent.tfinger.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(fingerEvent) == dummy.windowId);

		SDL_Event dropEvent{};
		dropEvent.type = SDL_EVENT_DROP_FILE;
		dropEvent.drop.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(dropEvent) == dummy.windowId);

		SDL_Event userEvent{};
		userEvent.type = SDL_EVENT_USER;
		userEvent.user.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(userEvent) == dummy.windowId);

		SDL_Event pinchEvent{};
		pinchEvent.type = SDL_EVENT_PINCH_UPDATE;
		pinchEvent.pinch.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(pinchEvent) == dummy.windowId);

		SDL_Event penEvent{};
		penEvent.type = SDL_EVENT_PEN_MOTION;
		penEvent.pmotion.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(penEvent) == dummy.windowId);

		SDL_Event renderEvent{};
		renderEvent.type = SDL_EVENT_RENDER_DEVICE_RESET;
		renderEvent.render.windowID = dummy.windowId;
		REQUIRE(SDL_Utils::GetEventWindowID(renderEvent) == dummy.windowId);
	}

	SECTION("Returns zero for global events, unset windowIDs, and unknown windowIDs")
	{
		SDL_Event quitEvent{};
		quitEvent.type = SDL_EVENT_QUIT;
		REQUIRE(SDL_Utils::GetEventWindowID(quitEvent) == 0);

		SDL_Event gamepadEvent{};
		gamepadEvent.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
		REQUIRE(SDL_Utils::GetEventWindowID(gamepadEvent) == 0);

		SDL_Event joystickEvent{};
		joystickEvent.type = SDL_EVENT_JOYSTICK_AXIS_MOTION;
		REQUIRE(SDL_Utils::GetEventWindowID(joystickEvent) == 0);

		SDL_Event displayEvent{};
		displayEvent.type = SDL_EVENT_DISPLAY_ADDED;
		REQUIRE(SDL_Utils::GetEventWindowID(displayEvent) == 0);

		SDL_Event clipboardEvent{};
		clipboardEvent.type = SDL_EVENT_CLIPBOARD_UPDATE;
		REQUIRE(SDL_Utils::GetEventWindowID(clipboardEvent) == 0);

		SDL_Event unsetWindowEvent{};
		unsetWindowEvent.type = SDL_EVENT_KEY_DOWN;
		unsetWindowEvent.key.windowID = 0;
		REQUIRE(SDL_Utils::GetEventWindowID(unsetWindowEvent) == 0);

		SDL_Event unknownWindowEvent{};
		unknownWindowEvent.type = SDL_EVENT_WINDOW_RESIZED;
		unknownWindowEvent.window.windowID = dummy.windowId + 999;
		REQUIRE(SDL_Utils::GetEventWindowID(unknownWindowEvent) == 0);
	}
}
