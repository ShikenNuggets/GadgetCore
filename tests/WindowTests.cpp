#include <chrono>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <thread>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Logger.hpp>
#include <GCore/Window.hpp>

#include "TestUtils.hpp"

using namespace Gadget;
using Catch::Approx;

namespace
{
	struct ScopedDummyVideoDriver
	{
		ScopedDummyVideoDriver()
		{
			SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
			SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
		}

		~ScopedDummyVideoDriver()
		{
			SDL_ResetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);
			SDL_ResetHint(SDL_HINT_VIDEO_DRIVER);
		}

		ScopedDummyVideoDriver(const ScopedDummyVideoDriver&) = delete;
		ScopedDummyVideoDriver(ScopedDummyVideoDriver&&) = delete;
		ScopedDummyVideoDriver& operator=(const ScopedDummyVideoDriver&) = delete;
		ScopedDummyVideoDriver& operator=(ScopedDummyVideoDriver&&) = delete;
	};
}

TEST_CASE("Window::Window", "[window_constructor]")
{
	const ScopedDummyVideoDriver dummyVideo;

	SECTION("Initializes size, title, position, and null GPU/renderer pointers for RenderAPI::None")
	{
		const Window window(800, 600, RenderAPI::None, "Custom Title", 120, 240);

		REQUIRE(window.GetSDLWindowPtr() != nullptr);
		REQUIRE(window.GetSDLRenderer() == nullptr);
		REQUIRE(window.GetGpuDevice() == nullptr);
		REQUIRE(window.GetGpuDepthTexture() == nullptr);
		REQUIRE(window.GetSize() == ScreenCoordinate(800, 600));
		REQUIRE(window.GetWidth() == 800);
		REQUIRE(window.GetHeight() == 600);
		REQUIRE(window.GetRenderAPI() == RenderAPI::None);

		int32_t pixelW = 0;
		int32_t pixelH = 0;
		REQUIRE(SDL_GetWindowSizeInPixels(window.GetSDLWindowPtr(), &pixelW, &pixelH));
		REQUIRE(window.GetPixelSize() == ScreenCoordinate(pixelW, pixelH));
		REQUIRE(window.GetPixelWidth() == pixelW);
		REQUIRE(window.GetPixelHeight() == pixelH);

		REQUIRE(std::string(SDL_GetWindowTitle(window.GetSDLWindowPtr())) == "Custom Title");

		int32_t posX = 0;
		int32_t posY = 0;
		REQUIRE(SDL_GetWindowPosition(window.GetSDLWindowPtr(), &posX, &posY));
		REQUIRE(posX == 120);
		REQUIRE(posY == 240);
	}

	SECTION("Treats explicit (0, 0) as top-left origin rather than centering")
	{
		const Window window(320, 240, RenderAPI::None, "Origin Window", 0, 0);

		int32_t posX = -1;
		int32_t posY = -1;
		REQUIRE(SDL_GetWindowPosition(window.GetSDLWindowPtr(), &posX, &posY));
		REQUIRE(posX == 0);
		REQUIRE(posY == 0);
	}

	SECTION("Centers omitted axes when position optionals are nullopt")
	{
		SDL_Rect bounds{};
		const Window defaultWindow(320, 240, RenderAPI::None, "Centered Window");
		const SDL_DisplayID displayId = SDL_GetDisplayForWindow(defaultWindow.GetSDLWindowPtr());
		REQUIRE(displayId != 0);
		REQUIRE(SDL_GetDisplayUsableBounds(displayId, &bounds));

		const int32_t expectedCenterX = bounds.x + ((bounds.w - 320) / 2);
		const int32_t expectedCenterY = bounds.y + ((bounds.h - 240) / 2);

		int32_t posX = -1;
		int32_t posY = -1;
		REQUIRE(SDL_GetWindowPosition(defaultWindow.GetSDLWindowPtr(), &posX, &posY));
		REQUIRE(posX == expectedCenterX);
		REQUIRE(posY == expectedCenterY);

		const Window xOnlyWindow(320, 240, RenderAPI::None, "X Only", 120, std::nullopt);
		REQUIRE(SDL_GetWindowPosition(xOnlyWindow.GetSDLWindowPtr(), &posX, &posY));
		REQUIRE(posX == 120);
		REQUIRE(posY == expectedCenterY);

		const Window yOnlyWindow(320, 240, RenderAPI::None, "Y Only", std::nullopt, 90);
		REQUIRE(SDL_GetWindowPosition(yOnlyWindow.GetSDLWindowPtr(), &posX, &posY));
		REQUIRE(posX == expectedCenterX);
		REQUIRE(posY == 90);
	}

	SECTION("Creates an SDL_Renderer for RenderAPI::SDLRenderer")
	{
		const Window window(640, 480, RenderAPI::SDLRenderer, "Renderer Window");

		REQUIRE(window.GetSDLWindowPtr() != nullptr);
		REQUIRE(window.GetSDLRenderer() != nullptr);
		REQUIRE(window.GetGpuDevice() == nullptr);
		REQUIRE(window.GetGpuDepthTexture() == nullptr);
		REQUIRE(window.GetRenderAPI() == RenderAPI::SDLRenderer);
	}
}

TEST_CASE("Window::SetSize", "[window_set_size]")
{
	const ScopedDummyVideoDriver dummyVideo;
	const TestUtils::ScopedLoggerReset loggerReset;

	Window window(800, 600, RenderAPI::None);

	SECTION("Updates stored size and SDL window size for valid dimensions")
	{
		window.SetSize(1024, 768);
		REQUIRE(window.GetSize() == ScreenCoordinate(1024, 768));
		REQUIRE(window.GetWidth() == 1024);
		REQUIRE(window.GetHeight() == 768);

		int32_t sdlW = 0;
		int32_t sdlH = 0;
		REQUIRE(SDL_GetWindowSize(window.GetSDLWindowPtr(), &sdlW, &sdlH));
		REQUIRE(sdlW == 1024);
		REQUIRE(sdlH == 768);

		int32_t pixelW = 0;
		int32_t pixelH = 0;
		REQUIRE(SDL_GetWindowSizeInPixels(window.GetSDLWindowPtr(), &pixelW, &pixelH));
		REQUIRE(window.GetPixelSize() == ScreenCoordinate(pixelW, pixelH));
		REQUIRE(window.GetPixelWidth() == pixelW);
		REQUIRE(window.GetPixelHeight() == pixelH);

		window.SetSize(ScreenCoordinate(640, 480));
		REQUIRE(window.GetSize() == ScreenCoordinate(640, 480));
		REQUIRE(SDL_GetWindowSizeInPixels(window.GetSDLWindowPtr(), &pixelW, &pixelH));
		REQUIRE(window.GetPixelSize() == ScreenCoordinate(pixelW, pixelH));
		REQUIRE(window.GetPixelWidth() == pixelW);
		REQUIRE(window.GetPixelHeight() == pixelH);
	}

	SECTION("Rejects non-positive dimensions without overwriting existing size")
	{
		const TestUtils::ScopedLogCapture capture;
		const ScreenCoordinate initialPixelSize = window.GetPixelSize();

		window.SetSize(0, 500);
		REQUIRE(window.GetSize() == ScreenCoordinate(800, 600));
		REQUIRE(window.GetPixelSize() == initialPixelSize);

		window.SetSize(ScreenCoordinate(500, -1));
		REQUIRE(window.GetSize() == ScreenCoordinate(800, 600));
		REQUIRE(window.GetPixelSize() == initialPixelSize);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(capture.logs.size() == 2);
		REQUIRE(capture.logs.at(0).severity == Logger::Severity::Error);
		REQUIRE(capture.logs.at(1).severity == Logger::Severity::Error);
	#else
		REQUIRE(capture.logs.empty());
	#endif
	}

	SECTION("Keeps stored size in sync with SDL when requested size is clamped")
	{
		REQUIRE(SDL_SetWindowMaximumSize(window.GetSDLWindowPtr(), 900, 700));

		window.SetSize(1200, 900);

		int32_t sdlW = 0;
		int32_t sdlH = 0;
		REQUIRE(SDL_GetWindowSize(window.GetSDLWindowPtr(), &sdlW, &sdlH));
		REQUIRE(sdlW == 900);
		REQUIRE(sdlH == 700);

		int32_t pixelW = 0;
		int32_t pixelH = 0;
		REQUIRE(SDL_GetWindowSizeInPixels(window.GetSDLWindowPtr(), &pixelW, &pixelH));
		REQUIRE(window.GetSize() == ScreenCoordinate(sdlW, sdlH));
		REQUIRE(window.GetPixelSize() == ScreenCoordinate(pixelW, pixelH));
	}
}

