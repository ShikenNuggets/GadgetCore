#include "Window.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_video.h>
#include <optional>

#include <SDL3/SDL_events.h>

#include "CoreDefines.hpp"
#include "FatalError.hpp"
#include "Input/InputDefines.hpp"
#include "Logger.hpp"
#include "Math/CoreMath.hpp"
#include "Platform/Cursor.hpp"
#include "ScreenCoordinate.hpp"
#include "ThirdParty/SDL_Utils.hpp"

using namespace Gadget;

static constexpr SDL_InitFlags gInitFlags = SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMEPAD | SDL_INIT_JOYSTICK;

// Known Issue: Resources can leak if an exception is thrown here. Window failing to init is usually fatal anyway
Window::Window(int32_t width_, int32_t height_, RenderAPI renderAPI_, std::string_view name, std::optional<int32_t> x, std::optional<int32_t> y)
	: didInitSDL(SDL_Init(gInitFlags))
	, size(width_, height_)
	, pixelSize(width_, height_)
	, position(x.value_or(SDL_WINDOWPOS_CENTERED), y.value_or(SDL_WINDOWPOS_CENTERED))
	, renderAPI(renderAPI_)
{
	if (!didInitSDL)
	{
		GADGET_FATAL_ERROR("Failed to initialize SDL! SDL Error: {}", SDL_GetError());
	}

	CreateWindowWithProperties(name);

	if (renderAPI == RenderAPI::SDLRenderer)
	{
		sdlRenderer = SDL_CreateRenderer(windowPtr, nullptr);
		if (sdlRenderer == nullptr)
		{
			GADGET_FATAL_ERROR("Failed to create SDL Renderer! SDL Error: {}", SDL_GetError());
		}

		const bool bSuccess = SDL_ShowWindow(windowPtr);
		if (!bSuccess)
		{
			GADGET_FATAL_ERROR("Failed to show window after creating the SDL Renderer! SDL Error: {}", SDL_GetError());
		}
	}
	else if (renderAPI == RenderAPI::SDLGPU)
	{
		gpuDevice = std::make_unique<GpuDevice>(windowPtr);
		isGpuWindowClaimed = SDL_ClaimWindowForGPUDevice(gpuDevice->GetDevice(), windowPtr);
		if (!isGpuWindowClaimed)
		{
			GADGET_FATAL_ERROR("Failed to claim window for GPU device, SDL Error: {}", SDL_GetError());
		}

		const bool bSuccess = SDL_SetGPUSwapchainParameters(gpuDevice->GetDevice(), windowPtr, SDL_GPU_SWAPCHAINCOMPOSITION_SDR_LINEAR, SDL_GPU_PRESENTMODE_VSYNC);
		if (!bSuccess)
		{
			GADGET_LOG_ERROR("Failed to set GPU swapchain parameters, SDL Error: {}", SDL_GetError());
		}

		UpdateGPUDepthTexture();
	}

	SDL_SetJoystickEventsEnabled(true);
	if (!SDL_JoystickEventsEnabled())
	{
		GADGET_LOG_ERROR("Failed to enable joystick events! SDL Error: {}", SDL_GetError());
	}

	SDL_SetGamepadEventsEnabled(true);
	if (!SDL_GamepadEventsEnabled())
	{
		GADGET_LOG_ERROR("Failed to enable gamepad events! SDL Error: {}", SDL_GetError());
	}

	const auto displayId = SDL_GetPrimaryDisplay();
	if (displayId == 0)
	{
		GADGET_LOG_WARNING("Could not get primary display ID! SDL Error: {}", SDL_GetError());
	}
	else
	{
		const auto* displayMode = SDL_GetCurrentDisplayMode(displayId);
		if (displayMode == nullptr)
		{
			GADGET_LOG_WARNING("Could not get primary display mode! SDL Error: {}", SDL_GetError());
		}
		else if (displayMode->refresh_rate != 0.0f)
		{
			refreshRate = displayMode->refresh_rate;
		}
	}

	if (renderAPI == RenderAPI::OpenGL)
	{
		glContext = SDL_GL_CreateContext(windowPtr);
		if (glContext == nullptr)
		{
			GADGET_FATAL_ERROR("Failed to create OpenGL context! SDL Error: {}", SDL_GetError());
		}
	}
}

