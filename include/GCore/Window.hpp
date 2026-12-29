#pragma once

#include <chrono>
#include <map>
#include <optional>
#include <string_view>

#include <SDL3/SDL.h>

#include "CoreDefines.hpp"
#include "ScreenCoordinate.hpp"
#include "WindowEventHandler.hpp"
#include "Graphics/WindowSurfaceView.hpp"
#include "Graphics/GPU/GpuDevice.hpp"
#include "Input/InputDeviceHandle.hpp"
#include "Math/Rect.hpp"

namespace Gadget
{
	enum class RenderAPI : uint8_t
	{
		None,
		SDLRenderer,
		SDLGPU,
		OpenGL,
		Metal,
		Vulkan,
		DX11,
		DX12,

		RenderAPI_Max
	};

	class Window
	{
	public:
		Window(int32_t width_, int32_t height_, RenderAPI renderAPI_, std::string_view name = "GadgetCoreWindow", std::optional<int32_t> x = {}, std::optional<int32_t> y = {});
		~Window();

		Window(const Window& other) = delete;
		Window(Window&& other) = delete;
		Window& operator=(const Window& other) = delete;
		Window& operator=(Window&& other) = delete;

		void HandleEvent(const SDL_Event& e);
		void HandleEvents();
		bool WaitAndHandleEvents(int32_t timeoutMs = -1); // Negative (default) blocks indefinitely, 0 doesn't block, > 0 blocks for up to N ms
		void UpdateWindowSurface();

		[[nodiscard]] ScreenCoordinate GetSize() const noexcept;
		[[nodiscard]] int32_t GetWidth() const noexcept;
		[[nodiscard]] int32_t GetHeight() const noexcept;
		[[nodiscard]] ScreenCoordinate GetPixelSize() const noexcept{ return pixelSize; }
		[[nodiscard]] int32_t GetPixelWidth() const noexcept{ return pixelSize.x; }
		[[nodiscard]] int32_t GetPixelHeight() const noexcept{ return pixelSize.y; }
		[[nodiscard]] std::optional<float> GetPixelDensity() const;
		[[nodiscard]] std::optional<float> GetDisplayScale() const;
		[[nodiscard]] RenderAPI GetRenderAPI() const noexcept{ return renderAPI; }
		[[nodiscard]] std::optional<float> GetRefreshRate() const noexcept;
		[[nodiscard]] WindowSurfaceView GetSurfaceView();
		[[nodiscard]] SDL_Window* GetSDLWindowPtr() const noexcept{ return windowPtr; }
		[[nodiscard]] SDL_Renderer* GetSDLRenderer() const noexcept{ return sdlRenderer; }
		[[nodiscard]] GpuDevice* GetGpuDevice() const noexcept{ return gpuDevice.get(); }
		[[nodiscard]] SDL_GPUTexture* GetGpuDepthTexture() const noexcept{ return gpuDepthTexture; }

		void SetSize(int32_t width, int32_t height);
		void SetSize(ScreenCoordinate size_);
		void SetWindowTitle(std::string_view title);

		void Minimize();
		void Maximize();
		void Restore();
		void ToggleMaximize();

		void SetFullscreen();
		void SetWindowed();
		void ToggleFullscreen();

		ErrorCode StartTextInput();
		ErrorCode StopTextInput();
		[[nodiscard]] bool IsTextInputActive() const;
		ErrorCode ClearTextComposition() const;
		ErrorCode SetTextInputArea(const Rect& area, int32_t cursorOffset = 0);
		ErrorCode ClearTextInputArea();

		WindowEventHandler& EventHandler(){ return eventHandler; }

	private:
		bool didInitSDL = false;
		SDL_Window* windowPtr = nullptr;
		ScreenCoordinate size;
		ScreenCoordinate pixelSize;
		ScreenCoordinate position;
		RenderAPI renderAPI = RenderAPI::None;
		std::optional<float> refreshRate;
		WindowEventHandler eventHandler;
		SDL_Renderer* sdlRenderer = nullptr;
		SDL_GLContext glContext = nullptr;
		bool isGpuWindowClaimed = false;
		std::unique_ptr<GpuDevice> gpuDevice;
		SDL_GPUTexture* gpuDepthTexture = nullptr;
		ScreenCoordinate gpuDepthTextureSize = ScreenCoordinate{ 0, 0 };
		std::map<SDL_JoystickID, InputDeviceHandle> controllers;

		static void TrySetProperty(SDL_PropertiesID props, const char* name, const char* value);
		static void TrySetProperty(SDL_PropertiesID props, const char* name, bool value);
		static void TrySetProperty(SDL_PropertiesID props, const char* name, int64_t value);

		void CreateWindowWithProperties(std::string_view name);
		void UpdateGPUDepthTexture();
	};
}