TEST_CASE("Window::GetPixelDensity", "[window_get_pixel_density]")
{
	const ScopedDummyVideoDriver dummyVideo;
	const Window window(800, 600, RenderAPI::None);

	const float expectedDensity = SDL_GetWindowPixelDensity(window.GetSDLWindowPtr());
	REQUIRE(expectedDensity > 0.0f);

	const auto density = window.GetPixelDensity();
	REQUIRE(density.has_value());
	REQUIRE(*density == Approx(expectedDensity));
}

TEST_CASE("Window::GetDisplayScale", "[window_get_display_scale]")
{
	const ScopedDummyVideoDriver dummyVideo;
	const Window window(800, 600, RenderAPI::None);

	const float expectedScale = SDL_GetWindowDisplayScale(window.GetSDLWindowPtr());
	REQUIRE(expectedScale > 0.0f);

	const auto scale = window.GetDisplayScale();
	REQUIRE(scale.has_value());
	REQUIRE(*scale == Approx(expectedScale));
}

TEST_CASE("Window::SetWindowTitle", "[window_set_window_title]")
{
	const ScopedDummyVideoDriver dummyVideo;
	Window window(800, 600, RenderAPI::None, "Initial Title");

	window.SetWindowTitle("Updated Title");
	REQUIRE(std::string(SDL_GetWindowTitle(window.GetSDLWindowPtr())) == "Updated Title");

	window.SetWindowTitle("");
	REQUIRE(std::string(SDL_GetWindowTitle(window.GetSDLWindowPtr())).empty());
}

TEST_CASE("Window::GetSurfaceView", "[window_get_surface_view]")
{
	const ScopedDummyVideoDriver dummyVideo;
	Window window(320, 240, RenderAPI::None);

	const auto view = window.GetSurfaceView();
	REQUIRE(view.Width() == 320);
	REQUIRE(view.Height() == 240);
}

TEST_CASE("Window::UpdateWindowSurface", "[window_update_window_surface]")
{
	const ScopedDummyVideoDriver dummyVideo;
	const TestUtils::ScopedLoggerReset loggerReset;

	std::vector<std::string> errors;
	Logger::Init([&](Logger::Severity severity, const std::string& message)
	{
		if (severity >= Logger::Severity::Error)
		{
			errors.push_back(message);
		}
	});

	SECTION("Presents SDLRenderer windows without error")
	{
		Window window(320, 240, RenderAPI::SDLRenderer);
		window.UpdateWindowSurface();
		REQUIRE(errors.empty());
	}

	SECTION("Updates software surface for RenderAPI::None without error")
	{
		Window window(320, 240, RenderAPI::None);
		auto view = window.GetSurfaceView();
		view.Clear(Color::Blue());
		window.UpdateWindowSurface();
		REQUIRE(errors.empty());
	}
}

TEST_CASE("Window::HandleEvents", "[window_handle_events]")
{
	const ScopedDummyVideoDriver dummyVideo;

	Window window(800, 600, RenderAPI::None);

	double lastHatX = -99.0;
	double lastHatY = -99.0;
	double lastJoyAxis = -99.0;
	double lastTouchDx = -99.0;
	double lastTouchDy = -99.0;
	double lastPointerX = -99.0;
	double lastPointerY = -99.0;
	int32_t resizedW = 0;
	int32_t resizedH = 0;
	int32_t movedX = 0;
	int32_t movedY = 0;
	bool quitRequested = false;

	const auto axisHandle = window.EventHandler().OnAxisChange.Add([&](AxisId axis, double value)
	{
		switch (axis)
		{
			case AxisId::Joystick_Raw_Hat0_Horizontal:
				lastHatX = value;
				break;
			case AxisId::Joystick_Raw_Hat0_Vertical:
				lastHatY = value;
				break;
			case AxisId::Joystick_Raw_Axis0:
				lastJoyAxis = value;
				break;
			case AxisId::Touch_Horizontal:
				lastTouchDx = value;
				break;
			case AxisId::Touch_Vertical:
				lastTouchDy = value;
				break;
			default:
				break;
		}
	});

	const auto pointerHandle = window.EventHandler().OnPointerMoved.Add([&](const PointerEvent& event)
	{
		lastPointerX = event.x;
		lastPointerY = event.y;
	});

	const auto resizedHandle = window.EventHandler().OnWindowResized.Add([&](int32_t width, int32_t height)
	{
		resizedW = width;
		resizedH = height;
	});

	const auto movedHandle = window.EventHandler().OnWindowMoved.Add([&](int32_t x, int32_t y)
	{
		movedX = x;
		movedY = y;
	});

	const auto quitHandle = window.EventHandler().OnQuitRequested.Add([&]()
	{
		quitRequested = true;
	});

	SECTION("Dispatches virtual joystick hat and axis events")
	{
		SDL_VirtualJoystickDesc desc{};
		SDL_INIT_INTERFACE(&desc);
		desc.type = SDL_JOYSTICK_TYPE_FLIGHT_STICK;
		desc.naxes = 1;
		desc.nbuttons = 1;
		desc.nhats = 1;
		desc.name = "TestVirtualJoystick";

		const SDL_JoystickID joyId = SDL_AttachVirtualJoystick(&desc);
		REQUIRE(joyId != 0);

		SDL_Joystick* virtualJoy = SDL_OpenJoystick(joyId);
		REQUIRE(virtualJoy != nullptr);
		window.HandleEvents();

		REQUIRE(SDL_SetJoystickVirtualHat(virtualJoy, 0, SDL_HAT_RIGHTUP));
		window.HandleEvents();
		REQUIRE(lastHatX == 1.0);
		REQUIRE(lastHatY == 1.0);

		REQUIRE(SDL_SetJoystickVirtualHat(virtualJoy, 0, SDL_HAT_UP));
		window.HandleEvents();
		REQUIRE(lastHatX == 0.0);
		REQUIRE(lastHatY == 1.0);

		REQUIRE(SDL_SetJoystickVirtualHat(virtualJoy, 0, SDL_HAT_CENTERED));
		window.HandleEvents();
		REQUIRE(lastHatX == 0.0);
		REQUIRE(lastHatY == 0.0);

		REQUIRE(SDL_SetJoystickVirtualAxis(virtualJoy, 0, std::numeric_limits<Sint16>::lowest()));
		window.HandleEvents();
		REQUIRE(lastJoyAxis == -1.0);

		SDL_CloseJoystick(virtualJoy);
		REQUIRE(SDL_DetachVirtualJoystick(joyId));
		window.HandleEvents();
	}

	SECTION("Dispatches touch motion, window resize, window move, and quit events")
	{
		SDL_Event finger{};
		finger.type = SDL_EVENT_FINGER_MOTION;
		finger.tfinger.x = 0.25f;
		finger.tfinger.y = 0.75f;
		finger.tfinger.dx = 0.125f;
		finger.tfinger.dy = -0.375f;
		REQUIRE(SDL_PushEvent(&finger));
		window.HandleEvents();
		REQUIRE(lastTouchDx == Approx(0.125));
		REQUIRE(lastTouchDy == Approx(-0.375));
		REQUIRE(lastPointerX == Approx(200.0));
		REQUIRE(lastPointerY == Approx(450.0));

		SDL_Event resized{};
		resized.type = SDL_EVENT_WINDOW_RESIZED;
		resized.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		resized.window.data1 = 960;
		resized.window.data2 = 540;
		REQUIRE(SDL_PushEvent(&resized));
		window.HandleEvents();
		REQUIRE(window.GetSize() == ScreenCoordinate(960, 540));
		REQUIRE(resizedW == 960);
		REQUIRE(resizedH == 540);

		SDL_Event moved{};
		moved.type = SDL_EVENT_WINDOW_MOVED;
		moved.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		moved.window.data1 = 150;
		moved.window.data2 = 250;
		REQUIRE(SDL_PushEvent(&moved));
		window.HandleEvents();
		REQUIRE(movedX == 150);
		REQUIRE(movedY == 250);

		SDL_Event quit{};
		quit.type = SDL_EVENT_QUIT;
		REQUIRE(SDL_PushEvent(&quit));
		window.HandleEvents();
		REQUIRE(quitRequested);
	}

	SECTION("Stops processing remaining queued events after SDL_EVENT_QUIT")
	{
		SDL_Event quit{};
		quit.type = SDL_EVENT_QUIT;
		REQUIRE(SDL_PushEvent(&quit));

		SDL_Event resizedAfterQuit{};
		resizedAfterQuit.type = SDL_EVENT_WINDOW_RESIZED;
		resizedAfterQuit.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		resizedAfterQuit.window.data1 = 1024;
		resizedAfterQuit.window.data2 = 768;
		REQUIRE(SDL_PushEvent(&resizedAfterQuit));

		window.HandleEvents();
		REQUIRE(quitRequested);
		REQUIRE(resizedW == 0);
		REQUIRE(resizedH == 0);
		REQUIRE(window.GetSize() == ScreenCoordinate(800, 600));

		SDL_FlushEvent(SDL_EVENT_WINDOW_RESIZED);
	}
}

