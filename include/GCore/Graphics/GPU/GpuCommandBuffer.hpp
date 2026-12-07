#pragma once

#include <SDL3/SDL.h>

#include <cstddef>
#include <span>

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

		[[nodiscard]] Color GetClearColor() const{ return clearColor; }
		void SetClearColor(const Color& newClearColor){ clearColor = newClearColor; }

		template <typename T>
		void BindVertexUniform(GpuPipeline& pipeline, uint32_t slot, const T& data)
		{
			BindVertexUniformInternal(pipeline, slot, std::as_bytes(std::span<const T>{ &data, 1 }));
		}

		template <typename T>
		void BindVertexUniform(GpuPipeline& pipeline, uint32_t slot, std::span<const T> data)
		{
			BindVertexUniformInternal(pipeline, slot, std::as_bytes(data));
		}

		template <typename T>
		void BindFragmentUniform(GpuPipeline& pipeline, uint32_t slot, const T& data)
		{
			BindFragmentUniformInternal(pipeline, slot, std::as_bytes(std::span<const T>{ &data, 1 }));
		}

		template <typename T>
		void BindFragmentUniform(GpuPipeline& pipeline, uint32_t slot, std::span<const T> data)
		{
			BindFragmentUniformInternal(pipeline, slot, std::as_bytes(data));
		}

		void Draw(GpuPipeline& pipeline, GpuVertexBuffer& buffer);
		void Draw(GpuPipeline& pipeline, GpuVertexBuffer& vertexBuffer, GpuIndexBuffer& indexBuffer);

	private:
		GpuDevice& ownerDevice;
		SDL_GPUCommandBuffer* commandBufferPtr = nullptr;
		SDL_GPURenderPass* renderPassPtr = nullptr;
		Color clearColor = Color::Black();

		void BindVertexUniformInternal(GpuPipeline& pipeline, uint32_t slot, std::span<const std::byte> data);
		void BindFragmentUniformInternal(GpuPipeline& pipeline, uint32_t slot, std::span<const std::byte> data);
	};
}
