#pragma once

#include <cstdint>
#include <string_view>

namespace Gadget
{
	namespace Input::Bounds
	{
		static constexpr auto maxJoystickButtons = 32;
		static constexpr auto maxJoystickAxes = 8;
		static constexpr auto maxJoystickHats = 4;
	}

	enum class ButtonId : uint16_t
	{
		None = 0,

		// ----- Gamepad ----- //
		Gamepad_Shoulder_L1,
		Gamepad_Shoulder_L2,
		Gamepad_Shoulder_R1,
		Gamepad_Shoulder_R2,
		Gamepad_Dpad_Up,
		Gamepad_Dpad_Down,
		Gamepad_Dpad_Left,
		Gamepad_Dpad_Right,
		Gamepad_Start,
		Gamepad_Select,
		Gamepad_Home,
		Gamepad_Face_Up,
		Gamepad_Face_Down,
		Gamepad_Face_Left,
		Gamepad_Face_Right,
		Gamepad_AnalogClick_Left,
		Gamepad_AnalogClick_Right,

		Gamepad_Paddle_Left1,
		Gamepad_Paddle_Left2,
		Gamepad_Paddle_Right1,
		Gamepad_Paddle_Right2,
		Gamepad_Touchpad,
		Gamepad_Misc1,
		Gamepad_Misc2,
		Gamepad_Misc3,
		Gamepad_Misc4,
		Gamepad_Misc5,
		Gamepad_Misc6,

		// ----- Raw Joystick ----- //
		Joystick_Raw_Button00,
		Joystick_Raw_Button01,
		Joystick_Raw_Button02,
		Joystick_Raw_Button03,
		Joystick_Raw_Button04,
		Joystick_Raw_Button05,
		Joystick_Raw_Button06,
		Joystick_Raw_Button07,
		Joystick_Raw_Button08,
		Joystick_Raw_Button09,
		Joystick_Raw_Button10,
		Joystick_Raw_Button11,
		Joystick_Raw_Button12,
		Joystick_Raw_Button13,
		Joystick_Raw_Button14,
		Joystick_Raw_Button15,
		Joystick_Raw_Button16,
		Joystick_Raw_Button17,
		Joystick_Raw_Button18,
		Joystick_Raw_Button19,
		Joystick_Raw_Button20,
		Joystick_Raw_Button21,
		Joystick_Raw_Button22,
		Joystick_Raw_Button23,
		Joystick_Raw_Button24,
		Joystick_Raw_Button25,
		Joystick_Raw_Button26,
		Joystick_Raw_Button27,
		Joystick_Raw_Button28,
		Joystick_Raw_Button29,
		Joystick_Raw_Button30,
		Joystick_Raw_Button31,
		// DInput supports up to 128 buttons, but in practice many apps only recognize 32
		// Feel free to add more as necessary

		// ----- Mouse ----- //
		Mouse_Left,
		Mouse_Right,
		Mouse_Middle,
		Mouse_Scroll_Up,
		Mouse_Scroll_Down,
		Mouse_Scroll_Left,
		Mouse_Scroll_Right,
		Mouse_Button_4,
		Mouse_Button_5,

