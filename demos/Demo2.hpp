#pragma once

#include <cinttypes>
#include <optional>

#include <GCore/Logger.hpp>
#include <GCore/Timer.hpp>
#include <GCore/Window.hpp>

#include "DemoBase.hpp"

namespace GadgetCoreDemos
{
	class Demo2 final : public DemoBase
	{
	public:
		Demo2()
			: DemoBase(Gadget::RenderAPI::SDLRenderer, "GadgetCore Breakout Demo")
			, keyDownHandle(window.EventHandler().OnButtonDown.Add([this](Gadget::ButtonId buttonId)
			{
				switch (buttonId)
				{
					case Gadget::ButtonId::Keyboard_A: [[fallthrough]];
					case Gadget::ButtonId::Keyboard_Left:
						leftInput = true;
						break;
					case Gadget::ButtonId::Keyboard_D: [[fallthrough]];
					case Gadget::ButtonId::Keyboard_Right:
						rightInput = true;
						break;
					default:
						break;
				}
			}))
			, keyUpDelegate(window.EventHandler().OnButtonUp.Add([this](Gadget::ButtonId id)
			{
				switch (id)
				{
					case Gadget::ButtonId::Keyboard_A: [[fallthrough]];
					case Gadget::ButtonId::Keyboard_Left:
						leftInput = false;
						break;
					case Gadget::ButtonId::Keyboard_D: [[fallthrough]];
					case Gadget::ButtonId::Keyboard_Right:
						rightInput = false;
						break;
					default:
						break;
				}
			}))
			, axisDelegate(window.EventHandler().OnAxisChange.Add([this](Gadget::AxisId axis, double value)
			{
				if (Gadget::Math::Abs(value) < 0.1) // Deadzone
				{
					value = 0.0;
				}

				switch (axis)
				{
					case Gadget::AxisId::Gamepad_LeftStick_Horizontal:
						moveAxis = static_cast<float>(value);
						break;
					case Gadget::AxisId::Mouse_Horizontal:
						lastClickX = static_cast<float>(value);
						break;
					default:
						break;
				}
			}))
			, clickDownDelegate(window.EventHandler().OnClickDown.Add([this](const Gadget::PointerEvent& event)
			{
				isClicking = true;
				lastClickX = static_cast<float>(event.x);
			}))
			, clickUpDelegate(window.EventHandler().OnClickUp.Add([this](const Gadget::PointerEvent&)
			{
				isClicking = false;
			}))
			, pointerMovedDelegate(window.EventHandler().OnPointerMoved.Add([this](const Gadget::PointerEvent& event)
			{
				if (isClicking)
				{
					lastClickX = static_cast<float>(event.x);
				}
			}))
		{
			SDL_SetRenderVSync(window.GetSDLRenderer(), SDL_RENDERER_VSYNC_ADAPTIVE);
			SDL_SetRenderLogicalPresentation(window.GetSDLRenderer(), 800, 600, SDL_LOGICAL_PRESENTATION_LETTERBOX);
		}

		SDL_AppResult Iterate() override
		{
			timer.Update();
			const double deltaTime = timer.DeltaSeconds();

			numFrames++;
			accumulatedTime += deltaTime;
			if (accumulatedTime > 1.0)
			{
				cachedFramerate = static_cast<int64_t>(static_cast<double>(numFrames) / accumulatedTime);
				accumulatedTime -= 1.0;
				numFrames = 0;
			}

			SDL_SetRenderDrawColor(window.GetSDLRenderer(), 15, 15, 15, 0);
			SDL_RenderClear(window.GetSDLRenderer());

			auto moveVal = moveAxis;
			if (isClicking)
			{
				if (lastClickX > xPos + (playerW / 2.0f))
				{
					moveVal += 1.0f;
				}
				else if (lastClickX < xPos + (playerW / 2.0f))
				{
					moveVal -= 1.0f;
				}
			}

			if (leftInput)
			{
				moveVal -= 1.0f;
			}

			if (rightInput)
			{
				moveVal += 1.0f;
			}

			moveVal = Gadget::Math::Clamp(-1.0f, 1.0f, moveVal);
			xPos = Gadget::Math::Clamp(0.0f, 650.0f, xPos + (moveVal * moveSpeed * static_cast<float>(deltaTime)));

			SDL_SetRenderDrawColorFloat(window.GetSDLRenderer(), 1.0f, 1.0f, 1.0f, 1.0f);
			const SDL_FRect rect{ .x = xPos, .y = playerY, .w = playerW, .h = playerH };
			SDL_RenderFillRect(window.GetSDLRenderer(), &rect);

			if (cachedFramerate.has_value())
			{
				SDL_RenderDebugTextFormat(window.GetSDLRenderer(), 10, 10, "FPS: %" PRId64, cachedFramerate.value());
			}

			window.UpdateWindowSurface();
			return ShouldContinue() ? SDL_APP_CONTINUE : SDL_APP_SUCCESS;
		}

	private:
		static constexpr auto moveSpeed = 250.0f;
		static constexpr auto playerY = 500.0f;
		static constexpr auto playerW = 150.0f;
		static constexpr auto playerH = 25.0f;

		bool leftInput = false;
		bool rightInput = false;
		float moveAxis = 0.0f;

		float xPos = 325.0f;
		bool isClicking = false;
		float lastClickX = xPos;

		Gadget::DelegateHandle<void(Gadget::ButtonId)> keyDownHandle;
		Gadget::DelegateHandle<void(Gadget::ButtonId)> keyUpDelegate;
		Gadget::DelegateHandle<void(Gadget::AxisId, double)> axisDelegate;
		Gadget::DelegateHandle<void(const Gadget::PointerEvent&)> clickDownDelegate;
		Gadget::DelegateHandle<void(const Gadget::PointerEvent&)> clickUpDelegate;
		Gadget::DelegateHandle<void(const Gadget::PointerEvent&)> pointerMovedDelegate;

		Gadget::Timer timer;
		int64_t numFrames = 0;
		double accumulatedTime = 0.0;
		std::optional<int64_t> cachedFramerate;
	};
}
