#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace Gadget
{
	// DO NOT make any assumptions about the underlying type or numeric values of error codes
	// "OK" will always be 0, errors will always be > 0
	// A future stable version of this library may add additional assurances, but for now I make no promises
	enum class ErrorCode : uint8_t
	{
		OK = 0,
		Unknown,

		// Generic Errors
		InvalidState,
		InvalidArgs,
		FileIO,
		ConstructorFailed,
		OutOfMemory,
		ParseError,

		// Platform Errors
		Platform_Win32_Error,
		Platform_Win32_FileIoPermissions,
		Platform_Win32_NoAssociation,

		// SDK Errors
		ThirdParty_Error,
		SDL_Error,

		ErrorCode_MAX // TODO - we may not need this in C++26
	};

	// TODO - Replace this with enum to string reflection in C++26
	constexpr std::array<const char*, static_cast<size_t>(ErrorCode::ErrorCode_MAX)> ErrorCodeStr = {
		"OK",
		"Unknown",

		// Generic Errors
		"InvalidState",
		"InvalidArgs",
		"FileIO",
		"ConstructorFailed",
		"OutOfMemory",
		"ParseError",

		// Platform Errors
		"Platform_Win32_Error",
		"Platform_Win32_FileIoPermissions",
		"Platform_Win32_NoAssociation",

		// SDK Errors
		"ThirdParty_Error",
		"SDL_Error",

		//ErrorCode_MAX
	};

	static_assert([]() consteval
	{
		for (const char* str : ErrorCodeStr)
		{
			if (str == nullptr || std::string_view(str).empty())
			{
				return false;
			}
		}

		return true;
	}(), "ErrorCodeStr must define a non-empty string for every ErrorCode");

	constexpr inline const char* GetErrorCodeString(ErrorCode err)
	{
		if (err < ErrorCode::OK || err >= ErrorCode::ErrorCode_MAX)
		{
			return "UnknownErrorCode";
		}

		return ErrorCodeStr.at(static_cast<size_t>(err));
	}
}
