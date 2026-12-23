#pragma once

#include <string_view>

#include "GpuDevice.hpp"

namespace Gadget
{
	class GpuPipeline
	{
	public:
		GpuPipeline(GpuDevice& owner, const RawShader& vertex, const RawShader& fragment, bool hasDepthTarget_ = true);
		GpuPipeline(GpuDevice& owner, std::string_view vertexFilePath, std::string_view fragmentFilePath, uint32_t numVertexUniforms, uint32_t numFragmentUniforms, bool hasDepthTarget_ = true);
		~GpuPipeline();

		GpuPipeline(const GpuPipeline&) = delete;
		GpuPipeline(GpuPipeline&&) = delete;
		GpuPipeline& operator=(const GpuPipeline&) = delete;
		GpuPipeline& operator=(GpuPipeline&&) = delete;

		[[nodiscard]] SDL_GPUGraphicsPipeline* GetPipeline() const noexcept{ return pipelinePtr; }

		[[nodiscard]] bool HasDepthTarget() const noexcept{ return hasDepthTarget; }

	private:
		GpuDevice& ownerDevice;
		SDL_GPUGraphicsPipeline* pipelinePtr = nullptr;
		bool hasDepthTarget = true;
	};
}