TEST_CASE("Window::WaitAndHandleEvents", "[window_wait_and_handle_events]")
{
	const ScopedDummyVideoDriver dummyVideo;

	Window window(800, 600, RenderAPI::None);
	window.HandleEvents();

	int focusGainedCount = 0;
	int maximizedCount = 0;
	int32_t resizedW = 0;
	int32_t resizedH = 0;
	bool quitRequested = false;

	const auto focusGainedHandle = window.EventHandler().OnFocusGained.Add([&](){ ++focusGainedCount; });
	const auto maximizedHandle = window.EventHandler().OnMaximized.Add([&](){ ++maximizedCount; });
	const auto resizedHandle = window.EventHandler().OnWindowResized.Add([&](int32_t w, int32_t h)
	{
		resizedW = w;
		resizedH = h;
	});
	const auto quitHandle = window.EventHandler().OnQuitRequested.Add([&](){ quitRequested = true; });

	const SDL_WindowID windowId = SDL_GetWindowID(window.GetSDLWindowPtr());

	SECTION("Returns false when no events are queued for zero and positive timeouts")
	{
		REQUIRE_FALSE(window.WaitAndHandleEvents(0));
		REQUIRE_FALSE(window.WaitAndHandleEvents(20));
		REQUIRE(focusGainedCount == 0);
		REQUIRE(maximizedCount == 0);
		REQUIRE(resizedW == 0);
		REQUIRE(resizedH == 0);
		REQUIRE_FALSE(quitRequested);
	}

	SECTION("Handles the waited event and drains remaining queued events")
	{
		SDL_Event focus{};
		focus.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
		focus.window.windowID = windowId;
		REQUIRE(SDL_PushEvent(&focus));

		SDL_Event maximized{};
		maximized.type = SDL_EVENT_WINDOW_MAXIMIZED;
		maximized.window.windowID = windowId;
		REQUIRE(SDL_PushEvent(&maximized));

		SDL_Event resized{};
		resized.type = SDL_EVENT_WINDOW_RESIZED;
		resized.window.windowID = windowId;
		resized.window.data1 = 1024;
		resized.window.data2 = 768;
		REQUIRE(SDL_PushEvent(&resized));

		REQUIRE(window.WaitAndHandleEvents(50));
		REQUIRE(focusGainedCount == 1);
		REQUIRE(maximizedCount == 1);
		REQUIRE(resizedW == 1024);
		REQUIRE(resizedH == 768);
		REQUIRE(window.GetSize() == ScreenCoordinate(1024, 768));
		REQUIRE_FALSE(quitRequested);
	}

	SECTION("Stops processing remaining queued events after SDL_EVENT_QUIT")
	{
		SDL_Event quit{};
		quit.type = SDL_EVENT_QUIT;
		REQUIRE(SDL_PushEvent(&quit));

		SDL_Event resizedAfterQuit{};
		resizedAfterQuit.type = SDL_EVENT_WINDOW_RESIZED;
		resizedAfterQuit.window.windowID = windowId;
		resizedAfterQuit.window.data1 = 1024;
		resizedAfterQuit.window.data2 = 768;
		REQUIRE(SDL_PushEvent(&resizedAfterQuit));

		REQUIRE(window.WaitAndHandleEvents(50));
		REQUIRE(quitRequested);
		REQUIRE(resizedW == 0);
		REQUIRE(resizedH == 0);
		REQUIRE(window.GetSize() == ScreenCoordinate(800, 600));

		SDL_FlushEvent(SDL_EVENT_WINDOW_RESIZED);
	}

	SECTION("Wakes up when an event is pushed from another thread")
	{
		bool pushed = false;
		std::thread pusher([&]()
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(20));

			SDL_Event focus{};
			focus.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
			focus.window.windowID = windowId;
			pushed = SDL_PushEvent(&focus);
		});

		const bool handled = window.WaitAndHandleEvents(1000);
		pusher.join();

		REQUIRE(pushed);
		REQUIRE(handled);
		REQUIRE(focusGainedCount == 1);
	}

	SECTION("Waits for an event when called with default timeout")
	{
		bool pushed = false;
		std::thread pusher([&]()
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(20));

			SDL_Event focus{};
			focus.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
			focus.window.windowID = windowId;
			pushed = SDL_PushEvent(&focus);
		});

		const bool handled = window.WaitAndHandleEvents();
		pusher.join();
		SDL_FlushEvent(SDL_EVENT_WINDOW_FOCUS_GAINED);

		REQUIRE(pushed);
		REQUIRE(handled);
		REQUIRE(focusGainedCount == 1);
	}
}

