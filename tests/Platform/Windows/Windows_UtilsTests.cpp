#include <catch2/catch_all.hpp>

#include <GCore/Platform/Windows/Windows_Utils.hpp>

#ifdef GADGET_PLATFORM_WINDOWS

#include <SDL3/SDL.h>

#include <GCore/Window.hpp>

using namespace Gadget;

TEST_CASE("Windows_Utils::GetWindowHandle", "[windows_utils_get_window_handle]")
{
	const Window window(320, 240, RenderAPI::None, "WindowsUtilsTest");
	const HWND handle = Windows_Utils::GetWindowHandle(window);

	const SDL_PropertiesID props = SDL_GetWindowProperties(window.GetSDLWindowPtr());
	void* expectedProp = SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);

	REQUIRE(handle != nullptr);
	REQUIRE(handle == reinterpret_cast<HWND>(expectedProp)); // NOLINT(cppcoreguidelines-pro-type-reinterpret-cast)
}

#endif // GADGET_PLATFORM_WINDOWS
