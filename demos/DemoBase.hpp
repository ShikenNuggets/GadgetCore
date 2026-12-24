#pragma once

#include <SDL3/SDL.h>

namespace GadgetCoreDemos
{
	class DemoBase
	{
	public:
		DemoBase() = default;
		virtual ~DemoBase() = default;

		DemoBase(const DemoBase&) = delete;
		DemoBase(DemoBase&&) = delete;
		DemoBase& operator=(const DemoBase&) = delete;
		DemoBase& operator=(DemoBase&&) = delete;

		virtual SDL_AppResult OnEvent(const SDL_Event& event) = 0;
		virtual SDL_AppResult Iterate() = 0;
	};
}
