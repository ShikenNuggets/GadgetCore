#pragma once

#include <SDL3/SDL.h>

#include <GCore/Logger.hpp>
#include <GCore/Window.hpp>

namespace GadgetCoreDemos
{
	class DemoBase
	{
	public:
		DemoBase(Gadget::RenderAPI api, std::string_view title)
			: window(800, 600, api, title)
			, quitHandle(window.EventHandler().OnQuitRequested.Add([this]()
			{
				GADGET_LOG_INFO("Application exit requested by window");
				shouldContinue = false;
			}))
			, keyDownHandle(window.EventHandler().OnButtonDown.Add([this](Gadget::ButtonId buttonId)
			{
				//GADGET_LOG_INFO("Button pressed - button ID: {}", static_cast<uint16_t>(buttonId));

				switch (buttonId)
				{
					case Gadget::ButtonId::Keyboard_Escape: [[fallthrough]];
					case Gadget::ButtonId::Gamepad_Start: [[fallthrough]];
					case Gadget::ButtonId::Gamepad_Select:
						GADGET_LOG_INFO("Exit requested via keyboard or gamepad button");
						shouldContinue = false;
						break;
					default:
						break;
				}
			}))
		{
		}

		virtual ~DemoBase() = default;

		DemoBase(const DemoBase&) = delete;
		DemoBase(DemoBase&&) = delete;
		DemoBase& operator=(const DemoBase&) = delete;
		DemoBase& operator=(DemoBase&&) = delete;

		virtual SDL_AppResult OnEvent(const SDL_Event& event)
		{
			window.HandleEvent(event);
			return ShouldContinue() ? SDL_APP_CONTINUE: SDL_APP_SUCCESS;
		}

		virtual SDL_AppResult Iterate() = 0;

		[[nodiscard]] bool ShouldContinue() const noexcept{ return shouldContinue; }

	protected:
		Gadget::Window window;		

	private:
		bool shouldContinue = true;
		Gadget::DelegateHandle<void(void)> quitHandle;
		Gadget::DelegateHandle<void(Gadget::ButtonId)> keyDownHandle;
	};
}
