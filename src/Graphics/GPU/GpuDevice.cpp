#include "Graphics/GPU/GpuDevice.hpp"

#include <array>
#include <limits>

#include "Assert.hpp"
#include "FatalError.hpp"
#include "Logger.hpp"

#include "Graphics/Vertex.hpp"

using namespace Gadget;

GpuDevice::GpuDevice(SDL_Window* window) : ownerWindow(window)
{
	GADGET_ASSERT(window != nullptr, "Tried to create GpuDevice with null window");

	bool isDebug = false;
	#ifdef GADGET_BUILD_DEBUG
	isDebug = true;
	#endif // GADGET_BUILD_DEBUG

	constexpr SDL_GPUShaderFormat shaderFormats = SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_MSL;
	device = SDL_CreateGPUDevice(shaderFormats, isDebug, nullptr);
	if (device == nullptr)
	{
		GADGET_FATAL_ERROR("Unable to create GPU device! SDL Error: {}", SDL_GetError());
	}
}

GpuDevice::~GpuDevice()
{
	SDL_DestroyGPUDevice(device);
}

SDL_GPUShader* GpuDevice::CreateShader(const RawShader& rawShader)
{
	std::string_view stageName{};
	SDL_GPUShaderStage shaderStage{};
	switch (rawShader.GetShaderType())
	{
		case ShaderType::Vertex:
			shaderStage = SDL_GPU_SHADERSTAGE_VERTEX;
			stageName = "vertex";
			break;
		case ShaderType::Fragment:
			shaderStage = SDL_GPU_SHADERSTAGE_FRAGMENT;
			stageName = "fragment";
			break;
		default:
			GADGET_ASSERT(false, "Tried to construct shader of unsupported type {}", static_cast<uint8_t>(rawShader.GetShaderType())); // TODO - enum to string
			return nullptr;
	}

	std::string_view formatName{};
	SDL_GPUShaderFormat shaderFormat{};
	switch (rawShader.GetShaderFormat())
	{
		case ShaderFormat::SPIRV:
			shaderFormat = SDL_GPU_SHADERFORMAT_SPIRV;
			formatName = "SPIR-V";
			break;
		case ShaderFormat::DXIL:
			shaderFormat = SDL_GPU_SHADERFORMAT_DXIL;
			formatName = "DXIL";
			break;
		case ShaderFormat::MSL:
			shaderFormat = SDL_GPU_SHADERFORMAT_MSL;
			formatName = "MSL";
			break;
		default:
			GADGET_ASSERT(false, "Tried to construct shader of unsupported format {}", static_cast<uint8_t>(rawShader.GetShaderFormat())); // TODO - enum to string
			return nullptr;
	}

	const SDL_GPUShaderCreateInfo vertexInfo
	{
		.code_size = rawShader.GetShaderBytes().size(),
		.code = rawShader.GetShaderBytes().data(),
		.entrypoint = "main",
		.format = shaderFormat,
		.stage = shaderStage,
		.num_samplers = 0,
		.num_storage_textures = 0,
		.num_storage_buffers = 0,
		.num_uniform_buffers = rawShader.GetNumUniforms(),
	};

	SDL_GPUShader* shader = SDL_CreateGPUShader(device, &vertexInfo);
	if (shader == nullptr)
	{
		GADGET_LOG_ERROR("Failed to create {} {} shader: {}", formatName, stageName, SDL_GetError());
		return nullptr;
	}

	return shader;
}

SDL_GPUBuffer* GpuDevice::CreateBuffer(SDL_GPUBufferUsageFlags usage, size_t sizeBytes)
{
	GADGET_ASSERT(device != nullptr, "Tried to create a buffer with an invalid device");
	GADGET_ASSERT(sizeBytes > 0, "Tried to create a buffer with no data");
	GADGET_ASSERT(sizeBytes <= std::numeric_limits<Uint32>::max(), "Tried to create buffer with data size larger than Uint32 max");

	if (device == nullptr || sizeBytes <= 0 || sizeBytes > std::numeric_limits<uint32_t>::max())
	{
		return nullptr;
	}

	const SDL_GPUBufferCreateInfo bufferInfo
	{
		.usage = usage,
		.size = static_cast<Uint32>(sizeBytes)
	};

	SDL_GPUBuffer* buffer = SDL_CreateGPUBuffer(device, &bufferInfo);
	if(buffer == nullptr)
	{
		GADGET_LOG_ERROR("Failed to create GPU buffer. SDL Error: {}", SDL_GetError());
	}

	return buffer;
}