		// ----- Keyboard ----- //
		Keyboard_Unknown,
		Keyboard_Return,
		Keyboard_Escape,
		Keyboard_Backspace,
		Keyboard_Tab,
		Keyboard_Space,
		Keyboard_Exclaim,
		Keyboard_DoubleApostrophe,
		Keyboard_Hash,
		Keyboard_Dollar,
		Keyboard_Percent,
		Keyboard_Ampersand,
		Keyboard_Apostrophe,
		Keyboard_Leftparen,
		Keyboard_Rightparen,
		Keyboard_Asterisk,
		Keyboard_Plus,
		Keyboard_Comma,
		Keyboard_Minus,
		Keyboard_Period,
		Keyboard_Slash,
		Keyboard_0,
		Keyboard_1,
		Keyboard_2,
		Keyboard_3,
		Keyboard_4,
		Keyboard_5,
		Keyboard_6,
		Keyboard_7,
		Keyboard_8,
		Keyboard_9,
		Keyboard_Colon,
		Keyboard_Semicolon,
		Keyboard_Less,
		Keyboard_Equals,
		Keyboard_Greater,
		Keyboard_Question,
		Keyboard_At,
		Keyboard_LeftBracket,
		Keyboard_Backslash,
		Keyboard_RightBracket,
		Keyboard_Caret,
		Keyboard_Underscore,
		Keyboard_Grave,
		Keyboard_A,
		Keyboard_B,
		Keyboard_C,
		Keyboard_D,
		Keyboard_E,
		Keyboard_F,
		Keyboard_G,
		Keyboard_H,
		Keyboard_I, // NOLINT(misc-confusable-identifiers)
		Keyboard_J,
		Keyboard_K,
		Keyboard_L,
		Keyboard_M,
		Keyboard_N,
		Keyboard_O, // NOLINT(misc-confusable-identifiers)
		Keyboard_P,
		Keyboard_Q,
		Keyboard_R,
		Keyboard_S,
		Keyboard_T,
		Keyboard_U,
		Keyboard_V,
		Keyboard_W,
		Keyboard_X,
		Keyboard_Y,
		Keyboard_Z,
		Keyboard_LeftBrace,
		Keyboard_Pipe,
		Keyboard_RightBrace,
		Keyboard_Tilde,
		Keyboard_Delete,
		Keyboard_PlusMinus,
		// Scancodes
		Keyboard_CapsLock,
		Keyboard_F1,
		Keyboard_F2,
		Keyboard_F3,
		Keyboard_F4,
		Keyboard_F5,
		Keyboard_F6,
		Keyboard_F7,
		Keyboard_F8,
		Keyboard_F9,
		Keyboard_F10,
		Keyboard_F11,
		Keyboard_F12,
		Keyboard_PrintScreen,
		Keyboard_ScrollLock,
		Keyboard_Pause,
		Keyboard_Insert,
		Keyboard_Home,
		Keyboard_PageUp,
		Keyboard_End,
		Keyboard_PageDown,
		Keyboard_Right,
		Keyboard_Left,
		Keyboard_Down,
		Keyboard_Up,
		Keyboard_NumLockClear,
		Keyboard_KP_Divide,
		Keyboard_KP_Multiply,
		Keyboard_KP_Minus,
		Keyboard_KP_Plus,
		Keyboard_KP_Enter,
		Keyboard_KP_1,
		Keyboard_KP_2,
		Keyboard_KP_3,
		Keyboard_KP_4,
		Keyboard_KP_5,
		Keyboard_KP_6,
		Keyboard_KP_7,
		Keyboard_KP_8,
		Keyboard_KP_9,
		Keyboard_KP_0,
		Keyboard_KP_Period,
		Keyboard_Application,
		Keyboard_Power,
		Keyboard_KP_Equals,
		Keyboard_F13,
		Keyboard_F14,
		Keyboard_F15,
		Keyboard_F16,
		Keyboard_F17,
		Keyboard_F18,
		Keyboard_F19,
		Keyboard_F20,
		Keyboard_F21,
		Keyboard_F22,
		Keyboard_F23,
		Keyboard_F24,
		Keyboard_Execute,
		Keyboard_Help,
		Keyboard_Menu,
		Keyboard_Select,
		Keyboard_Stop,
		Keyboard_Again,
		Keyboard_Undo,
		Keyboard_Cut,
		Keyboard_Copy,
		Keyboard_Paste,
		Keyboard_Find,
		Keyboard_Mute,
		Keyboard_VolumeUp,
		Keyboard_VolumeDown,
		Keyboard_KP_Comma,
		Keyboard_KP_EqualsAS400,
		Keyboard_AltErase,
		Keyboard_SysReq,
		Keyboard_Cancel,
		Keyboard_Clear,
		Keyboard_Prior,
		Keyboard_Return2,
		Keyboard_Separator,
		Keyboard_Out,
		Keyboard_Oper,
		Keyboard_ClearAgain,
		Keyboard_CrSel,
		Keyboard_ExSel,
		Keyboard_KP_00,
		Keyboard_KP_000,
		Keyboard_ThousandsSeparator,
		Keyboard_DecimalSeparator,
		Keyboard_CurrencyUnit,
		Keyboard_CurrencySubunit,
		Keyboard_KP_LeftParen,
		Keyboard_KP_RightParen,
		Keyboard_KP_LeftBrace,
		Keyboard_KP_RightBrace,
		Keyboard_KP_Tab,
		Keyboard_KP_Backspace,
		Keyboard_KP_A,
		Keyboard_KP_B,
		Keyboard_KP_C,
		Keyboard_KP_D,
		Keyboard_KP_E,
		Keyboard_KP_F,
		Keyboard_KP_XOR,
		Keyboard_KP_Power,
		Keyboard_KP_Percent,
		Keyboard_KP_Less,
		Keyboard_KP_Greater,
		Keyboard_KP_Ampersand,
		Keyboard_KP_DoubleAmpersand,
		Keyboard_KP_VerticalBar,
		Keyboard_KP_DoubleVerticalBar,
		Keyboard_KP_Colon,
		Keyboard_KP_Hash,
		Keyboard_KP_Space,
		Keyboard_KP_At,
		Keyboard_KP_Exclam,
		Keyboard_KP_MemStore,
		Keyboard_KP_MemRecall,
		Keyboard_KP_MemClear,
		Keyboard_KP_MemAdd,
		Keyboard_KP_MemSubtract,
		Keyboard_KP_MemMultiply,
		Keyboard_KP_MemDivide,
		Keyboard_KP_PlusMinus,
		Keyboard_KP_Clear,
		Keyboard_KP_ClearEntry,
		Keyboard_KP_Binary,
		Keyboard_KP_Octal,
		Keyboard_KP_Decimal,
		Keyboard_KP_Hexadecimal,
		Keyboard_LeftCtrl,
		Keyboard_LeftShift,
		Keyboard_LeftAlt,
		Keyboard_LeftGUI,
		Keyboard_RightCtrl,
		Keyboard_RightShift,
		Keyboard_RightAlt,
		Keyboard_RightGUI,
		Keyboard_Mode,
		Keyboard_Sleep,
		Keyboard_Wake,
		Keyboard_Channel_Increment,
		Keyboard_Channel_Decrement,
		Keyboard_Media_Play,
		Keyboard_Media_Pause,
		Keyboard_Media_Record,
		Keyboard_Media_FastForward,
		Keyboard_Media_Rewind,
		Keyboard_Media_NextTrack,
		Keyboard_Media_PreviousTrack,
		Keyboard_Media_Stop,
		Keyboard_Media_Eject,
		Keyboard_Media_Play_Pause,
		Keyboard_Media_Select,
		Keyboard_AC_New,
		Keyboard_AC_Open,
		Keyboard_AC_Close,
		Keyboard_AC_Exit,
		Keyboard_AC_Save,
		Keyboard_AC_Print,
		Keyboard_AC_Properties,
		Keyboard_AC_Search,
		Keyboard_AC_Home,
		Keyboard_AC_Back,
		Keyboard_AC_Forward,
		Keyboard_AC_Stop,
		Keyboard_AC_Refresh,
		Keyboard_AC_Bookmarks,
		Keyboard_SoftLeft,
		Keyboard_SoftRight,
		Keyboard_Call,
		Keyboard_Endcall,
		// Extended Keys
		Keyboard_LeftTab,
		Keyboard_Level5_Shift,
		Keyboard_Multi_Key_Compose,
		Keyboard_LeftMeta,
		Keyboard_RightMeta,
		Keyboard_LeftHyper,
		Keyboard_RightHyper,

