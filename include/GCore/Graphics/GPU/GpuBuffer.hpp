#pragma once

#include <span>

#include <SDL3/SDL.h>

#include "GpuDevice.hpp"
#include "GCore/Graphics/Vertex.hpp"

namespace Gadget
{
	class GpuVertexBuffer
	{
	public:
		GpuVertexBuffer(GpuDevice& gpuDevice, std::span<const std::byte> vertexData, size_t numVertices);
		GpuVertexBuffer(GpuDevice& gpuDevice, std::span<const Vertex> vertices);
		~GpuVertexBuffer();

		GpuVertexBuffer(const GpuVertexBuffer&) = delete;
		GpuVertexBuffer(GpuVertexBuffer&&) = delete;
		GpuVertexBuffer& operator=(const GpuVertexBuffer&) = delete;
		GpuVertexBuffer& operator=(GpuVertexBuffer&&) = delete;

		[[nodiscard]] SDL_GPUBuffer* GetBuffer() const noexcept{ return bufferPtr; }
		[[nodiscard]] size_t GetVertexCount() const noexcept{ return vertexCount; }

	private:
		GpuDevice& ownerDevice;
		SDL_GPUBuffer* bufferPtr = nullptr;
		size_t vertexCount = 0;
	};

	class GpuIndexBuffer
	{
	public:
		GpuIndexBuffer(GpuDevice& gpuDevice, std::span<const uint32_t> indices);
		~GpuIndexBuffer();

		GpuIndexBuffer(const GpuIndexBuffer&) = delete;
		GpuIndexBuffer(GpuIndexBuffer&&) = delete;
		GpuIndexBuffer& operator=(const GpuIndexBuffer&) = delete;
		GpuIndexBuffer& operator=(GpuIndexBuffer&&) = delete;

		[[nodiscard]] SDL_GPUBuffer* GetBuffer() const noexcept{ return bufferPtr; }
		[[nodiscard]] size_t GetIndexCount() const noexcept{ return indexCount; }

	private:
		GpuDevice& ownerDevice;
		SDL_GPUBuffer* bufferPtr = nullptr;
		size_t indexCount = 0;
	};
}
