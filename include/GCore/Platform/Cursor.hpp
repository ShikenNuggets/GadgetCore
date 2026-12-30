#pragma once

#include <cstdint>

#include "GCore/CoreDefines.hpp"

namespace Gadget::Cursor
{
	enum class SystemCursor : uint8_t
	{
		Default,
		Text,
		Wait,
		Crosshair,
		Progress,
		ResizeNWSE,
		ResizeNESW,
		ResizeEW,
		ResizeNS,
		Move,
		NotAllowed,
		Pointer,
		ResizeNW,
		ResizeN,
		ResizeNE,
		ResizeE,
		ResizeSE,
		ResizeS,
		ResizeSW,
		ResizeW,

		SystemCursor_MAX
	};

	ErrorCode SetSystemCursor(SystemCursor cursor);
	ErrorCode Reset();
	ErrorCode SetVisible(bool visible);
	[[nodiscard]] bool IsVisible();
	void ClearCache();
}
