#include "Graphics/GPU/GpuShader.hpp"

using namespace Gadget;

GpuShader::GpuShader(GpuDevice& gpuDevice, const RawShader& rawShader)
	: ownerDevice(gpuDevice)
	, shader(ownerDevice.CreateShader(rawShader))
{
}

GpuShader::~GpuShader()
{
	SDL_ReleaseGPUShader(ownerDevice.GetDevice(), shader);
}