Window::~Window()
{
	controllers.clear();

	if (gpuDepthTexture != nullptr && gpuDevice != nullptr)
	{
		SDL_ReleaseGPUTexture(gpuDevice->GetDevice(), gpuDepthTexture);
	}

	if (isGpuWindowClaimed && gpuDevice != nullptr)
	{
		SDL_ReleaseWindowFromGPUDevice(gpuDevice->GetDevice(), windowPtr);
		isGpuWindowClaimed = false;
	}

	gpuDevice.reset();

	if (sdlRenderer != nullptr)
	{
		SDL_DestroyRenderer(sdlRenderer);
	}

	if (glContext != nullptr)
	{
		const bool didDestroy = SDL_GL_DestroyContext(glContext);
		if (!didDestroy)
		{
			GADGET_LOG_ERROR("Failed to destroy OpenGL context! SDL Error: {}", SDL_GetError());
		}
	}

	if (windowPtr != nullptr)
	{
		SDL_DestroyWindow(windowPtr);
	}

	if (didInitSDL)
	{
		SDL_QuitSubSystem(gInitFlags);

		// Quit SDL entirely if no other subsystems are active (i.e., no other windows are open)
		if (SDL_WasInit(0) == 0)
		{
			Cursor::ClearCache();
			SDL_Quit();
		}
	}
}

void Window::TrySetProperty(SDL_PropertiesID props, const char* name, const char* value)
{
	const bool success = SDL_SetStringProperty(props, name, value);
	if (!success)
	{
		GADGET_LOG_ERROR("Could not set string property \"{}\" to \"{}\"! SDL Error: {}", name, value, SDL_GetError());
	}
}

void Window::TrySetProperty(SDL_PropertiesID props, const char* name, bool value)
{
	const bool success = SDL_SetBooleanProperty(props, name, value);
	if (!success)
	{
		GADGET_LOG_ERROR("Could not set bool property \"{}\" to {}! SDL Error: {}", name, value, SDL_GetError());
	}
}

void Window::TrySetProperty(SDL_PropertiesID props, const char* name, int64_t value)
{
	const bool success = SDL_SetNumberProperty(props, name, value);
	if (!success)
	{
		GADGET_LOG_ERROR("Could not set number property \"{}\" to {}! SDL Error: {}", name, value, SDL_GetError());
	}
}

void Window::CreateWindowWithProperties(std::string_view name)
{
	const SDL_PropertiesID windowProps = SDL_CreateProperties();
	if (windowProps == 0)
	{
		GADGET_FATAL_ERROR("Failed to create SDL_PropertiesID! SDL Error: {}", SDL_GetError());
	}

	const auto nameStr = std::string(name);
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_TITLE_STRING, nameStr.c_str());
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, false);
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_RESIZABLE_BOOLEAN, true);
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_HIGH_PIXEL_DENSITY_BOOLEAN, true);
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, static_cast<int64_t>(size.x));
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, static_cast<int64_t>(size.y));
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_X_NUMBER, static_cast<int64_t>(position.x));
	TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_Y_NUMBER, static_cast<int64_t>(position.y));

	switch (renderAPI)
	{
		case RenderAPI::DX11: [[fallthrough]];
		case RenderAPI::DX12:
			TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN, true);
			break;
		case RenderAPI::OpenGL:
			TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_OPENGL_BOOLEAN, true);
			break;
		case RenderAPI::Metal:
			TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_METAL_BOOLEAN, true);
			break;
		case RenderAPI::Vulkan:
			TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_VULKAN_BOOLEAN, true);
			break;
		case RenderAPI::SDLRenderer:
			TrySetProperty(windowProps, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN, true);
			break;
		case RenderAPI::None: [[fallthrough]];
		case RenderAPI::SDLGPU:
			break;
		default:
			GADGET_ASSERT(false, "Unhandled RenderAPI in CreateWindowWithProperties (value: {})", static_cast<uint8_t>(renderAPI));
			break;
	}

	windowPtr = SDL_CreateWindowWithProperties(windowProps);
	SDL_DestroyProperties(windowProps);
	if (windowPtr == nullptr)
	{
		GADGET_FATAL_ERROR("Failed to create window! SDL Error: {}", SDL_GetError());
	}

	const bool result = SDL_GetWindowSizeInPixels(windowPtr, &pixelSize.x, &pixelSize.y);
	if (!result)
	{
		GADGET_LOG_ERROR("Failed to get window size in pixels! SDL Error: {}", SDL_GetError());
	}
}

