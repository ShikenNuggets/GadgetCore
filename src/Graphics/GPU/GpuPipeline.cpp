#include "FileSystem.hpp"
#include "FatalError.hpp"
#include "Logger.hpp"
#include "Graphics/GPU/GpuPipeline.hpp"

using namespace Gadget;

GpuPipeline::GpuPipeline(GpuDevice& owner, const RawShader& vertex, const RawShader& fragment, bool hasDepthTarget_)
	: ownerDevice(owner)
	, pipelinePtr(owner.CreateGraphicsPipeline(vertex, fragment, hasDepthTarget_))
	, hasDepthTarget(hasDepthTarget_)
{
}

GpuPipeline::GpuPipeline(GpuDevice& owner, std::string_view vertexFilePath, std::string_view fragmentFilePath, uint32_t numVertexUniforms, uint32_t numFragmentUniforms, bool hasDepthTarget_)
	: ownerDevice(owner)
	, pipelinePtr(nullptr)
	, hasDepthTarget(hasDepthTarget_)
{
	// Vertex Shader
	auto vertexCodeResult = Gadget::FileSystem::ReadFileRaw(vertexFilePath);
	if (!vertexCodeResult.has_value())
	{
		GADGET_FATAL_ERROR("Failed to load vertex shader file \"{}\"!", vertexFilePath);
	}

	// Fragment Shader
	auto fragmentCodeResult = Gadget::FileSystem::ReadFileRaw(fragmentFilePath);
	if (!fragmentCodeResult.has_value())
	{
		GADGET_FATAL_ERROR("Failed to load fragment shader file \"{}\"!", fragmentFilePath);
	}

	auto rawVertexShader = Gadget::RawShader(std::move(vertexCodeResult.value()), Gadget::ShaderType::Vertex, Gadget::ShaderFormat::SPIRV, numVertexUniforms);
	auto rawFragmentShader = Gadget::RawShader(std::move(fragmentCodeResult.value()), Gadget::ShaderType::Fragment, Gadget::ShaderFormat::SPIRV, numFragmentUniforms);

	pipelinePtr = ownerDevice.CreateGraphicsPipeline(rawVertexShader, rawFragmentShader, hasDepthTarget_);
}

GpuPipeline::~GpuPipeline()
{
	SDL_ReleaseGPUGraphicsPipeline(ownerDevice.GetDevice(), pipelinePtr);
}