TEST_CASE("Window::HandleEvent", "[window_handle_event]")
{
	const ScopedDummyVideoDriver dummyVideo;

	Window window(800, 600, RenderAPI::None);

	double lastTouchDx = -99.0;
	double lastTouchDy = -99.0;
	double lastPointerX = -99.0;
	double lastPointerY = -99.0;
	int clickDownCount = 0;
	ButtonId lastClickDownButton = ButtonId::None;
	double lastClickDownX = -99.0;
	double lastClickDownY = -99.0;
	int clickUpCount = 0;
	ButtonId lastClickUpButton = ButtonId::None;
	double lastClickUpX = -99.0;
	double lastClickUpY = -99.0;
	int clickCancelCount = 0;
	ButtonId lastClickCancelButton = ButtonId::None;
	double lastClickCancelX = -99.0;
	double lastClickCancelY = -99.0;
	int32_t resizedW = 0;
	int32_t resizedH = 0;
	int32_t movedX = 0;
	int32_t movedY = 0;
	bool quitRequested = false;

	const auto axisHandle = window.EventHandler().OnAxisChange.Add([&](AxisId axis, double value)
	{
		switch (axis)
		{
			case AxisId::Touch_Horizontal:
				lastTouchDx = value;
				break;
			case AxisId::Touch_Vertical:
				lastTouchDy = value;
				break;
			default:
				break;
		}
	});

	const auto pointerHandle = window.EventHandler().OnPointerMoved.Add([&](const PointerEvent& event)
	{
		lastPointerX = event.x;
		lastPointerY = event.y;
	});

	const auto clickDownHandle = window.EventHandler().OnClickDown.Add([&](const PointerEvent& event)
	{
		++clickDownCount;
		lastClickDownButton = event.button;
		lastClickDownX = event.x;
		lastClickDownY = event.y;
	});

	const auto clickUpHandle = window.EventHandler().OnClickUp.Add([&](const PointerEvent& event)
	{
		++clickUpCount;
		lastClickUpButton = event.button;
		lastClickUpX = event.x;
		lastClickUpY = event.y;
	});

	const auto clickCancelHandle = window.EventHandler().OnClickCancel.Add([&](const PointerEvent& event)
	{
		++clickCancelCount;
		lastClickCancelButton = event.button;
		lastClickCancelX = event.x;
		lastClickCancelY = event.y;
	});

	const auto resizedHandle = window.EventHandler().OnWindowResized.Add([&](int32_t width, int32_t height)
	{
		resizedW = width;
		resizedH = height;
	});

	const auto movedHandle = window.EventHandler().OnWindowMoved.Add([&](int32_t x, int32_t y)
	{
		movedX = x;
		movedY = y;
	});

	const auto quitHandle = window.EventHandler().OnQuitRequested.Add([&]()
	{
		quitRequested = true;
	});

	SECTION("Dispatches a single event directly without polling the queue")
	{
		SDL_Event finger{};
		finger.type = SDL_EVENT_FINGER_MOTION;
		finger.tfinger.x = 0.25f;
		finger.tfinger.y = 0.75f;
		finger.tfinger.dx = 0.125f;
		finger.tfinger.dy = -0.375f;
		window.HandleEvent(finger);
		REQUIRE(lastTouchDx == Approx(0.125));
		REQUIRE(lastTouchDy == Approx(-0.375));
		REQUIRE(lastPointerX == Approx(200.0));
		REQUIRE(lastPointerY == Approx(450.0));

		SDL_Event fingerDown{};
		fingerDown.type = SDL_EVENT_FINGER_DOWN;
		fingerDown.tfinger.x = 0.5f;
		fingerDown.tfinger.y = 0.25f;
		window.HandleEvent(fingerDown);
		REQUIRE(clickDownCount == 1);
		REQUIRE(lastClickDownButton == ButtonId::Touch_Press);
		REQUIRE(lastClickDownX == Approx(400.0));
		REQUIRE(lastClickDownY == Approx(150.0));

		SDL_Event fingerUp{};
		fingerUp.type = SDL_EVENT_FINGER_UP;
		fingerUp.tfinger.x = 0.75f;
		fingerUp.tfinger.y = 0.5f;
		window.HandleEvent(fingerUp);
		REQUIRE(clickUpCount == 1);
		REQUIRE(lastClickUpButton == ButtonId::Touch_Press);
		REQUIRE(lastClickUpX == Approx(600.0));
		REQUIRE(lastClickUpY == Approx(300.0));

		int buttonUpCount = 0;
		ButtonId lastButtonUp = ButtonId::None;
		const auto buttonUpHandle = window.EventHandler().OnButtonUp.Add([&](ButtonId button)
		{
			++buttonUpCount;
			lastButtonUp = button;
		});

		SDL_Event fingerCanceled{};
		fingerCanceled.type = SDL_EVENT_FINGER_CANCELED;
		fingerCanceled.tfinger.x = 0.25f;
		fingerCanceled.tfinger.y = 0.75f;
		window.HandleEvent(fingerCanceled);
		REQUIRE(buttonUpCount == 1);
		REQUIRE(lastButtonUp == ButtonId::Touch_Press);
		REQUIRE(clickCancelCount == 1);
		REQUIRE(lastClickCancelButton == ButtonId::Touch_Press);
		REQUIRE(lastClickCancelX == Approx(200.0));
		REQUIRE(lastClickCancelY == Approx(450.0));
		REQUIRE(clickUpCount == 1);

		SDL_Event resized{};
		resized.type = SDL_EVENT_WINDOW_RESIZED;
		resized.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		resized.window.data1 = 960;
		resized.window.data2 = 540;
		window.HandleEvent(resized);
		REQUIRE(window.GetSize() == ScreenCoordinate(960, 540));
		REQUIRE(resizedW == 960);
		REQUIRE(resizedH == 540);

		window.HandleEvent(fingerDown);
		REQUIRE(clickDownCount == 2);
		REQUIRE(lastClickDownX == Approx(480.0));
		REQUIRE(lastClickDownY == Approx(135.0));

		SDL_Event moved{};
		moved.type = SDL_EVENT_WINDOW_MOVED;
		moved.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		moved.window.data1 = 150;
		moved.window.data2 = 250;
		window.HandleEvent(moved);
		REQUIRE(movedX == 150);
		REQUIRE(movedY == 250);

		SDL_Event quit{};
		quit.type = SDL_EVENT_QUIT;
		window.HandleEvent(quit);
		REQUIRE(quitRequested);
	}

	SECTION("Skips touch pointer and click dispatch when window size is non-positive")
	{
		SDL_Event minimized{};
		minimized.type = SDL_EVENT_WINDOW_RESIZED;
		minimized.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		minimized.window.data1 = 0;
		minimized.window.data2 = 0;
		window.HandleEvent(minimized);

		SDL_Event fingerDown{};
		fingerDown.type = SDL_EVENT_FINGER_DOWN;
		fingerDown.tfinger.x = 0.5f;
		fingerDown.tfinger.y = 0.5f;
		window.HandleEvent(fingerDown);
		REQUIRE(clickDownCount == 0);

		SDL_Event fingerUp{};
		fingerUp.type = SDL_EVENT_FINGER_UP;
		fingerUp.tfinger.x = 0.5f;
		fingerUp.tfinger.y = 0.5f;
		window.HandleEvent(fingerUp);
		REQUIRE(clickUpCount == 0);

		int buttonUpCount = 0;
		ButtonId lastButtonUp = ButtonId::None;
		const auto buttonUpHandle = window.EventHandler().OnButtonUp.Add([&](ButtonId button)
		{
			++buttonUpCount;
			lastButtonUp = button;
		});

		SDL_Event fingerCanceled{};
		fingerCanceled.type = SDL_EVENT_FINGER_CANCELED;
		fingerCanceled.tfinger.x = 0.5f;
		fingerCanceled.tfinger.y = 0.5f;
		window.HandleEvent(fingerCanceled);
		REQUIRE(buttonUpCount == 1);
		REQUIRE(lastButtonUp == ButtonId::Touch_Press);
		REQUIRE(clickCancelCount == 0);

		SDL_Event fingerMotion{};
		fingerMotion.type = SDL_EVENT_FINGER_MOTION;
		fingerMotion.tfinger.x = 0.5f;
		fingerMotion.tfinger.y = 0.5f;
		window.HandleEvent(fingerMotion);
		REQUIRE(lastPointerX == Approx(-99.0));
		REQUIRE(lastPointerY == Approx(-99.0));
	}

	SECTION("Ignores synthetic touch-mouse events while forwarding real mouse events")
	{
		int buttonDownCount = 0;
		int buttonUpCount = 0;
		int mouseAxisCount = 0;
		const auto buttonDownHandle = window.EventHandler().OnButtonDown.Add([&](ButtonId)
		{
			++buttonDownCount;
		});
		const auto buttonUpHandle = window.EventHandler().OnButtonUp.Add([&](ButtonId)
		{
			++buttonUpCount;
		});
		const auto mouseAxisHandle = window.EventHandler().OnAxisChange.Add([&](AxisId axis, double)
		{
			if (axis == AxisId::Mouse_Horizontal || axis == AxisId::Mouse_Vertical || axis == AxisId::Mouse_Scroll_Horizontal || axis == AxisId::Mouse_Scroll_Vertical)
			{
				++mouseAxisCount;
			}
		});

		SDL_Event touchMotion{};
		touchMotion.type = SDL_EVENT_MOUSE_MOTION;
		touchMotion.motion.which = SDL_TOUCH_MOUSEID;
		touchMotion.motion.x = 123.0f;
		touchMotion.motion.y = 456.0f;
		touchMotion.motion.xrel = 5.0f;
		touchMotion.motion.yrel = -3.0f;
		window.HandleEvent(touchMotion);

		SDL_Event touchDown{};
		touchDown.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
		touchDown.button.which = SDL_TOUCH_MOUSEID;
		touchDown.button.button = SDL_BUTTON_LEFT;
		touchDown.button.x = 123.0f;
		touchDown.button.y = 456.0f;
		window.HandleEvent(touchDown);

		SDL_Event touchUp{};
		touchUp.type = SDL_EVENT_MOUSE_BUTTON_UP;
		touchUp.button.which = SDL_TOUCH_MOUSEID;
		touchUp.button.button = SDL_BUTTON_LEFT;
		touchUp.button.x = 123.0f;
		touchUp.button.y = 456.0f;
		window.HandleEvent(touchUp);

		SDL_Event touchWheel{};
		touchWheel.type = SDL_EVENT_MOUSE_WHEEL;
		touchWheel.wheel.which = SDL_TOUCH_MOUSEID;
		touchWheel.wheel.x = 1.0f;
		touchWheel.wheel.y = 1.0f;
		window.HandleEvent(touchWheel);

		REQUIRE(lastPointerX == Approx(-99.0));
		REQUIRE(lastPointerY == Approx(-99.0));
		REQUIRE(clickDownCount == 0);
		REQUIRE(clickUpCount == 0);
		REQUIRE(buttonDownCount == 0);
		REQUIRE(buttonUpCount == 0);
		REQUIRE(mouseAxisCount == 0);

		SDL_Event realDown{};
		realDown.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
		realDown.button.which = 1;
		realDown.button.button = SDL_BUTTON_LEFT;
		realDown.button.x = 100.0f;
		realDown.button.y = 200.0f;
		window.HandleEvent(realDown);

		REQUIRE(clickDownCount == 1);
		REQUIRE(lastClickDownButton == ButtonId::Mouse_Left);
		REQUIRE(lastClickDownX == Approx(100.0));
		REQUIRE(lastClickDownY == Approx(200.0));
		REQUIRE(buttonDownCount == 1);
	}

	SECTION("Dispatches pixel size and display scale change events")
	{
		int pixelSizeChangedCount = 0;
		int32_t newPixelW = 0;
		int32_t newPixelH = 0;
		const auto pixelSizeHandle = window.EventHandler().OnWindowPixelSizeChanged.Add([&](int32_t width, int32_t height)
		{
			++pixelSizeChangedCount;
			newPixelW = width;
			newPixelH = height;
		});

		int displayScaleChangedCount = 0;
		float newDisplayScale = 0.0f;
		const auto displayScaleHandle = window.EventHandler().OnWindowDisplayScaleChanged.Add([&](float scale)
		{
			++displayScaleChangedCount;
			newDisplayScale = scale;
		});

		SDL_Event pixelSizeChanged{};
		pixelSizeChanged.type = SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED;
		pixelSizeChanged.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		pixelSizeChanged.window.data1 = 1920;
		pixelSizeChanged.window.data2 = 1080;
		window.HandleEvent(pixelSizeChanged);

		REQUIRE(pixelSizeChangedCount == 1);
		REQUIRE(newPixelW == 1920);
		REQUIRE(newPixelH == 1080);
		REQUIRE(window.GetPixelSize() == ScreenCoordinate(1920, 1080));
		REQUIRE(window.GetPixelWidth() == 1920);
		REQUIRE(window.GetPixelHeight() == 1080);

		const float expectedScale = SDL_GetWindowDisplayScale(window.GetSDLWindowPtr());
		REQUIRE(expectedScale > 0.0f);

		SDL_Event displayScaleChanged{};
		displayScaleChanged.type = SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED;
		displayScaleChanged.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		window.HandleEvent(displayScaleChanged);

		REQUIRE(displayScaleChangedCount == 1);
		REQUIRE(newDisplayScale == Approx(expectedScale));
	}

	SECTION("Dispatches key, scroll, and pointer event metadata")
	{
		int keyDownCount = 0;
		KeyEvent lastKeyDown{};
		const auto keyDownHandle = window.EventHandler().OnKeyDown.Add([&](const KeyEvent& event)
		{
			++keyDownCount;
			lastKeyDown = event;
		});

		int keyUpCount = 0;
		KeyEvent lastKeyUp{};
		const auto keyUpHandle = window.EventHandler().OnKeyUp.Add([&](const KeyEvent& event)
		{
			++keyUpCount;
			lastKeyUp = event;
		});

		int scrollCount = 0;
		ScrollEvent lastScroll{};
		const auto scrollHandle = window.EventHandler().OnScroll.Add([&](const ScrollEvent& event)
		{
			++scrollCount;
			lastScroll = event;
		});

		PointerEvent lastClickDownEvent{};
		const auto detailClickDownHandle = window.EventHandler().OnClickDown.Add([&](const PointerEvent& event)
		{
			lastClickDownEvent = event;
		});

		PointerEvent lastPointerEvent{};
		const auto detailPointerHandle = window.EventHandler().OnPointerMoved.Add([&](const PointerEvent& event)
		{
			lastPointerEvent = event;
		});

		SDL_Event keyDown{};
		keyDown.type = SDL_EVENT_KEY_DOWN;
		keyDown.key.key = SDLK_Z;
		keyDown.key.scancode = SDL_SCANCODE_Y;
		keyDown.key.mod = static_cast<SDL_Keymod>(SDL_KMOD_LCTRL | SDL_KMOD_LSHIFT);
		keyDown.key.repeat = true;
		window.HandleEvent(keyDown);

		REQUIRE(keyDownCount == 1);
		REQUIRE(lastKeyDown.key == ButtonId::Keyboard_Z);
		REQUIRE(lastKeyDown.scancode == ButtonId::Keyboard_Y);
		REQUIRE(HasModifier(lastKeyDown.mods, KeyModifiers::Ctrl));
		REQUIRE(HasModifier(lastKeyDown.mods, KeyModifiers::Shift));
		REQUIRE(lastKeyDown.repeat);

		SDL_Event keyUp{};
		keyUp.type = SDL_EVENT_KEY_UP;
		keyUp.key.key = SDLK_Z;
		keyUp.key.scancode = SDL_SCANCODE_Y;
		keyUp.key.mod = SDL_KMOD_NONE;
		keyUp.key.repeat = false;
		window.HandleEvent(keyUp);

		REQUIRE(keyUpCount == 1);
		REQUIRE(lastKeyUp.key == ButtonId::Keyboard_Z);
		REQUIRE(lastKeyUp.scancode == ButtonId::Keyboard_Y);
		REQUIRE(lastKeyUp.mods == KeyModifiers::None);
		REQUIRE_FALSE(lastKeyUp.repeat);

		SDL_Event wheel{};
		wheel.type = SDL_EVENT_MOUSE_WHEEL;
		wheel.wheel.which = 1;
		wheel.wheel.mouse_x = 320.0f;
		wheel.wheel.mouse_y = 240.0f;
		wheel.wheel.x = 1.5f;
		wheel.wheel.y = -2.0f;
		wheel.wheel.integer_x = 2;
		wheel.wheel.integer_y = -2;
		wheel.wheel.direction = SDL_MOUSEWHEEL_FLIPPED;
		window.HandleEvent(wheel);

		REQUIRE(scrollCount == 1);
		REQUIRE(lastScroll.x == Approx(320.0));
		REQUIRE(lastScroll.y == Approx(240.0));
		REQUIRE(lastScroll.deltaX == Approx(-1.5));
		REQUIRE(lastScroll.deltaY == Approx(2.0));
		REQUIRE(lastScroll.ticksX == -2);
		REQUIRE(lastScroll.ticksY == 2);

		SDL_Event doubleClick{};
		doubleClick.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
		doubleClick.button.which = 7;
		doubleClick.button.button = SDL_BUTTON_LEFT;
		doubleClick.button.x = 150.0f;
		doubleClick.button.y = 250.0f;
		doubleClick.button.clicks = 2;
		window.HandleEvent(doubleClick);

		REQUIRE(lastClickDownEvent.source == PointerSource::Mouse);
		REQUIRE(lastClickDownEvent.pointerId == 7);
		REQUIRE(lastClickDownEvent.button == ButtonId::Mouse_Left);
		REQUIRE(lastClickDownEvent.x == Approx(150.0));
		REQUIRE(lastClickDownEvent.y == Approx(250.0));
		REQUIRE(lastClickDownEvent.clicks == 2);

		SDL_Event touchMove{};
		touchMove.type = SDL_EVENT_FINGER_MOTION;
		touchMove.tfinger.fingerID = 42;
		touchMove.tfinger.x = 0.5f;
		touchMove.tfinger.y = 0.5f;
		touchMove.tfinger.dx = 0.1f;
		touchMove.tfinger.dy = -0.2f;
		touchMove.tfinger.pressure = 0.75f;
		window.HandleEvent(touchMove);

		REQUIRE(lastPointerEvent.source == PointerSource::Touch);
		REQUIRE(lastPointerEvent.pointerId == 42);
		REQUIRE(lastPointerEvent.button == ButtonId::None);
		REQUIRE(lastPointerEvent.x == Approx(400.0));
		REQUIRE(lastPointerEvent.y == Approx(300.0));
		REQUIRE(lastPointerEvent.deltaX == Approx(80.0));
		REQUIRE(lastPointerEvent.deltaY == Approx(-120.0));
		REQUIRE(lastPointerEvent.pressure == Approx(0.75f));
	}

	SECTION("Scales touch pointer deltas to logical window coordinates after resize")
	{
		PointerEvent lastPointerEvent{};
		const auto detailPointerHandle = window.EventHandler().OnPointerMoved.Add([&](const PointerEvent& event)
		{
			lastPointerEvent = event;
		});

		SDL_Event resized{};
		resized.type = SDL_EVENT_WINDOW_RESIZED;
		resized.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
		resized.window.data1 = 960;
		resized.window.data2 = 540;
		window.HandleEvent(resized);

		SDL_Event touchMove{};
		touchMove.type = SDL_EVENT_FINGER_MOTION;
		touchMove.tfinger.fingerID = 42;
		touchMove.tfinger.x = 0.5f;
		touchMove.tfinger.y = 0.25f;
		touchMove.tfinger.dx = 0.1f;
		touchMove.tfinger.dy = -0.2f;
		touchMove.tfinger.pressure = 0.75f;
		window.HandleEvent(touchMove);

		REQUIRE(lastTouchDx == Approx(0.1));
		REQUIRE(lastTouchDy == Approx(-0.2));
		REQUIRE(lastPointerEvent.source == PointerSource::Touch);
		REQUIRE(lastPointerEvent.x == Approx(480.0));
		REQUIRE(lastPointerEvent.y == Approx(135.0));
		REQUIRE(lastPointerEvent.deltaX == Approx(96.0));
		REQUIRE(lastPointerEvent.deltaY == Approx(-108.0));
	}

	SECTION("Dispatches UTF-8 text input and ignores null or empty strings")
	{
		std::vector<std::string> receivedText;
		const auto textInputHandle = window.EventHandler().OnTextInput.Add([&](std::string_view text)
		{
			receivedText.emplace_back(text);
		});

		SDL_Event nullText{};
		nullText.type = SDL_EVENT_TEXT_INPUT;
		nullText.text.text = nullptr;
		window.HandleEvent(nullText);

		SDL_Event emptyText{};
		emptyText.type = SDL_EVENT_TEXT_INPUT;
		emptyText.text.text = "";
		window.HandleEvent(emptyText);

		REQUIRE(receivedText.empty());

		SDL_Event asciiText{};
		asciiText.type = SDL_EVENT_TEXT_INPUT;
		asciiText.text.text = "hello";
		window.HandleEvent(asciiText);

		SDL_Event utf8Text{};
		utf8Text.type = SDL_EVENT_TEXT_INPUT;
		utf8Text.text.text = "caf\xC3\xA9 \xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E";
		window.HandleEvent(utf8Text);

		REQUIRE(receivedText.size() == 2);
		REQUIRE(receivedText[0] == "hello");
		REQUIRE(receivedText[1] == "caf\xC3\xA9 \xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E");
	}

	SECTION("Dispatches UTF-8 text editing events including empty strings and ignores null")
	{
		struct CapturedEdit
		{
			std::string text;
			int32_t start = 0;
			int32_t length = 0;
		};

		std::vector<CapturedEdit> receivedEdits;
		const auto textEditingHandle = window.EventHandler().OnTextEditing.Add([&](const TextEditingEvent& event)
		{
			receivedEdits.push_back(CapturedEdit{
				.text = std::string(event.text),
				.start = event.start,
				.length = event.length
			});
		});

		SDL_Event nullEdit{};
		nullEdit.type = SDL_EVENT_TEXT_EDITING;
		nullEdit.edit.text = nullptr;
		nullEdit.edit.start = 0;
		nullEdit.edit.length = 0;
		window.HandleEvent(nullEdit);

		REQUIRE(receivedEdits.empty());

		SDL_Event utf8Edit{};
		utf8Edit.type = SDL_EVENT_TEXT_EDITING;
		utf8Edit.edit.text = "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E";
		utf8Edit.edit.start = 1;
		utf8Edit.edit.length = 2;
		window.HandleEvent(utf8Edit);

		SDL_Event sentinelEdit{};
		sentinelEdit.type = SDL_EVENT_TEXT_EDITING;
		sentinelEdit.edit.text = "abc";
		sentinelEdit.edit.start = -1;
		sentinelEdit.edit.length = -1;
		window.HandleEvent(sentinelEdit);

		SDL_Event emptyEdit{};
		emptyEdit.type = SDL_EVENT_TEXT_EDITING;
		emptyEdit.edit.text = "";
		emptyEdit.edit.start = 0;
		emptyEdit.edit.length = 0;
		window.HandleEvent(emptyEdit);

		REQUIRE(receivedEdits.size() == 3);
		REQUIRE(receivedEdits[0].text == "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E");
		REQUIRE(receivedEdits[0].start == 1);
		REQUIRE(receivedEdits[0].length == 2);

		REQUIRE(receivedEdits[1].text == "abc");
		REQUIRE(receivedEdits[1].start == -1);
		REQUIRE(receivedEdits[1].length == -1);

		REQUIRE(receivedEdits[2].text.empty());
		REQUIRE(receivedEdits[2].start == 0);
		REQUIRE(receivedEdits[2].length == 0);
	}

	SECTION("Dispatches drag-and-drop events safely with nullable strings")
	{
		struct CapturedDrop
		{
			std::string data;
			std::string source;
			double x = 0.0;
			double y = 0.0;
		};

		auto capture = [](const DropEvent& event)
		{
			return CapturedDrop{
				.data = std::string(event.data),
				.source = std::string(event.source),
				.x = event.x,
				.y = event.y
			};
		};

		std::vector<CapturedDrop> begins;
		std::vector<CapturedDrop> positions;
		std::vector<CapturedDrop> files;
		std::vector<CapturedDrop> texts;
		std::vector<CapturedDrop> completes;

		const auto beginHandle = window.EventHandler().OnDropBegin.Add([&](const DropEvent& event){ begins.push_back(capture(event)); });
		const auto posHandle = window.EventHandler().OnDropPosition.Add([&](const DropEvent& event){ positions.push_back(capture(event)); });
		const auto fileHandle = window.EventHandler().OnDropFile.Add([&](const DropEvent& event){ files.push_back(capture(event)); });
		const auto textHandle = window.EventHandler().OnDropText.Add([&](const DropEvent& event){ texts.push_back(capture(event)); });
		const auto completeHandle = window.EventHandler().OnDropComplete.Add([&](const DropEvent& event){ completes.push_back(capture(event)); });

		SDL_Event beginEvent{};
		beginEvent.type = SDL_EVENT_DROP_BEGIN;
		beginEvent.drop.source = "Finder";
		beginEvent.drop.x = 999.0f; // Not valid on DROP_BEGIN per SDL3
		beginEvent.drop.y = 888.0f;
		window.HandleEvent(beginEvent);

		SDL_Event posEvent{};
		posEvent.type = SDL_EVENT_DROP_POSITION;
		posEvent.drop.source = nullptr;
		posEvent.drop.x = 120.5f;
		posEvent.drop.y = 240.25f;
		window.HandleEvent(posEvent);

		SDL_Event nullFile{};
		nullFile.type = SDL_EVENT_DROP_FILE;
		nullFile.drop.data = nullptr;
		nullFile.drop.source = nullptr;
		window.HandleEvent(nullFile);

		SDL_Event emptyFile{};
		emptyFile.type = SDL_EVENT_DROP_FILE;
		emptyFile.drop.data = "";
		emptyFile.drop.source = "Explorer";
		window.HandleEvent(emptyFile);

		SDL_Event fileEvent{};
		fileEvent.type = SDL_EVENT_DROP_FILE;
		fileEvent.drop.data = "/tmp/caf\xC3\xA9.png";
		fileEvent.drop.source = nullptr;
		fileEvent.drop.x = 300.0f;
		fileEvent.drop.y = 150.0f;
		window.HandleEvent(fileEvent);

		SDL_Event nullText{};
		nullText.type = SDL_EVENT_DROP_TEXT;
		nullText.drop.data = nullptr;
		window.HandleEvent(nullText);

		SDL_Event textEvent{};
		textEvent.type = SDL_EVENT_DROP_TEXT;
		textEvent.drop.data = "dropped \xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E";
		textEvent.drop.source = "Browser";
		textEvent.drop.x = 400.0f;
		textEvent.drop.y = 200.0f;
		window.HandleEvent(textEvent);

		SDL_Event completeEvent{};
		completeEvent.type = SDL_EVENT_DROP_COMPLETE;
		completeEvent.drop.source = "Browser";
		completeEvent.drop.x = 400.0f;
		completeEvent.drop.y = 200.0f;
		window.HandleEvent(completeEvent);

		REQUIRE(begins.size() == 1);
		REQUIRE(begins[0].data.empty());
		REQUIRE(begins[0].source == "Finder");
		REQUIRE(begins[0].x == Approx(0.0));
		REQUIRE(begins[0].y == Approx(0.0));

		REQUIRE(positions.size() == 1);
		REQUIRE(positions[0].data.empty());
		REQUIRE(positions[0].source.empty());
		REQUIRE(positions[0].x == Approx(120.5));
		REQUIRE(positions[0].y == Approx(240.25));

		REQUIRE(files.size() == 1);
		REQUIRE(files[0].data == "/tmp/caf\xC3\xA9.png");
		REQUIRE(files[0].source.empty());
		REQUIRE(files[0].x == Approx(300.0));
		REQUIRE(files[0].y == Approx(150.0));

		REQUIRE(texts.size() == 1);
		REQUIRE(texts[0].data == "dropped \xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E");
		REQUIRE(texts[0].source == "Browser");
		REQUIRE(texts[0].x == Approx(400.0));
		REQUIRE(texts[0].y == Approx(200.0));

		REQUIRE(completes.size() == 1);
		REQUIRE(completes[0].data.empty());
		REQUIRE(completes[0].source == "Browser");
		REQUIRE(completes[0].x == Approx(400.0));
		REQUIRE(completes[0].y == Approx(200.0));
	}

	SECTION("Dispatches window lifecycle and focus events")
	{
		int focusGainedCount = 0;
		int focusLostCount = 0;
		int mouseEnterCount = 0;
		int mouseLeaveCount = 0;
		int minimizedCount = 0;
		int maximizedCount = 0;
		int restoredCount = 0;
		int closeRequestedCount = 0;

		const auto focusGainedHandle = window.EventHandler().OnFocusGained.Add([&](){ ++focusGainedCount; });
		const auto focusLostHandle = window.EventHandler().OnFocusLost.Add([&](){ ++focusLostCount; });
		const auto mouseEnterHandle = window.EventHandler().OnMouseEnter.Add([&](){ ++mouseEnterCount; });
		const auto mouseLeaveHandle = window.EventHandler().OnMouseLeave.Add([&](){ ++mouseLeaveCount; });
		const auto minimizedHandle = window.EventHandler().OnMinimized.Add([&](){ ++minimizedCount; });
		const auto maximizedHandle = window.EventHandler().OnMaximized.Add([&](){ ++maximizedCount; });
		const auto restoredHandle = window.EventHandler().OnRestored.Add([&](){ ++restoredCount; });
		const auto closeRequestedHandle = window.EventHandler().OnCloseRequested.Add([&](){ ++closeRequestedCount; });

		const auto pushWindowEvent = [&](SDL_EventType type)
		{
			SDL_Event event{};
			event.type = type;
			event.window.windowID = SDL_GetWindowID(window.GetSDLWindowPtr());
			window.HandleEvent(event);
		};

		pushWindowEvent(SDL_EVENT_WINDOW_FOCUS_GAINED);
		pushWindowEvent(SDL_EVENT_WINDOW_FOCUS_LOST);
		pushWindowEvent(SDL_EVENT_WINDOW_MOUSE_ENTER);
		pushWindowEvent(SDL_EVENT_WINDOW_MOUSE_LEAVE);
		pushWindowEvent(SDL_EVENT_WINDOW_MINIMIZED);
		pushWindowEvent(SDL_EVENT_WINDOW_MAXIMIZED);
		pushWindowEvent(SDL_EVENT_WINDOW_RESTORED);
		pushWindowEvent(SDL_EVENT_WINDOW_CLOSE_REQUESTED);

		REQUIRE(focusGainedCount == 1);
		REQUIRE(focusLostCount == 1);
		REQUIRE(mouseEnterCount == 1);
		REQUIRE(mouseLeaveCount == 1);
		REQUIRE(minimizedCount == 1);
		REQUIRE(maximizedCount == 1);
		REQUIRE(restoredCount == 1);
		REQUIRE(closeRequestedCount == 1);
		REQUIRE_FALSE(quitRequested);
	}

	SECTION("Filters events for other windows while allowing matching and global events")
	{
		Window otherWindow(640, 480, RenderAPI::None);
		const SDL_WindowID windowId = SDL_GetWindowID(window.GetSDLWindowPtr());
		const SDL_WindowID otherWindowId = SDL_GetWindowID(otherWindow.GetSDLWindowPtr());

		int windowFocusCount = 0;
		int otherFocusCount = 0;
		int windowKeyCount = 0;
		int otherKeyCount = 0;
		int windowTextCount = 0;
		int otherTextCount = 0;
		int windowDropCount = 0;
		int otherDropCount = 0;
		int windowGamepadCount = 0;

		const auto windowFocusHandle = window.EventHandler().OnFocusGained.Add([&](){ ++windowFocusCount; });
		const auto otherFocusHandle = otherWindow.EventHandler().OnFocusGained.Add([&](){ ++otherFocusCount; });
		const auto windowKeyHandle = window.EventHandler().OnKeyDown.Add([&](const KeyEvent&){ ++windowKeyCount; });
		const auto otherKeyHandle = otherWindow.EventHandler().OnKeyDown.Add([&](const KeyEvent&){ ++otherKeyCount; });
		const auto windowTextHandle = window.EventHandler().OnTextInput.Add([&](std::string_view){ ++windowTextCount; });
		const auto otherTextHandle = otherWindow.EventHandler().OnTextInput.Add([&](std::string_view){ ++otherTextCount; });
		const auto windowDropHandle = window.EventHandler().OnDropFile.Add([&](const DropEvent&){ ++windowDropCount; });
		const auto otherDropHandle = otherWindow.EventHandler().OnDropFile.Add([&](const DropEvent&){ ++otherDropCount; });
		const auto windowGamepadHandle = window.EventHandler().OnButtonDown.Add([&](ButtonId button)
		{
			if (button == ButtonId::Gamepad_Face_Down)
			{
				++windowGamepadCount;
			}
		});

		SDL_Event otherFocus{};
		otherFocus.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
		otherFocus.window.windowID = otherWindowId;
		window.HandleEvent(otherFocus);
		otherWindow.HandleEvent(otherFocus);
		REQUIRE(windowFocusCount == 0);
		REQUIRE(otherFocusCount == 1);

		SDL_Event otherKey{};
		otherKey.type = SDL_EVENT_KEY_DOWN;
		otherKey.key.windowID = otherWindowId;
		otherKey.key.key = SDLK_A;
		otherKey.key.scancode = SDL_SCANCODE_A;
		window.HandleEvent(otherKey);
		otherWindow.HandleEvent(otherKey);
		REQUIRE(windowKeyCount == 0);
		REQUIRE(otherKeyCount == 1);

		SDL_Event otherText{};
		otherText.type = SDL_EVENT_TEXT_INPUT;
		otherText.text.windowID = otherWindowId;
		otherText.text.text = "ignored";
		window.HandleEvent(otherText);
		otherWindow.HandleEvent(otherText);
		REQUIRE(windowTextCount == 0);
		REQUIRE(otherTextCount == 1);

		SDL_Event otherDrop{};
		otherDrop.type = SDL_EVENT_DROP_FILE;
		otherDrop.drop.windowID = otherWindowId;
		otherDrop.drop.data = "/tmp/ignored.txt";
		window.HandleEvent(otherDrop);
		otherWindow.HandleEvent(otherDrop);
		REQUIRE(windowDropCount == 0);
		REQUIRE(otherDropCount == 1);

		SDL_Event matchingFocus{};
		matchingFocus.type = SDL_EVENT_WINDOW_FOCUS_GAINED;
		matchingFocus.window.windowID = windowId;
		window.HandleEvent(matchingFocus);
		REQUIRE(windowFocusCount == 1);

		SDL_Event unsetWindowKey{};
		unsetWindowKey.type = SDL_EVENT_KEY_DOWN;
		unsetWindowKey.key.windowID = 0;
		unsetWindowKey.key.key = SDLK_B;
		unsetWindowKey.key.scancode = SDL_SCANCODE_B;
		window.HandleEvent(unsetWindowKey);
		REQUIRE(windowKeyCount == 1);

		SDL_Event gamepadEvent{};
		gamepadEvent.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
		gamepadEvent.gbutton.button = SDL_GAMEPAD_BUTTON_SOUTH;
		window.HandleEvent(gamepadEvent);
		REQUIRE(windowGamepadCount == 1);

		SDL_Event quitEvent{};
		quitEvent.type = SDL_EVENT_QUIT;
		window.HandleEvent(quitEvent);
		REQUIRE(quitRequested);
	}
}

