#include "GCore/Platform/Clipboard.hpp"

#include <SDL3/SDL_clipboard.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_stdinc.h>

#include "Logger.hpp"

using namespace Gadget;

bool Clipboard::HasText()
{
	return SDL_HasClipboardText();
}

std::optional<std::string> Clipboard::GetText()
{
	if (!HasText())
	{
		return {};
	}

	auto* text = SDL_GetClipboardText();
	if (text == nullptr)
	{
		GADGET_LOG_ERROR("Getting clipboard text failed! SDL Error: {}", SDL_GetError());
		return {};
	}

	auto result = std::string(text);
	SDL_free(text);
	return result;
}

ErrorCode Clipboard::SetText(const std::string& text)
{
	const bool success = SDL_SetClipboardText(text.c_str());
	if (!success)
	{
		GADGET_LOG_ERROR("Setting clipboard text failed! SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}