		// ----- Touch ----- //
		Touch_Press,

		ButtonId_MAX
	};

	enum class AxisId : uint8_t
	{
		None = 0,

		// ----- Gamepad ----- //
		Gamepad_LeftStick_Horizontal,
		Gamepad_LeftStick_Vertical,
		Gamepad_RightStick_Horizontal,
		Gamepad_RightStick_Vertical,
		Gamepad_LeftTrigger,
		Gamepad_RightTrigger,
		Gamepad_Dpad_Horizontal,
		Gamepad_Dpad_Vertical,

		// ----- Raw Joystick ----- //
		Joystick_Raw_Axis0,
		Joystick_Raw_Axis1,
		Joystick_Raw_Axis2,
		Joystick_Raw_Axis3,
		Joystick_Raw_Axis4,
		Joystick_Raw_Axis5,
		Joystick_Raw_Axis6,
		Joystick_Raw_Axis7,
		Joystick_Raw_Hat0_Horizontal,
		Joystick_Raw_Hat0_Vertical,
		Joystick_Raw_Hat1_Horizontal,
		Joystick_Raw_Hat1_Vertical,
		Joystick_Raw_Hat2_Horizontal,
		Joystick_Raw_Hat2_Vertical,
		Joystick_Raw_Hat3_Horizontal,
		Joystick_Raw_Hat3_Vertical,

