#pragma once

#include <cstdint>
#include <string_view>

#include "Delegate.hpp"
#include "Input/InputDefines.hpp"

namespace Gadget
{
	using SimpleDelegateT = Delegate<void(void)>;

	using WindowSizeDelegateT = Delegate<void(int32_t, int32_t)>; // Parameters: New window size (w, h)
	using DisplayScaleDelegateT = Delegate<void(float)>; // Parameter: New display scale factor
	using WindowPosDelegateT = Delegate<void(int32_t, int32_t)>; // Parameters: New window position (x, y)

	using ButtonDelegateT = Delegate<void(ButtonId)>;
	using AxisChangeDelegateT = Delegate<void(AxisId, double)>;
	using KeyEventDelegateT = Delegate<void(const KeyEvent&)>;
	using ScrollEventDelegateT = Delegate<void(const ScrollEvent&)>;
	using PointerEventDelegateT = Delegate<void(const PointerEvent&)>; // Logical window pointer coordinates
	using TextInputDelegateT = Delegate<void(std::string_view)>; // Parameter: UTF-8 text input
	using TextEditingDelegateT = Delegate<void(const TextEditingEvent&)>;
	using DropDelegateT = Delegate<void(const DropEvent&)>;

	struct WindowEventHandler
	{
		// App Events
		SimpleDelegateT OnQuitRequested;

		// Window Events
		WindowSizeDelegateT OnWindowResized;
		WindowSizeDelegateT OnWindowPixelSizeChanged;
		DisplayScaleDelegateT OnWindowDisplayScaleChanged;
		WindowPosDelegateT OnWindowMoved;
		SimpleDelegateT OnFocusGained;
		SimpleDelegateT OnFocusLost;
		SimpleDelegateT OnMouseEnter;
		SimpleDelegateT OnMouseLeave;
		SimpleDelegateT OnMinimized;
		SimpleDelegateT OnMaximized;
		SimpleDelegateT OnRestored;
		SimpleDelegateT OnCloseRequested;

		// Input Events
		ButtonDelegateT OnButtonDown;
		ButtonDelegateT OnButtonUp;
		AxisChangeDelegateT OnAxisChange;
		KeyEventDelegateT OnKeyDown;
		KeyEventDelegateT OnKeyUp;
		ScrollEventDelegateT OnScroll;
		PointerEventDelegateT OnClickDown;
		PointerEventDelegateT OnClickUp;
		PointerEventDelegateT OnClickCancel;
		PointerEventDelegateT OnPointerMoved;
		TextInputDelegateT OnTextInput;
		TextEditingDelegateT OnTextEditing;
		DropDelegateT OnDropBegin;
		DropDelegateT OnDropPosition;
		DropDelegateT OnDropFile;
		DropDelegateT OnDropText;
		DropDelegateT OnDropComplete;
	};
}
