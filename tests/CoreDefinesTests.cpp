#include <catch2/catch_all.hpp>

#include <GCore/CoreDefines.hpp>

using namespace Gadget;

static_assert([]() consteval
{
	return std::ranges::all_of(ErrorCodeStr, [](const char* str) -> bool
	{
		return str != nullptr && !std::string_view(str).empty();
	});
}(), "ErrorCodeStr must define a non-empty string for every ErrorCode");

TEST_CASE("GetErrorCodeString", "[get_error_code_string]")
{
	std::string errorCodeStr = GetErrorCodeString(ErrorCode::OK);
	REQUIRE(errorCodeStr == "OK");

	errorCodeStr = GetErrorCodeString(ErrorCode::InvalidArgs);
	REQUIRE(errorCodeStr == "InvalidArgs");

	errorCodeStr = GetErrorCodeString(ErrorCode::ParseError);
	REQUIRE(errorCodeStr == "ParseError");

	errorCodeStr = GetErrorCodeString(ErrorCode::SDL_Error);
	REQUIRE(errorCodeStr == "SDL_Error");

	errorCodeStr = GetErrorCodeString(ErrorCode::ErrorCode_MAX);
	REQUIRE(errorCodeStr == "UnknownErrorCode");
}