		// ----- Mouse ----- //
		Mouse_Horizontal,
		Mouse_Vertical,
		Mouse_Scroll_Horizontal,
		Mouse_Scroll_Vertical,

		// ----- Touch ----- //
		Touch_Horizontal,
		Touch_Vertical,

		AxisId_MAX
	};

	enum class KeyModifiers : uint16_t
	{
		None = 0,
		LeftShift = 1 << 0,
		RightShift = 1 << 1,
		LeftCtrl = 1 << 2,
		RightCtrl = 1 << 3,
		LeftAlt = 1 << 4,
		RightAlt = 1 << 5,
		LeftSuper = 1 << 6,
		RightSuper = 1 << 7,
		NumLock = 1 << 8,
		CapsLock = 1 << 9,
		ScrollLock = 1 << 10,

		Shift = LeftShift | RightShift,
		Ctrl = LeftCtrl | RightCtrl,
		Alt = LeftAlt | RightAlt,
		Super = LeftSuper | RightSuper
	};

	[[nodiscard]] constexpr KeyModifiers operator|(KeyModifiers lhs, KeyModifiers rhs) noexcept
	{
		return static_cast<KeyModifiers>(static_cast<uint16_t>(lhs) | static_cast<uint16_t>(rhs));
	}

	[[nodiscard]] constexpr KeyModifiers operator&(KeyModifiers lhs, KeyModifiers rhs) noexcept
	{
		return static_cast<KeyModifiers>(static_cast<uint16_t>(lhs) & static_cast<uint16_t>(rhs));
	}

	constexpr KeyModifiers& operator|=(KeyModifiers& lhs, KeyModifiers rhs) noexcept
	{
		lhs = lhs | rhs;
		return lhs;
	}

	constexpr KeyModifiers& operator&=(KeyModifiers& lhs, KeyModifiers rhs) noexcept
	{
		lhs = lhs & rhs;
		return lhs;
	}

	[[nodiscard]] constexpr bool HasModifier(KeyModifiers mods, KeyModifiers flag) noexcept
	{
		return (mods & flag) != KeyModifiers::None;
	}

	enum class PointerSource : uint8_t
	{
		Mouse,
		Touch
	};

	struct KeyEvent
	{
		ButtonId key = ButtonId::None;
		ButtonId scancode = ButtonId::None;
		KeyModifiers mods = KeyModifiers::None;
		bool repeat = false;
	};

	struct ScrollEvent
	{
		double x = 0.0;
		double y = 0.0;
		double deltaX = 0.0;
		double deltaY = 0.0;
		int32_t ticksX = 0;
		int32_t ticksY = 0;
		KeyModifiers mods = KeyModifiers::None;
	};

	struct PointerEvent
	{
		uint64_t pointerId = 0;
		double x = 0.0;
		double y = 0.0;
		double deltaX = 0.0;
		double deltaY = 0.0;
		float pressure = 1.0f;
		ButtonId button = ButtonId::None;
		KeyModifiers mods = KeyModifiers::None;
		PointerSource source = PointerSource::Mouse;
		uint8_t clicks = 0;
	};

	struct TextEditingEvent
	{
		std::string_view text;
		int32_t start = -1;
		int32_t length = -1;
	};

	struct DropEvent
	{
		std::string_view data; // File path or text
		std::string_view source; // Source app name if provided
		double x = 0.0; // Logical window coordinates
		double y = 0.0;
	};
}