void Window::HandleEvent(const SDL_Event &e)
{
	const auto eventWindowId = SDL_Utils::GetEventWindowID(e);
	if (eventWindowId != 0 && eventWindowId != SDL_GetWindowID(windowPtr))
	{
		return; // Event belongs to a different window
	}

	switch (e.type)
	{
		case SDL_EVENT_QUIT:
			eventHandler.OnQuitRequested.Broadcast();
			break;
		case SDL_EVENT_WINDOW_RESIZED:
			size = ScreenCoordinate(e.window.data1, e.window.data2);
			if (renderAPI == RenderAPI::SDLGPU)
			{
				UpdateGPUDepthTexture();
			}

			eventHandler.OnWindowResized.Broadcast(e.window.data1, e.window.data2);
			break;
		case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
			pixelSize = ScreenCoordinate(e.window.data1, e.window.data2);
			if (renderAPI == RenderAPI::SDLGPU)
			{
				UpdateGPUDepthTexture();
			}

			eventHandler.OnWindowPixelSizeChanged.Broadcast(e.window.data1, e.window.data2);
			break;
		case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
			if (const auto scale = GetDisplayScale())
			{
				eventHandler.OnWindowDisplayScaleChanged.Broadcast(*scale);
			}
			break;
		case SDL_EVENT_WINDOW_MOVED:
			position = ScreenCoordinate(e.window.data1, e.window.data2);
			eventHandler.OnWindowMoved.Broadcast(e.window.data1, e.window.data2);
			break;
		case SDL_EVENT_WINDOW_FOCUS_GAINED:
			eventHandler.OnFocusGained.Broadcast();
			break;
		case SDL_EVENT_WINDOW_FOCUS_LOST:
			eventHandler.OnFocusLost.Broadcast();
			break;
		case SDL_EVENT_WINDOW_MOUSE_ENTER:
			eventHandler.OnMouseEnter.Broadcast();
			break;
		case SDL_EVENT_WINDOW_MOUSE_LEAVE:
			eventHandler.OnMouseLeave.Broadcast();
			break;
		case SDL_EVENT_WINDOW_MINIMIZED:
			eventHandler.OnMinimized.Broadcast();
			break;
		case SDL_EVENT_WINDOW_MAXIMIZED:
			eventHandler.OnMaximized.Broadcast();
			break;
		case SDL_EVENT_WINDOW_RESTORED:
			eventHandler.OnRestored.Broadcast();
			break;
		case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
			eventHandler.OnCloseRequested.Broadcast();
			break;

		// ----- Keyboard ----- //
		case SDL_EVENT_KEY_DOWN:
		{
			const ButtonId key = SDL_Utils::KeycodeToButtonId(e.key.key);
			eventHandler.OnButtonDown.Broadcast(key);
			eventHandler.OnKeyDown.Broadcast(KeyEvent{
				.key = key,
				.scancode = SDL_Utils::ScancodeToButtonId(e.key.scancode),
				.mods = SDL_Utils::KeymodToKeyModifiers(e.key.mod),
				.repeat = e.key.repeat
			});
			break;
		}
		case SDL_EVENT_KEY_UP:
		{
			const ButtonId key = SDL_Utils::KeycodeToButtonId(e.key.key);
			eventHandler.OnButtonUp.Broadcast(key);
			eventHandler.OnKeyUp.Broadcast(KeyEvent{
				.key = key,
				.scancode = SDL_Utils::ScancodeToButtonId(e.key.scancode),
				.mods = SDL_Utils::KeymodToKeyModifiers(e.key.mod),
				.repeat = e.key.repeat
			});
			break;
		}

		// ----- Mouse ----- //
		case SDL_EVENT_MOUSE_MOTION:
			if (e.motion.which == SDL_TOUCH_MOUSEID)
			{
				break;
			}

			if (e.motion.xrel != 0.0f)
			{
				eventHandler.OnAxisChange.Broadcast(AxisId::Mouse_Horizontal, e.motion.xrel);
			}
				
			if (e.motion.yrel != 0.0f)
			{
				eventHandler.OnAxisChange.Broadcast(AxisId::Mouse_Vertical, e.motion.yrel);
			}

			eventHandler.OnPointerMoved.Broadcast(PointerEvent{
				.pointerId = static_cast<uint64_t>(e.motion.which),
				.x = static_cast<double>(e.motion.x),
				.y = static_cast<double>(e.motion.y),
				.deltaX = static_cast<double>(e.motion.xrel),
				.deltaY = static_cast<double>(e.motion.yrel),
				.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState()),
				.source = PointerSource::Mouse
			});

			break;

		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		{
			if (e.button.which == SDL_TOUCH_MOUSEID)
			{
				break;
			}

			const ButtonId button = SDL_Utils::MouseToButtonId(e.button.button);
			eventHandler.OnButtonDown.Broadcast(button);
			eventHandler.OnClickDown.Broadcast(PointerEvent{
				.pointerId = static_cast<uint64_t>(e.button.which),
				.x = static_cast<double>(e.button.x),
				.y = static_cast<double>(e.button.y),
				.button = button,
				.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState()),
				.source = PointerSource::Mouse,
				.clicks = e.button.clicks
			});
			break;
		}
		case SDL_EVENT_MOUSE_BUTTON_UP:
		{
			if (e.button.which == SDL_TOUCH_MOUSEID)
			{
				break;
			}

			const ButtonId button = SDL_Utils::MouseToButtonId(e.button.button);
			eventHandler.OnButtonUp.Broadcast(button);
			eventHandler.OnClickUp.Broadcast(PointerEvent{
				.pointerId = static_cast<uint64_t>(e.button.which),
				.x = static_cast<double>(e.button.x),
				.y = static_cast<double>(e.button.y),
				.button = button,
				.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState()),
				.source = PointerSource::Mouse,
				.clicks = e.button.clicks
			});
			break;
		}
		case SDL_EVENT_MOUSE_WHEEL:
		{
			if (e.wheel.which == SDL_TOUCH_MOUSEID)
			{
				break;
			}

			if (e.wheel.x != 0.0f)
			{
				eventHandler.OnAxisChange.Broadcast(AxisId::Mouse_Scroll_Horizontal, e.wheel.x);

				if (e.wheel.x < 0.0f)
				{
					eventHandler.OnButtonDown.Broadcast(ButtonId::Mouse_Scroll_Left);
					eventHandler.OnButtonUp.Broadcast(ButtonId::Mouse_Scroll_Left);
				}
				else if (e.wheel.x > 0.0f)
				{
					eventHandler.OnButtonDown.Broadcast(ButtonId::Mouse_Scroll_Right);
					eventHandler.OnButtonUp.Broadcast(ButtonId::Mouse_Scroll_Right);
				}
			}

			if (e.wheel.y != 0.0f)
			{
				eventHandler.OnAxisChange.Broadcast(AxisId::Mouse_Scroll_Vertical, e.wheel.y);

				if (e.wheel.y > 0.0f)
				{
					eventHandler.OnButtonDown.Broadcast(ButtonId::Mouse_Scroll_Up);
					eventHandler.OnButtonUp.Broadcast(ButtonId::Mouse_Scroll_Up);
				}
				else if (e.wheel.y < 0.0f)
				{
					eventHandler.OnButtonDown.Broadcast(ButtonId::Mouse_Scroll_Down);
					eventHandler.OnButtonUp.Broadcast(ButtonId::Mouse_Scroll_Down);
				}
			}

			const int32_t flipSign = (e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED) ? -1 : 1;
			eventHandler.OnScroll.Broadcast(ScrollEvent{
				.x = static_cast<double>(e.wheel.mouse_x),
				.y = static_cast<double>(e.wheel.mouse_y),
				.deltaX = SDL_Utils::NormalizeScrollDelta(static_cast<double>(e.wheel.x), e.wheel.direction),
				.deltaY = SDL_Utils::NormalizeScrollDelta(static_cast<double>(e.wheel.y), e.wheel.direction),
				.ticksX = static_cast<int32_t>(e.wheel.integer_x) * flipSign,
				.ticksY = static_cast<int32_t>(e.wheel.integer_y) * flipSign,
				.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState())
			});

			break;
		}
		// SDL_EVENT_GAMEPAD_ADDED and SDL_EVENT_GAMEPAD_REMOVED are intentionally unhandled here
		case SDL_EVENT_GAMEPAD_AXIS_MOTION:
			eventHandler.OnAxisChange.Broadcast(SDL_Utils::GamepadToAxisId(e.gaxis.axis), Math::Dequantize<double>(e.gaxis.value));
			break;
		case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
			eventHandler.OnButtonDown.Broadcast(SDL_Utils::GamepadToButtonId(e.gbutton.button));
			break;
		case SDL_EVENT_GAMEPAD_BUTTON_UP:
			eventHandler.OnButtonUp.Broadcast(SDL_Utils::GamepadToButtonId(e.gbutton.button));
			break;
		case SDL_EVENT_JOYSTICK_ADDED:
			controllers.emplace(e.jdevice.which, e.jdevice.which);
			break;
		case SDL_EVENT_JOYSTICK_REMOVED:
			controllers.erase(e.jdevice.which);
			break;
		case SDL_EVENT_JOYSTICK_AXIS_MOTION:
			eventHandler.OnAxisChange.Broadcast(SDL_Utils::JoystickToAxisId(e.jaxis.axis), Math::Dequantize<double>(e.jaxis.value));
			break;
		case SDL_EVENT_JOYSTICK_HAT_MOTION:
		{
			const bool isLeft = static_cast<bool>(e.jhat.value & SDL_HAT_LEFT);
			const bool isRight = static_cast<bool>(e.jhat.value & SDL_HAT_RIGHT);
			const bool isUp = static_cast<bool>(e.jhat.value & SDL_HAT_UP);
			const bool isDown = static_cast<bool>(e.jhat.value & SDL_HAT_DOWN);

			double hatX = 0.0;
			if (isRight)
			{
				hatX += 1.0;
			}
				
			if (isLeft)
			{
				hatX -= 1.0;
			}

			double hatY = 0.0;
			if (isUp)
			{
				hatY += 1.0;
			}
				
			if (isDown)
			{
				hatY -= 1.0;
			}

			eventHandler.OnAxisChange.Broadcast(SDL_Utils::JoystickHorizontalHatToAxisId(e.jhat.hat), hatX);
			eventHandler.OnAxisChange.Broadcast(SDL_Utils::JoystickVerticalHatToAxisId(e.jhat.hat), hatY);
			break;
		}
		case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
			eventHandler.OnButtonDown.Broadcast(SDL_Utils::JoystickToButtonId(e.jbutton.button));
			break;
		case SDL_EVENT_JOYSTICK_BUTTON_UP:
			eventHandler.OnButtonUp.Broadcast(SDL_Utils::JoystickToButtonId(e.jbutton.button));
			break;
		case SDL_EVENT_FINGER_DOWN:
			eventHandler.OnButtonDown.Broadcast(ButtonId::Touch_Press);
			if (const auto pointerPos = SDL_Utils::TouchToWindowCoordinates(e.tfinger, size, SDL_GetTouchDeviceType(e.tfinger.touchID)))
			{
				eventHandler.OnClickDown.Broadcast(PointerEvent{
					.pointerId = static_cast<uint64_t>(e.tfinger.fingerID),
					.x = pointerPos->x,
					.y = pointerPos->y,
					.pressure = e.tfinger.pressure,
					.button = ButtonId::Touch_Press,
					.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState()),
					.source = PointerSource::Touch,
					.clicks = 1
				});
			}
			break;
		case SDL_EVENT_FINGER_UP:
			eventHandler.OnButtonUp.Broadcast(ButtonId::Touch_Press);
			if (const auto pointerPos = SDL_Utils::TouchToWindowCoordinates(e.tfinger, size, SDL_GetTouchDeviceType(e.tfinger.touchID)))
			{
				eventHandler.OnClickUp.Broadcast(PointerEvent{
					.pointerId = static_cast<uint64_t>(e.tfinger.fingerID),
					.x = pointerPos->x,
					.y = pointerPos->y,
					.pressure = e.tfinger.pressure,
					.button = ButtonId::Touch_Press,
					.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState()),
					.source = PointerSource::Touch,
					.clicks = 1
				});
			}
			break;
		case SDL_EVENT_FINGER_CANCELED:
			eventHandler.OnButtonUp.Broadcast(ButtonId::Touch_Press);
			if (const auto pointerPos = SDL_Utils::TouchToWindowCoordinates(e.tfinger, size, SDL_GetTouchDeviceType(e.tfinger.touchID)))
			{
				eventHandler.OnClickCancel.Broadcast(PointerEvent{
					.pointerId = static_cast<uint64_t>(e.tfinger.fingerID),
					.x = pointerPos->x,
					.y = pointerPos->y,
					.pressure = e.tfinger.pressure,
					.button = ButtonId::Touch_Press,
					.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState()),
					.source = PointerSource::Touch
				});
			}
			break;
		case SDL_EVENT_FINGER_MOTION:
			if (e.tfinger.dx != 0.0f)
			{
				eventHandler.OnAxisChange.Broadcast(AxisId::Touch_Horizontal, e.tfinger.dx);
			}

			if (e.tfinger.dy != 0.0f)
			{
				eventHandler.OnAxisChange.Broadcast(AxisId::Touch_Vertical, e.tfinger.dy);
			}

			if (const auto pointerPos = SDL_Utils::TouchToWindowCoordinates(e.tfinger, size, SDL_GetTouchDeviceType(e.tfinger.touchID)))
			{
				eventHandler.OnPointerMoved.Broadcast(PointerEvent{
					.pointerId = static_cast<uint64_t>(e.tfinger.fingerID),
					.x = pointerPos->x,
					.y = pointerPos->y,
					.deltaX = static_cast<double>(e.tfinger.dx) * static_cast<double>(size.x),
					.deltaY = static_cast<double>(e.tfinger.dy) * static_cast<double>(size.y),
					.pressure = e.tfinger.pressure,
					.mods = SDL_Utils::KeymodToKeyModifiers(SDL_GetModState()),
					.source = PointerSource::Touch
				});
			}

			break;

		// ----- Text ----- //
		case SDL_EVENT_TEXT_INPUT:
			if (e.text.text != nullptr && e.text.text[0] != '\0')
			{
				eventHandler.OnTextInput.Broadcast(std::string_view(e.text.text));
			}
			break;
		case SDL_EVENT_TEXT_EDITING:
			if (e.edit.text != nullptr)
			{
				eventHandler.OnTextEditing.Broadcast(TextEditingEvent{
					.text = e.edit.text,
					.start = e.edit.start,
					.length = e.edit.length
				});
			}
			break;

		// ----- Drop ----- //
		case SDL_EVENT_DROP_FILE:
			if (e.drop.data != nullptr && e.drop.data[0] != '\0')
			{
				eventHandler.OnDropFile.Broadcast(DropEvent{
					.data = std::string_view(e.drop.data),
					.source = e.drop.source != nullptr ? std::string_view(e.drop.source) : std::string_view{},
					.x = static_cast<double>(e.drop.x),
					.y = static_cast<double>(e.drop.y)
				});
			}
			break;
		case SDL_EVENT_DROP_TEXT:
			if (e.drop.data != nullptr && e.drop.data[0] != '\0')
			{
				eventHandler.OnDropText.Broadcast(DropEvent{
					.data = std::string_view(e.drop.data),
					.source = e.drop.source != nullptr ? std::string_view(e.drop.source) : std::string_view{},
					.x = static_cast<double>(e.drop.x),
					.y = static_cast<double>(e.drop.y)
				});
			}
			break;
		case SDL_EVENT_DROP_BEGIN:
			eventHandler.OnDropBegin.Broadcast(DropEvent{
				.source = e.drop.source != nullptr ? std::string_view(e.drop.source) : std::string_view{}
			});
			break;
		case SDL_EVENT_DROP_COMPLETE:
			eventHandler.OnDropComplete.Broadcast(DropEvent{
				.source = e.drop.source != nullptr ? std::string_view(e.drop.source) : std::string_view{},
				.x = static_cast<double>(e.drop.x),
				.y = static_cast<double>(e.drop.y)
			});
			break;
		case SDL_EVENT_DROP_POSITION:
			eventHandler.OnDropPosition.Broadcast(DropEvent{
				.source = e.drop.source != nullptr ? std::string_view(e.drop.source) : std::string_view{},
				.x = static_cast<double>(e.drop.x),
				.y = static_cast<double>(e.drop.y)
			});
			break;
		default:
			break;
	}
}