bool GpuDevice::CopyDataToBuffer(SDL_GPUBuffer* buffer, std::span<const std::byte> data)
{
	GADGET_ASSERT(device != nullptr, "Tried to copy data to GPU buffer with an invalid device");
	GADGET_ASSERT(buffer != nullptr, "Tried to copy data to an invalid GPU buffer");
	GADGET_ASSERT(data.size_bytes() <= std::numeric_limits<Uint32>::max(), "Tried to create vertex buffer with data size larger than Uint32 max"); // TODO: Can we check the buffer size here?

	if (device == nullptr || buffer == nullptr)
	{
		GADGET_LOG_WARNING("Tried to copy data to an invalid GPU device/buffer");
		return false;
	}

	if (data.empty())
	{
		GADGET_LOG_WARNING("Tried to copy empty data to GPU buffer");
		return false;
	}

	if (data.size_bytes() > std::numeric_limits<uint32_t>::max())
	{
		GADGET_LOG_ERROR("Tried to copy more than 4GB to a GPU buffer");
		return false;
	}

	const SDL_GPUTransferBufferCreateInfo transferInfo
	{
		.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
		.size = static_cast<Uint32>(data.size_bytes()),
		.props = 0
	};

	SDL_GPUTransferBuffer* transferBuffer = SDL_CreateGPUTransferBuffer(device, &transferInfo);
	if (transferBuffer == nullptr)
	{
		GADGET_LOG_ERROR("Failed to create GPU transfer buffer! SDL Error: {}", SDL_GetError());
		return false;
	}

	auto* dataPtr = SDL_MapGPUTransferBuffer(device, transferBuffer, false);
	if (dataPtr == nullptr)
	{
		GADGET_LOG_ERROR("Failed to map GPU transfer buffer! SDL Error: {}", SDL_GetError());
		SDL_ReleaseGPUTransferBuffer(device, transferBuffer);
		return false;
	}

	SDL_memcpy(dataPtr, data.data(), data.size_bytes());
	SDL_UnmapGPUTransferBuffer(device, transferBuffer);

	SDL_GPUCommandBuffer* commandBuffer = SDL_AcquireGPUCommandBuffer(device);
	if (commandBuffer == nullptr)
	{
		GADGET_LOG_ERROR("Failed to acquire GPU command buffer! SDL Error: {}", SDL_GetError());
		SDL_ReleaseGPUTransferBuffer(device, transferBuffer);
		return false;
	}

	SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);
	if (copyPass == nullptr)
	{
		GADGET_LOG_ERROR("Failed to begin GPU copy pass! SDL Error: {}", SDL_GetError());
		SDL_CancelGPUCommandBuffer(commandBuffer);
		SDL_ReleaseGPUTransferBuffer(device, transferBuffer);
		return false;
	}

	const SDL_GPUTransferBufferLocation location
	{
		.transfer_buffer = transferBuffer,
		.offset = 0,
	};

	const SDL_GPUBufferRegion region
	{
		.buffer = buffer,
		.offset = 0,
		.size = static_cast<Uint32>(data.size_bytes())
	};

	SDL_UploadToGPUBuffer(copyPass, &location, &region, true);

	SDL_EndGPUCopyPass(copyPass);
	
	const bool success = SDL_SubmitGPUCommandBuffer(commandBuffer);
	if (!success)
	{
		GADGET_LOG_ERROR("Failed to submit GPU command buffer! SDL Error: {}", SDL_GetError());
	}

	SDL_ReleaseGPUTransferBuffer(device, transferBuffer);

	return success;
}

SDL_GPUBuffer* GpuDevice::CreateVertexBuffer(std::span<const std::byte> data)
{
	SDL_GPUBuffer* vertexBuffer = CreateBuffer(SDL_GPU_BUFFERUSAGE_VERTEX, data.size_bytes());
	if (vertexBuffer == nullptr)
	{
		return nullptr;
	}

	const bool bSuccess = CopyDataToBuffer(vertexBuffer, data);
	if (!bSuccess)
	{
		GADGET_LOG_ERROR("Failed to copy {} bytes to GPU vertex buffer", data.size_bytes());
		SDL_ReleaseGPUBuffer(device, vertexBuffer);
		return nullptr;
	}

	return vertexBuffer;
}

SDL_GPUBuffer* GpuDevice::CreateIndexBuffer(std::span<const uint32_t> indices)
{
	SDL_GPUBuffer* indexBuffer = CreateBuffer(SDL_GPU_BUFFERUSAGE_INDEX, indices.size_bytes());
	if (indexBuffer == nullptr)
	{
		return nullptr;
	}

	const bool bSuccess = CopyDataToBuffer(indexBuffer, std::as_bytes(indices));
	if (!bSuccess)
	{
		GADGET_LOG_ERROR("Failed to copy {} bytes to GPU index buffer", indices.size_bytes());
		SDL_ReleaseGPUBuffer(device, indexBuffer);
		return nullptr;
	}

	return indexBuffer;
}

