#include <catch2/catch_all.hpp>

#include <GCore/Window.hpp>

using namespace Gadget;
using Catch::Approx;

TEST_CASE("Window::HandleEvents", "[window_handle_events]")
{
	SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
	SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
	
	{
		auto window = Window(800, 600, RenderAPI::None);

		double lastHatX = -99.0;
		double lastHatY = -99.0;
		double lastJoyAxis = -99.0;
		double lastTouchDx = -99.0;
		double lastTouchDy = -99.0;
		double lastPointerX = -99.0;
		double lastPointerY = -99.0;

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

		const auto pointerHandle = window.EventHandler().OnPointerMoved.Add([&](double x, double y)
		{
			lastPointerX = x;
			lastPointerY = y;
		});

		// Attach & open a virtual joystick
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
		window.HandleEvents(); // processes SDL_EVENT_JOYSTICK_ADDED

		// Hat: diagonal -> cardinal -> centered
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

		// Joystick axis min (-32768 -> -1.0)
		REQUIRE(SDL_SetJoystickVirtualAxis(virtualJoy, 0, std::numeric_limits<Sint16>::lowest()));
		window.HandleEvents();
		REQUIRE(lastJoyAxis == -1.0);

		SDL_CloseJoystick(virtualJoy);
		REQUIRE(SDL_DetachVirtualJoystick(joyId));
		window.HandleEvents(); // processes SDL_EVENT_JOYSTICK_REMOVED

		// Touch motion with distinct dx/dy and x/y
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
		REQUIRE(lastPointerX == Approx(0.25));
		REQUIRE(lastPointerY == Approx(0.75));
	}

	SDL_ResetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS);
	SDL_ResetHint(SDL_HINT_VIDEO_DRIVER);
}