void Window::HandleEvents()
{
	SDL_Event e{};
	while (SDL_PollEvent(&e))
	{
		HandleEvent(e);

		if (e.type == SDL_EVENT_QUIT)
		{
			break; // No need to process any other events
		}
	}
}

bool Window::WaitAndHandleEvents(int32_t timeoutMs)
{
	SDL_Event e{};
	if (!SDL_WaitEventTimeout(&e, timeoutMs))
	{
		return false;
	}

	HandleEvent(e);
	if (e.type == SDL_EVENT_QUIT)
	{
		return true;
	}

	HandleEvents();
	return true;
}

void Window::UpdateWindowSurface()
{
	switch (renderAPI)
	{
		case RenderAPI::SDLRenderer:
		{
			GADGET_BASIC_ASSERT(sdlRenderer != nullptr);
			const bool success = SDL_RenderPresent(sdlRenderer);
			if (!success)
			{
				GADGET_LOG_ERROR("SDL_RenderPresent failed! SDL Error: {}", SDL_GetError());
			}
			break;
		}
		case RenderAPI::None:
		{
			const bool success = SDL_UpdateWindowSurface(windowPtr);
			if (!success)
			{
				GADGET_LOG_ERROR("SDL_UpdateWindowSurface failed! SDL Error: {}", SDL_GetError());
			}

			break;
		}
		case RenderAPI::OpenGL:
		{
			const bool success = SDL_GL_SwapWindow(windowPtr);
			if (!success)
			{
				GADGET_LOG_ERROR("SDL_GL_SwapWindow failed! SDL Error: {}", SDL_GetError());
			}

			break;
		}
		default:
			break;
	}
}

