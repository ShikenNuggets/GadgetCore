#pragma once

#include <cstddef>
#include <span>

#include <SDL3/SDL.h>

#include "RawShader.hpp"

namespace Gadget
{
	class GpuDevice
	{
	public:
		explicit GpuDevice(SDL_Window* window);
		~GpuDevice();

		// No move for stable address + no valid empty state
		GpuDevice(const GpuDevice&) = delete;
		GpuDevice(GpuDevice&&) = delete;
		GpuDevice& operator=(const GpuDevice&) = delete;
		GpuDevice& operator=(GpuDevice&&) = delete;

		[[nodiscard]] SDL_GPUDevice* GetDevice() const noexcept{ return device; }
		[[nodiscard]] SDL_Window* GetOwnerWindow() const noexcept{ return ownerWindow; }

		SDL_GPUShader* CreateShader(const RawShader& rawShader);
		SDL_GPUBuffer* CreateVertexBuffer(std::span<const std::byte> data);
		SDL_GPUBuffer* CreateIndexBuffer(std::span<const uint32_t> indices);
		SDL_GPUGraphicsPipeline* CreateGraphicsPipeline(const RawShader& rawVertexShader, const RawShader& rawFragmentShader, bool hasDepthTarget = true);

	private:
		SDL_Window* ownerWindow = nullptr;
		SDL_GPUDevice* device = nullptr;

		SDL_GPUBuffer* CreateBuffer(SDL_GPUBufferUsageFlags usage, size_t sizeBytes);
		[[nodiscard]] bool CopyDataToBuffer(SDL_GPUBuffer* buffer, std::span<const std::byte> data);
	};
}
