#include "GCore/Platform/Cursor.hpp"

#include <array>

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_mouse.h>

#include "Assert.hpp"
#include "Logger.hpp"
#include "ThirdParty/SDL_Utils.hpp"

using namespace Gadget;

namespace
{
	class CursorCache
	{
	public:
		using ArrayT = std::array<SDL_Cursor*, static_cast<size_t>(Cursor::SystemCursor::SystemCursor_MAX)>;

		static CursorCache& Get()
		{
			static CursorCache cache{};
			return cache;
		}

		static SDL_Cursor* FindOrAddCursor(Cursor::SystemCursor type)
		{
			auto idx = static_cast<size_t>(type);
			GADGET_BASIC_ASSERT(idx < static_cast<size_t>(Cursor::SystemCursor::SystemCursor_MAX));
			if (idx >= static_cast<size_t>(Cursor::SystemCursor::SystemCursor_MAX))
			{
				idx = static_cast<size_t>(Cursor::SystemCursor::Default); // Fallback to default cursor on invalid input
			}

			auto*& atIdx = Get().internalCache.at(idx);
			if (atIdx == nullptr)
			{
				const auto sdlCursorType = SDL_Utils::SystemCursorToSDLCursor(type);
				atIdx = SDL_CreateSystemCursor(sdlCursorType);
				if (atIdx == nullptr)
				{
					GADGET_LOG_ERROR("Failed to create system cursor of type {}. SDL Error: {}", idx, SDL_GetError());
				}
			}

			return atIdx;
		}

		void Clear()
		{
			const bool videoWasInit = SDL_WasInit(SDL_INIT_VIDEO);
			if (videoWasInit)
			{
				const bool success = SDL_SetCursor(SDL_GetDefaultCursor());
				if (!success)
				{
					GADGET_LOG_ERROR("Failed to reset SDL cursor to default! SDL Error: {}", SDL_GetError());
				}
			}

			for (auto*& cursor : internalCache)
			{
				if (cursor == nullptr)
				{
					continue;
				}

				if (videoWasInit)
				{
					SDL_DestroyCursor(cursor);
				}

				cursor = nullptr;
			}
		}

	private:
		ArrayT internalCache = {};

		CursorCache() = default;
		~CursorCache(){ Clear(); }

		CursorCache(const CursorCache&) = delete;
		CursorCache(CursorCache&&) = delete;
		CursorCache& operator=(const CursorCache&) = delete;
		CursorCache& operator=(CursorCache&&) = delete;
	};
}


ErrorCode Cursor::SetSystemCursor(SystemCursor cursor)
{
	const bool videoWasInit = SDL_WasInit(SDL_INIT_VIDEO);
	if (!videoWasInit)
	{
		GADGET_LOG_ERROR("SDL video must be initialized before setting cursors");
		return ErrorCode::InvalidState;
	}

	auto* cursorPtr = CursorCache::FindOrAddCursor(cursor);
	if (cursorPtr == nullptr)
	{
		return ErrorCode::SDL_Error;
	}

	const bool success = SDL_SetCursor(cursorPtr);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to set cursor! SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}

ErrorCode Cursor::Reset()
{
	const bool videoWasInit = SDL_WasInit(SDL_INIT_VIDEO);
	if (!videoWasInit)
	{
		GADGET_LOG_ERROR("SDL video must be initialized before resetting cursor");
		return ErrorCode::InvalidState;
	}

	const bool success = SDL_SetCursor(SDL_GetDefaultCursor());
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to reset current cursor to default! SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}
	
	return ErrorCode::OK;
}

ErrorCode Cursor::SetVisible(bool visible)
{
	const bool videoWasInit = SDL_WasInit(SDL_INIT_VIDEO);
	if (!videoWasInit)
	{
		GADGET_LOG_ERROR("SDL video must be initialized before setting cursor visibility");
		return ErrorCode::InvalidState; // Setting cursors requires video init
	}

	const bool success = visible ? SDL_ShowCursor() : SDL_HideCursor();
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to set cursor visibility to {}! SDL Error: {}", visible, SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}

bool Cursor::IsVisible()
{
	return SDL_CursorVisible();
}

void Cursor::ClearCache()
{
	CursorCache::Get().Clear();
}