ScreenCoordinate Window::GetSize() const noexcept
{
	return size;
}

int32_t Window::GetWidth() const noexcept
{
	return size.x;
}

int32_t Window::GetHeight() const noexcept
{
	return size.y;
}

std::optional<float> Window::GetPixelDensity() const
{
	if (windowPtr == nullptr)
	{
		GADGET_LOG_WARNING("Window pointer is null, cannot get pixel density!");
		return {};
	}

	const auto density = SDL_GetWindowPixelDensity(windowPtr);
	if (density <= 0.0f)
	{
		GADGET_LOG_ERROR("Failed to get window pixel density! SDL Error: {}", SDL_GetError());
		return {};
	}

	return density;
}

std::optional<float> Window::GetDisplayScale() const
{
	if (windowPtr == nullptr)
	{
		GADGET_LOG_WARNING("Window pointer is null, cannot get display scale!");
		return {};
	}

	const auto scale = SDL_GetWindowDisplayScale(windowPtr);
	if (scale <= 0.0f)
	{
		GADGET_LOG_ERROR("Failed to get window display scale! SDL Error: {}", SDL_GetError());
		return {};
	}

	return scale;
}

std::optional<float> Window::GetRefreshRate() const noexcept
{
	return refreshRate;
}

WindowSurfaceView Window::GetSurfaceView()
{
	SDL_Surface* surface = SDL_GetWindowSurface(windowPtr);
	if (surface == nullptr)
	{
		GADGET_FATAL_ERROR("Failed to get window surface! SDL Error: {}", SDL_GetError());
	}

	return WindowSurfaceView(surface);
}

