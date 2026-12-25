#pragma once

#include <GCore/Logger.hpp>
#include <GCore/Window.hpp>

#include "DemoBase.hpp"

namespace GadgetCoreDemos
{
	class Demo1 : public DemoBase
	{
	public:
		Demo1() : DemoBase(Gadget::RenderAPI::SDLRenderer, "Demo1")
		{
		}

		virtual SDL_AppResult OnEvent(const SDL_Event& event) override
		{
			window.HandleEvent(event);
			return ShouldContinue() ? SDL_APP_CONTINUE: SDL_APP_SUCCESS;
		}

		virtual SDL_AppResult Iterate() override
		{
			SDL_SetRenderDrawColor(window.GetSDLRenderer(), 25, 25, 25, 0);
			SDL_RenderClear(window.GetSDLRenderer());

			SDL_SetRenderDrawColorFloat(window.GetSDLRenderer(), 1.0f, 1.0f, 1.0f, 1.0f);
			SDL_SetRenderScale(window.GetSDLRenderer(), 2.0f, 2.0f);
			SDL_RenderDebugText(window.GetSDLRenderer(), 10, 10, "Hello, World!");

			window.UpdateWindowSurface();
			return ShouldContinue() ? SDL_APP_CONTINUE: SDL_APP_SUCCESS;
		}
	};
}
