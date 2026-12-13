#pragma once

#include <SDL3/SDL.h>

#include "GpuDevice.hpp"
#include "RawShader.hpp"

namespace Gadget
{
	class GpuShader
	{
	public:
		GpuShader(GpuDevice& gpuDevice, const RawShader& rawShader);
		~GpuShader();

		GpuShader(const GpuShader&) = delete;
		GpuShader(GpuShader&&) = delete;
		GpuShader& operator=(const GpuShader&) = delete;
		GpuShader& operator=(GpuShader&&) = delete;

		[[nodiscard]] SDL_GPUShader* GetShader() const noexcept{ return shader; }

	private:
		GpuDevice& ownerDevice;
		SDL_GPUShader* shader = nullptr;
	};
}
