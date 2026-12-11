#include "Assert.hpp"

#include <array>
#include <csignal>
#include <filesystem>
#include <format>

#include <SDL3/SDL.h>

#include "Logger.hpp"

using namespace Gadget;

void Gadget::PopupErrorMessage(const std::string& title, const std::string& message)
{
	#ifdef GADGET_BUILD_DEBUG
		Internal::PopupDebugErrorMessage(title, message);
	#else
		Internal::PopupSimpleErrorMessage(title, message);
	#endif 
}

namespace Gadget
{
	// TODO - Replace this with std::breakpoint in C++26
	static inline void DebugBreak()
	{
		#ifdef _MSC_VER
			__debugbreak();
		#elifdef __clang__
			__builtin_debugtrap();
		#elif defined (__GNUC__) || defined (__GNUG__)
			__builtin_trap();
		#else
			std::raise(SIGTRAP);
		#endif
	}
}

void Gadget::Internal::PopupDebugErrorMessage(const std::string& title, const std::string& message)
{
	std::array<SDL_MessageBoxButtonData, 3> buttons
	{{
		{ .flags = 0, .buttonID = 0, .text = "Ignore" },
		{ .flags = 0, .buttonID = 1, .text = "Break" },
		{ .flags = 0, .buttonID = 2, .text = "Abort" },
	}};

	SDL_MessageBoxData data{};
	data.flags = SDL_MESSAGEBOX_ERROR;
	data.numbuttons = buttons.size();
	data.buttons = buttons.data();
	data.title = title.c_str();
	data.message = message.c_str();

	int buttonId = -1;
	const bool didOpen = SDL_ShowMessageBox(&data, &buttonId);
	if (!didOpen || buttonId < 0 || static_cast<size_t>(buttonId) >= buttons.size())
	{
		GADGET_LOG_ERROR("Failed to open SDL debug message box. SDL Error: {}", SDL_GetError());
		return;
	}

	switch (buttonId)
	{
		case 0:
			return;
		case 1:
			Gadget::DebugBreak();
			break;
		case 2:
			std::quick_exit(-1);
			break;
		default:
			break;
	}
}

void Gadget::Internal::PopupSimpleErrorMessage(const std::string& title, const std::string& message)
{
	const bool didOpen = SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title.c_str(), message.c_str(), nullptr);
	if(!didOpen)
	{
		GADGET_LOG_ERROR("Failed to open SDL simple error message box. SDL Error: {}", SDL_GetError());
	}
}
