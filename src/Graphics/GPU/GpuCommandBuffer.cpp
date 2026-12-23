#include "GCore/Graphics/GPU/GpuCommandBuffer.hpp"

#include <array>
#include <limits>

#include "GCore/Assert.hpp"
#include "GCore/FatalError.hpp"
#include "GCore/Logger.hpp"

using namespace Gadget;

GpuCommandBuffer::GpuCommandBuffer(GpuDevice& gpuDevice, SDL_GPUTexture* depthTexture, const Color& clearColor)
	: ownerDevice(gpuDevice)
	, commandBufferPtr(SDL_AcquireGPUCommandBuffer(gpuDevice.GetDevice()))
{
	if (commandBufferPtr == nullptr)
	{
		GADGET_FATAL_ERROR("SDL_AcquireGPUCommandBuffer failed! SDL Error: {}", SDL_GetError());
	}

	SDL_GPUTexture* swapchainTexture = nullptr;
	Uint32 width{};
	Uint32 height{};
	const bool success = SDL_WaitAndAcquireGPUSwapchainTexture(commandBufferPtr, ownerDevice.GetOwnerWindow(), &swapchainTexture, &width, &height);
	if (!success)
	{
		GADGET_LOG_ERROR("SDL_WaitAndAcquireGPUSwapchainTexture failed! SDL Error: {}", SDL_GetError());
		return;
	}

	if (swapchainTexture == nullptr)
	{
		return; // Null swapchain texture with no error usually means the window is minimized or something
	}

	const SDL_GPUColorTargetInfo colorTargetInfo
	{
		.texture = swapchainTexture,
		.clear_color = { .r = clearColor.r, .g = clearColor.g, .b = clearColor.b, .a = clearColor.a },
		.load_op = SDL_GPU_LOADOP_CLEAR,
		.store_op = SDL_GPU_STOREOP_STORE
	};

	hasDepthTargetInfo = (depthTexture != nullptr);
	SDL_GPUDepthStencilTargetInfo depthTargetInfo
	{
		.texture = depthTexture,
		.clear_depth = 1.0f,
		.load_op = SDL_GPU_LOADOP_CLEAR,
		.store_op = SDL_GPU_STOREOP_DONT_CARE,
		.stencil_load_op = SDL_GPU_LOADOP_DONT_CARE,
		.stencil_store_op = SDL_GPU_STOREOP_DONT_CARE
	};

	const SDL_GPUDepthStencilTargetInfo* depthTargetInfoPtr = hasDepthTargetInfo ? &depthTargetInfo : nullptr;
	renderPassPtr = SDL_BeginGPURenderPass(commandBufferPtr, &colorTargetInfo, 1, depthTargetInfoPtr);
	if (renderPassPtr == nullptr)
	{
		GADGET_LOG_ERROR("SDL_BeginGPURenderPass failed! SDL Error: {}", SDL_GetError());
		return;
	}
}

GpuCommandBuffer::~GpuCommandBuffer()
{
	if (commandBufferPtr == nullptr)
	{
		return;
	}

	if (renderPassPtr == nullptr)
	{
		const bool success = SDL_CancelGPUCommandBuffer(commandBufferPtr);
		if (!success)
		{
			GADGET_LOG_ERROR("Failed to cancel GPU command buffer! SDL Error: {}", SDL_GetError());
		}

		return;
	}

	SDL_EndGPURenderPass(renderPassPtr);
	const bool success = SDL_SubmitGPUCommandBuffer(commandBufferPtr);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to submit GPU command buffer! SDL Error: {}", SDL_GetError());
	}
}

void GpuCommandBuffer::BindPipelineInternal(SDL_GPUGraphicsPipeline* pipeline)
{
	if (renderPassPtr == nullptr)
	{
		return;
	}

	if (pipeline == nullptr)
	{
		GADGET_LOG_ERROR("GpuCommandBuffer::BindPipelineInternal called with a null pipeline!");
		return;
	}

	if (boundPipelinePtr == pipeline)
	{
		return; // Already bound
	}

	SDL_BindGPUGraphicsPipeline(renderPassPtr, pipeline);
	boundPipelinePtr = pipeline;
}

