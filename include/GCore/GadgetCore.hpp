#pragma once

// Core
#include "Assert.hpp"
#include "CoreDefines.hpp"
#include "Delegate.hpp"
#include "FatalError.hpp"
#include "FileSystem.hpp"
#include "Logger.hpp"
#include "Random.hpp"
#include "ScreenCoordinate.hpp"
#include "ThreadPool.hpp"
#include "ThreadSafeQueue.hpp"
#include "Timer.hpp"
#include "Window.hpp"
#include "WindowEventHandler.hpp"

// Data
#include "Data/RingBuffer.hpp"

// Graphics
#include "Graphics/Color.hpp"
#include "Graphics/MeshData.hpp"
#include "Graphics/MeshLoader.hpp"
#include "Graphics/Vertex.hpp"
#include "Graphics/WindowSurfaceView.hpp"

// Graphics / GPU
#include "Graphics/GPU/GpuBuffer.hpp"
#include "Graphics/GPU/GpuCommandBuffer.hpp"
#include "Graphics/GPU/GpuDevice.hpp"
#include "Graphics/GPU/GpuPipeline.hpp"
#include "Graphics/GPU/GpuShader.hpp"
#include "Graphics/GPU/RawShader.hpp"

// Graphics / GUI
#include "Graphics/GUI/GuiElement.hpp"

// Input
#include "Input/InputDefines.hpp"
#include "Input/InputDeviceHandle.hpp"

// Math
#include "Math/CoreMath.hpp"
#include "Math/Euler.hpp"
#include "Math/Math.hpp"
#include "Math/Matrix.hpp"
#include "Math/Prime.hpp"
#include "Math/Quaternion.hpp"
#include "Math/Rect.hpp"
#include "Math/TMat2.hpp"
#include "Math/TMat3.hpp"
#include "Math/TMat4.hpp"
#include "Math/TVec2.hpp"
#include "Math/TVec3.hpp"
#include "Math/TVec4.hpp"
#include "Math/Vector.hpp"

// Parsers
#include "Parsers/JsonParser.hpp"

// Platform
#include "Platform/Clipboard.hpp"
#include "Platform/Cursor.hpp"
#ifdef GADGET_PLATFORM_WINDOWS
	#include "Platform/Windows/Windows_Utils.hpp"
#endif // GADGET_PLATFORM_WINDOWS

// ThirdParty
#include "ThirdParty/SDL_Utils.hpp"

// Utils
#include "Utils/Hash.hpp"
#include "Utils/UDL.hpp"
