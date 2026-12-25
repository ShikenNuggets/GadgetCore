#pragma once

#include <GCore/Logger.hpp>
#include <GCore/Window.hpp>

#include <GCore/Graphics/GUI/GuiElement.hpp>
#include <GCore/Input/InputDefines.hpp>

#include "DemoBase.hpp"

namespace GadgetCoreDemos
{
	class Demo4 final : public DemoBase
	{
	public:
		Demo4()
			: DemoBase(Gadget::RenderAPI::SDLRenderer, "Demo4 - GUI")
			, keyDownHandle(window.EventHandler().OnButtonDown.Add([this](Gadget::ButtonId buttonId)
			{
				switch (buttonId)
				{
					case Gadget::ButtonId::Keyboard_F10:
						window.ToggleMaximize();
						break;
					case Gadget::ButtonId::Keyboard_F11:
						window.ToggleFullscreen();
						break;
					default:
						break;
				}
			}))
			, canvasClickHandle(window.EventHandler().OnClickDown.Add([this](Gadget::ButtonId buttonId, double x, double y)
			{
				const auto guiX = x / window.GetSize().x;
				const auto guiY = y / window.GetSize().y;

				canvas.OnClickDown(buttonId, guiX, guiY);
			}))
		{
			button = canvas.EmplaceSubElement(Gadget::GuiAnchor::MiddleCenter, 0.5f, 0.5f, &canvas);
			button->SetOnClickDownCallback([](Gadget::ButtonId, double, double) -> bool
			{
				GADGET_LOG_INFO("Clicked the button!");
				return true;
			});
		}

		SDL_AppResult Iterate() override
		{
			SDL_SetRenderDrawColor(window.GetSDLRenderer(), 25, 25, 25, 0);
			SDL_RenderClear(window.GetSDLRenderer());

			auto buttonBounds = button->CalculatePixelBounds(window.GetSize());

			SDL_SetRenderDrawColorFloat(window.GetSDLRenderer(), 1.0f, 1.0f, 1.0f, 1.0f);
			const SDL_FRect rect{ .x = buttonBounds.x, .y = buttonBounds.y, .w = buttonBounds.width, .h = buttonBounds.height };
			SDL_RenderFillRect(window.GetSDLRenderer(), &rect);

			window.UpdateWindowSurface();
			return ShouldContinue() ? SDL_APP_CONTINUE : SDL_APP_SUCCESS;
		}

	private:
		Gadget::GuiCanvas canvas;
		Gadget::GuiElement* button = nullptr;

		Gadget::DelegateHandle<void(Gadget::ButtonId)> keyDownHandle;
		Gadget::DelegateHandle<void(Gadget::ButtonId, double, double)> canvasClickHandle;
	};
}
