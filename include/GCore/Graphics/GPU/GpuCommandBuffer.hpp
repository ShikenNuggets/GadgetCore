#pragma once

#include <SDL3/SDL.h>

#include <cstddef>
#include <span>
#include <type_traits>

#include "GpuBuffer.hpp"
#include "GpuDevice.hpp"
#include "GpuPipeline.hpp"
#include "GCore/Graphics/Color.hpp"

namespace Gadget
{
	class GpuCommandBuffer
	{
	public:
		GpuCommandBuffer(GpuDevice& gpuDevice, SDL_GPUTexture* depthTexture, const Color& clear = Color::Black());
		~GpuCommandBuffer();

		GpuCommandBuffer(const GpuCommandBuffer&) = delete;
		GpuCommandBuffer(GpuCommandBuffer&&) = delete;
		GpuCommandBuffer& operator=(const GpuCommandBuffer&) = delete;
		GpuCommandBuffer& operator=(GpuCommandBuffer&&) = delete;

		template <typename T> requires std::is_trivially_copyable_v<T>
		void BindVertexUniform(uint32_t slot, const T& data)
		{
			BindVertexUniformInternal(slot, std::as_bytes(std::span<const T>{ &data, 1 }));
		}

		template <typename T> requires std::is_trivially_copyable_v<T>
		void BindVertexUniform(uint32_t slot, std::span<const T> data)
		{
			BindVertexUniformInternal(slot, std::as_bytes(data));
		}

		template <typename T> requires std::is_trivially_copyable_v<T>
		void BindFragmentUniform(uint32_t slot, const T& data)
		{
			BindFragmentUniformInternal(slot, std::as_bytes(std::span<const T>{ &data, 1 }));
		}

		template <typename T> requires std::is_trivially_copyable_v<T>
		void BindFragmentUniform(uint32_t slot, std::span<const T> data)
		{
			BindFragmentUniformInternal(slot, std::as_bytes(data));
		}

		void Draw(GpuPipeline& pipeline, GpuVertexBuffer& buffer);
		void Draw(GpuPipeline& pipeline, GpuVertexBuffer& vertexBuffer, GpuIndexBuffer& indexBuffer);

	private:
		GpuDevice& ownerDevice;
		SDL_GPUCommandBuffer* commandBufferPtr = nullptr;
		SDL_GPURenderPass* renderPassPtr = nullptr;
		SDL_GPUGraphicsPipeline* boundPipelinePtr = nullptr;
		bool hasDepthTargetInfo = false;

		void BindPipelineInternal(SDL_GPUGraphicsPipeline* pipeline);

		void BindVertexUniformInternal(uint32_t slot, std::span<const std::byte> data);
		void BindFragmentUniformInternal(uint32_t slot, std::span<const std::byte> data);
	};
}