void Window::SetSize(int32_t width, int32_t height)
{
	SetSize(ScreenCoordinate(width, height));
}

void Window::SetSize(ScreenCoordinate size_)
{
	if (size_.x <= 0 || size_.y <= 0)
	{
		GADGET_LOG_ERROR("Tried to set window to an invalid size ({}x{})", size_.x, size_.y);
		return;
	}

	bool success = SDL_SetWindowSize(windowPtr, size_.x, size_.y);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to set window size to {}x{}! SDL Error: {}", size_.x, size_.y, SDL_GetError());
		return;
	}

	ScreenCoordinate newSize{ 0, 0 };
	success = SDL_GetWindowSize(windowPtr, &newSize.x, &newSize.y);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to get window size! SDL Error: {}", SDL_GetError());
		return;
	}

	ScreenCoordinate newPixelSize{ 0, 0 };
	success = SDL_GetWindowSizeInPixels(windowPtr, &newPixelSize.x, &newPixelSize.y);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to get window size in pixels! SDL Error: {}", SDL_GetError());
		return;
	}

	size = newSize;
	pixelSize = newPixelSize;
	if (renderAPI == RenderAPI::SDLGPU)
	{
		UpdateGPUDepthTexture();
	}
}

void Window::SetWindowTitle(std::string_view title)
{
	const auto titleStr = std::string(title);
	const bool success = SDL_SetWindowTitle(windowPtr, titleStr.c_str());
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to set window title! SDL Error: {}", SDL_GetError());
	}
}