void GpuCommandBuffer::Draw(GpuPipeline& pipeline, GpuVertexBuffer& buffer)
{
	if (renderPassPtr == nullptr)
	{
		return;
	}

	if (pipeline.GetPipeline() == nullptr)
	{
		GADGET_LOG_ERROR("GpuCommandBuffer::Draw called with a null pipeline!");
		return;
	}

	GADGET_ASSERT(pipeline.HasDepthTarget() == hasDepthTargetInfo, "GpuCommandBuffer::Draw called with a pipeline that has a different depth target state than the command buffer!");

	if (buffer.GetBuffer() == nullptr)
	{
		GADGET_LOG_WARNING("GpuCommandBuffer::Draw called with a null vertex buffer");
		return;
	}

	if (buffer.GetVertexCount() == 0)
	{
		GADGET_LOG_WARNING("GpuCommandBuffer::Draw called with zero vertices");
		return;
	}

	if (buffer.GetVertexCount() > std::numeric_limits<uint32_t>::max())
	{
		GADGET_LOG_ERROR("GpuCommandBuffer::Draw called with more than 2^32 vertices!");
		return;
	}

	BindPipelineInternal(pipeline.GetPipeline());

	auto bufferBindings = std::to_array<SDL_GPUBufferBinding>(
	{{
		.buffer = buffer.GetBuffer(),
		.offset = 0
	}});

	SDL_BindGPUVertexBuffers(renderPassPtr, 0, bufferBindings.data(), bufferBindings.size());

	SDL_DrawGPUPrimitives(renderPassPtr, static_cast<Uint32>(buffer.GetVertexCount()), 1, 0, 0);
}

void GpuCommandBuffer::Draw(GpuPipeline& pipeline, GpuVertexBuffer& vertexBuffer, GpuIndexBuffer& indexBuffer)
{
	if (renderPassPtr == nullptr)
	{
		return;
	}

	if (pipeline.GetPipeline() == nullptr)
	{
		GADGET_LOG_ERROR("GpuCommandBuffer::Draw called with a null pipeline!");
		return;
	}

	GADGET_ASSERT(pipeline.HasDepthTarget() == hasDepthTargetInfo, "GpuCommandBuffer::Draw called with a pipeline that has a different depth target state than the command buffer!");

	if (vertexBuffer.GetBuffer() == nullptr)
	{
		GADGET_LOG_WARNING("GpuCommandBuffer::Draw called with a null vertex buffer");
		return;
	}

	if (indexBuffer.GetBuffer() == nullptr)
	{
		GADGET_LOG_WARNING("GpuCommandBuffer::Draw called with a null index buffer");
		return;
	}

	if (vertexBuffer.GetVertexCount() == 0)
	{
		GADGET_LOG_WARNING("GpuCommandBuffer::Draw called with zero vertices");
		return;
	}

	if (vertexBuffer.GetVertexCount() > std::numeric_limits<uint32_t>::max())
	{
		GADGET_LOG_ERROR("GpuCommandBuffer::Draw called with more than 2^32 vertices!");
		return;
	}

	if (indexBuffer.GetIndexCount() == 0)
	{
		GADGET_LOG_WARNING("GpuCommandBuffer::Draw called with zero indices");
		return;
	}

	if (indexBuffer.GetIndexCount() > std::numeric_limits<uint32_t>::max())
	{
		GADGET_LOG_ERROR("GpuCommandBuffer::Draw called with more than 2^32 indices!");
		return;
	}

	BindPipelineInternal(pipeline.GetPipeline());

	const SDL_GPUBufferBinding vertexBufferBinding =
	{
		.buffer = vertexBuffer.GetBuffer(),
		.offset = 0
	};

	const SDL_GPUBufferBinding indexBufferBinding =
	{
		.buffer = indexBuffer.GetBuffer(),
		.offset = 0
	};

	SDL_BindGPUVertexBuffers(renderPassPtr, 0, &vertexBufferBinding, 1);
	SDL_BindGPUIndexBuffer(renderPassPtr, &indexBufferBinding, SDL_GPU_INDEXELEMENTSIZE_32BIT);

	SDL_DrawGPUIndexedPrimitives(renderPassPtr, static_cast<Uint32>(indexBuffer.GetIndexCount()), 1, 0, 0, 0);
}

void GpuCommandBuffer::BindVertexUniformInternal(uint32_t slot, std::span<const std::byte> data)
{
	if (renderPassPtr == nullptr)
	{
		return;
	}

	if (data.size_bytes() > std::numeric_limits<uint32_t>::max())
	{
		GADGET_LOG_ERROR("Tried to bind more than 4GB of data to a vertex uniform!");
		return;
	}

	SDL_PushGPUVertexUniformData(commandBufferPtr, slot, data.data(), static_cast<Uint32>(data.size_bytes()));
}

void GpuCommandBuffer::BindFragmentUniformInternal(uint32_t slot, std::span<const std::byte> data)
{
	if (renderPassPtr == nullptr)
	{
		return;
	}

	if (data.size_bytes() > std::numeric_limits<uint32_t>::max())
	{
		GADGET_LOG_ERROR("Tried to bind more than 4GB of data to a fragment uniform!");
		return;
	}

	SDL_PushGPUFragmentUniformData(commandBufferPtr, slot, data.data(), static_cast<Uint32>(data.size_bytes()));
}
