#pragma once

#include <cstdint>

#include "Delegate.hpp"
#include "Input/InputDefines.hpp"

namespace Gadget
{
	using QuitDelegateT = Delegate<void(void)>;

	using WindowSizeDelegateT = Delegate<void(int32_t, int32_t)>; // Parameters: New window size (w, h)
	using DisplayScaleDelegateT = Delegate<void(float)>; // Parameter: New display scale factor
	using WindowPosDelegateT = Delegate<void(int32_t, int32_t)>; // Parameters: New window position (x, y)

	using ButtonDelegateT = Delegate<void(ButtonId)>;
	using AxisChangeDelegateT = Delegate<void(AxisId, double)>;
	using KeyEventDelegateT = Delegate<void(const KeyEvent&)>;
	using ScrollEventDelegateT = Delegate<void(const ScrollEvent&)>;
	using PointerEventDelegateT = Delegate<void(const PointerEvent&)>; // Logical window pointer coordinates

	struct WindowEventHandler
	{
		// App Events
		QuitDelegateT OnQuitRequested;

		// Window Events
		WindowSizeDelegateT OnWindowResized;
		WindowSizeDelegateT OnWindowPixelSizeChanged;
		DisplayScaleDelegateT OnWindowDisplayScaleChanged;
		WindowPosDelegateT OnWindowMoved;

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
	};
}