SDL_GPUGraphicsPipeline* GpuDevice::CreateGraphicsPipeline(const RawShader& rawVertexShader, const RawShader& rawFragmentShader, bool hasDepthTarget)
{
	if (ownerWindow == nullptr)
	{
		GADGET_LOG_ERROR("Could not create graphics pipeline with a null window!");
		return nullptr;
	}

	auto swapchainFormat = SDL_GetGPUSwapchainTextureFormat(device, ownerWindow);
	if (swapchainFormat == SDL_GPU_TEXTUREFORMAT_INVALID)
	{
		GADGET_LOG_ERROR("Could not create graphics pipeline because the window's GPU Swapchain Texture Format was invalid!");
		return nullptr;
	}

	auto* vertexShader = CreateShader(rawVertexShader);
	if (vertexShader == nullptr)
	{
		GADGET_LOG_ERROR("Could not create graphics pipeline because the vertex shader was not created!");
		return nullptr;
	}

	auto* fragmentShader = CreateShader(rawFragmentShader);
	if (fragmentShader == nullptr)
	{
		GADGET_LOG_ERROR("Could not create graphics pipeline because the fragment shader was not created!");
		SDL_ReleaseGPUShader(device, vertexShader);
		return nullptr;
	}

	std::array<SDL_GPUVertexBufferDescription, 1> vertexBufferDescriptions
	{{{
		.slot = 0,
		.pitch = sizeof(Gadget::Vertex),
		.input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX,
		.instance_step_rate = 0
	}}};

	// This code likely needs to be updated if any of these fail
	// TODO: C++26 Reflection could make this unnecessary
	static_assert(sizeof(Gadget::Vertex) == 32, "Vertex struct size does not match expected size");
	static_assert(offsetof(Gadget::Vertex, position) == 0, "Vertex struct position offset does not match expected offset");
	static_assert(offsetof(Gadget::Vertex, normal) == 12, "Vertex struct normal offset does not match expected offset");
	static_assert(offsetof(Gadget::Vertex, texCoords) == 24, "Vertex struct texCoords offset does not match expected offset");

	std::array<SDL_GPUVertexAttribute, 3> vertexAttributes
	{{
		{
			.location = 0,
			.buffer_slot = 0,
			.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
			.offset = offsetof(Gadget::Vertex, position) // TODO: C++26 Reflection?
		},
		{
			.location = 1,
			.buffer_slot = 0,
			.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
			.offset = offsetof(Gadget::Vertex, normal) // TODO: C++26 Reflection?
		},
		{
			.location = 2,
			.buffer_slot = 0,
			.format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
			.offset = offsetof(Gadget::Vertex, texCoords) // TODO: C++26 Reflection?
		}
	}};

	std::array<SDL_GPUColorTargetDescription, 1> colorTargetDescriptions
	{{{
		.format = swapchainFormat
	}}};

	SDL_GPUGraphicsPipelineCreateInfo pipelineInfo
	{
		.vertex_shader = vertexShader,
		.fragment_shader = fragmentShader,
		.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
	};

	pipelineInfo.vertex_input_state.num_vertex_buffers = vertexBufferDescriptions.size();
	pipelineInfo.vertex_input_state.vertex_buffer_descriptions = vertexBufferDescriptions.data();
	pipelineInfo.vertex_input_state.num_vertex_attributes = vertexAttributes.size();
	pipelineInfo.vertex_input_state.vertex_attributes = vertexAttributes.data();
	pipelineInfo.target_info.num_color_targets = colorTargetDescriptions.size();
	pipelineInfo.target_info.color_target_descriptions = colorTargetDescriptions.data();
	pipelineInfo.target_info.has_depth_stencil_target = hasDepthTarget;
	if (hasDepthTarget)
	{
		pipelineInfo.target_info.depth_stencil_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
	}

	pipelineInfo.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
	pipelineInfo.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_BACK;
	pipelineInfo.rasterizer_state.front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE;
	pipelineInfo.depth_stencil_state.enable_depth_test = hasDepthTarget;
	pipelineInfo.depth_stencil_state.enable_depth_write = hasDepthTarget;
	pipelineInfo.depth_stencil_state.compare_op = SDL_GPU_COMPAREOP_LESS;

	SDL_GPUGraphicsPipeline* graphicsPipeline = SDL_CreateGPUGraphicsPipeline(device, &pipelineInfo);
	if (graphicsPipeline == nullptr)
	{
		GADGET_LOG_ERROR("Failed to create graphics pipeline: {}", SDL_GetError());
	}

	SDL_ReleaseGPUShader(device, fragmentShader);
	SDL_ReleaseGPUShader(device, vertexShader);

	return graphicsPipeline;
}