void Window::Minimize()
{
	const bool success = SDL_MinimizeWindow(windowPtr);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to minimize window! SDL Error: {}", SDL_GetError());
	}
}

void Window::Maximize()
{
	const bool success = SDL_MaximizeWindow(windowPtr);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to maximize window! SDL Error: {}", SDL_GetError());
	}
}

void Window::ToggleMaximize()
{
	if ((SDL_GetWindowFlags(windowPtr) & SDL_WINDOW_MAXIMIZED) != 0)
	{
		Restore();
	}
	else
	{
		Maximize();
	}
}

void Window::Restore()
{
	const bool success = SDL_RestoreWindow(windowPtr);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to restore window! SDL Error: {}", SDL_GetError());
	}
}

void Window::SetFullscreen()
{
	const bool success = SDL_SetWindowFullscreen(windowPtr, true);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to set window fullscreen! SDL Error: {}", SDL_GetError());
	}
}

void Window::SetWindowed()
{
	const bool success = SDL_SetWindowFullscreen(windowPtr, false);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to set window windowed! SDL Error: {}", SDL_GetError());
	}
}

void Window::ToggleFullscreen()
{
	if ((SDL_GetWindowFlags(windowPtr) & SDL_WINDOW_FULLSCREEN) != 0)
	{
		SetWindowed();
	}
	else
	{
		SetFullscreen();
	}
}