TEST_CASE("Window::TextInput", "[window_text_input]")
{
	const ScopedDummyVideoDriver dummyVideo;
	const TestUtils::ScopedLoggerReset loggerReset;

	Window window(800, 600, RenderAPI::None);
	const TestUtils::ScopedLogCapture capture;

	SECTION("Starts inactive and toggles active state idempotently")
	{
		REQUIRE_FALSE(window.IsTextInputActive());

		REQUIRE(window.StartTextInput() == ErrorCode::OK);
		REQUIRE(window.IsTextInputActive());

		REQUIRE(window.StartTextInput() == ErrorCode::OK);
		REQUIRE(window.IsTextInputActive());

		REQUIRE(window.StopTextInput() == ErrorCode::OK);
		REQUIRE_FALSE(window.IsTextInputActive());

		REQUIRE(window.StopTextInput() == ErrorCode::OK);
		REQUIRE_FALSE(window.IsTextInputActive());

		REQUIRE(capture.logs.empty());
	}

	SECTION("ClearTextComposition succeeds without changing active state")
	{
		REQUIRE(window.ClearTextComposition() == ErrorCode::OK);
		REQUIRE_FALSE(window.IsTextInputActive());

		REQUIRE(window.StartTextInput() == ErrorCode::OK);
		REQUIRE(window.ClearTextComposition() == ErrorCode::OK);
		REQUIRE(window.IsTextInputActive());

		REQUIRE(window.StopTextInput() == ErrorCode::OK);
		REQUIRE(capture.logs.empty());
	}

	SECTION("SetTextInputArea and ClearTextInputArea update SDL text input area")
	{
		const Rect area(Math::GFloat{ 100 }, Math::GFloat{ 200 }, Math::GFloat{ 400 }, Math::GFloat{ 230 });
		REQUIRE(window.SetTextInputArea(area, 42) == ErrorCode::OK);

		SDL_Rect actualRect{};
		int actualCursor = -1;
		REQUIRE(SDL_GetTextInputArea(window.GetSDLWindowPtr(), &actualRect, &actualCursor));
		REQUIRE(actualRect.x == 100);
		REQUIRE(actualRect.y == 200);
		REQUIRE(actualRect.w == 300);
		REQUIRE(actualRect.h == 30);
		REQUIRE(actualCursor == 42);
		REQUIRE(capture.logs.empty());

		REQUIRE(window.ClearTextInputArea() == ErrorCode::OK);
		REQUIRE(SDL_GetTextInputArea(window.GetSDLWindowPtr(), &actualRect, &actualCursor));
		REQUIRE(actualRect.x == 0);
		REQUIRE(actualRect.y == 0);
		REQUIRE(actualRect.w == 0);
		REQUIRE(actualRect.h == 0);
		REQUIRE(actualCursor == 0);
		REQUIRE(capture.logs.empty());
	}

	SECTION("SetTextInputArea rejects invalid rects without overwriting existing area")
	{
		const Rect validArea(Math::GFloat{ 50 }, Math::GFloat{ 60 }, Math::GFloat{ 250 }, Math::GFloat{ 90 });
		REQUIRE(window.SetTextInputArea(validArea, 15) == ErrorCode::OK);

		const Rect invertedArea(Math::GFloat{ 200 }, Math::GFloat{ 60 }, Math::GFloat{ 100 }, Math::GFloat{ 90 });
		REQUIRE(window.SetTextInputArea(invertedArea, 5) == ErrorCode::InvalidArgs);

		const Rect defaultArea;
		REQUIRE(window.SetTextInputArea(defaultArea, 0) == ErrorCode::InvalidArgs);

		SDL_Rect actualRect{};
		int actualCursor = -1;
		REQUIRE(SDL_GetTextInputArea(window.GetSDLWindowPtr(), &actualRect, &actualCursor));
		REQUIRE(actualRect.x == 50);
		REQUIRE(actualRect.y == 60);
		REQUIRE(actualRect.w == 200);
		REQUIRE(actualRect.h == 30);
		REQUIRE(actualCursor == 15);

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(capture.logs.size() == 2);
		REQUIRE(capture.logs.at(0).severity == Logger::Severity::Error);
		REQUIRE(capture.logs.at(1).severity == Logger::Severity::Error);
	#else
		REQUIRE(capture.logs.empty());
	#endif
	}
}