ErrorCode Window::StartTextInput()
{
	const bool bSuccess = SDL_StartTextInput(windowPtr);
	if (!bSuccess)
	{
		GADGET_LOG_ERROR("Failed to start text input! SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}

ErrorCode Window::StopTextInput()
{
	const bool bSuccess = SDL_StopTextInput(windowPtr);
	if (!bSuccess)
	{
		GADGET_LOG_ERROR("Failed to stop text input! SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}

bool Window::IsTextInputActive() const
{
	return SDL_TextInputActive(windowPtr);
}

ErrorCode Window::ClearTextComposition() const
{
	const bool bSuccess = SDL_ClearComposition(windowPtr);
	if (!bSuccess)
	{
		GADGET_LOG_ERROR("Failed to clear text composition! SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}

ErrorCode Window::SetTextInputArea(const Rect& area, int32_t cursorOffset)
{
	const auto sdlRect = SDL_Utils::RectToSDLRect(area);
	if (!sdlRect.has_value())
	{
		GADGET_LOG_ERROR("Rect passed to SetTextInputArea couldn't be converted to an SDL_Rect");
		return ErrorCode::InvalidArgs;
	}

	const bool success = SDL_SetTextInputArea(windowPtr, &sdlRect.value(), cursorOffset);
	if (!success)
	{
		GADGET_LOG_ERROR("Could not set text input area. SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}

ErrorCode Window::ClearTextInputArea()
{
	const bool success = SDL_SetTextInputArea(windowPtr, nullptr, 0);
	if (!success)
	{
		GADGET_LOG_ERROR("Could not clear text input area. SDL Error: {}", SDL_GetError());
		return ErrorCode::SDL_Error;
	}

	return ErrorCode::OK;
}

void Window::UpdateGPUDepthTexture()
{
	GADGET_ASSERT(renderAPI == RenderAPI::SDLGPU, "Tried to create GPU depth texture on a window that is not using SDL GPU Render API");
	if (renderAPI != RenderAPI::SDLGPU)
	{
		return;
	}

	GADGET_ASSERT(gpuDevice != nullptr, "Tried to create GPU depth texture with an invalid device");
	if (gpuDevice == nullptr)
	{
		return;
	}

	int pixelWidth{};
	int pixelHeight{};
	const bool bSuccess = SDL_GetWindowSizeInPixels(windowPtr, &pixelWidth, &pixelHeight);
	if(!bSuccess)
	{
		GADGET_LOG_ERROR("Failed to get window size in pixels! SDL Error: {}", SDL_GetError());
		return;
	}

	if (pixelWidth <= 0 || pixelHeight <= 0)
	{
		return; // Minimized window
	}

	if (gpuDepthTexture != nullptr && pixelWidth == gpuDepthTextureSize.x && pixelHeight == gpuDepthTextureSize.y)
	{
		return; // Already the correct size
	}

	if (gpuDepthTexture != nullptr)
	{
		SDL_ReleaseGPUTexture(gpuDevice->GetDevice(), gpuDepthTexture);
		gpuDepthTexture = nullptr;
		gpuDepthTextureSize = ScreenCoordinate{ 0, 0 };
	}

	const SDL_GPUTextureCreateInfo depthTexInfo
	{
		.type = SDL_GPU_TEXTURETYPE_2D,
		.format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT,
		.usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
		.width = static_cast<Uint32>(pixelWidth),
		.height = static_cast<Uint32>(pixelHeight),
		.layer_count_or_depth = 1,
		.num_levels = 1,
		.sample_count = SDL_GPU_SAMPLECOUNT_1,
		.props = 0
	};

	gpuDepthTexture = SDL_CreateGPUTexture(gpuDevice->GetDevice(), &depthTexInfo);
	if (gpuDepthTexture == nullptr)
	{
		GADGET_LOG_ERROR("Failed to create GPU depth texture! SDL Error: {}", SDL_GetError());
		return;
	}

	gpuDepthTextureSize = ScreenCoordinate{ pixelWidth, pixelHeight };
}
