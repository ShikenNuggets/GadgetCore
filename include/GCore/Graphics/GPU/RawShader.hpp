#pragma once

#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace Gadget
{
	enum class ShaderType : uint8_t
	{
		Vertex,
		Fragment,
	};

	enum class ShaderFormat : uint8_t
	{
		SPIRV,
		DXIL,
		MSL
	};

	class RawShader
	{
	public:
		constexpr RawShader(std::vector<uint8_t> shaderBytes, ShaderType type, ShaderFormat format, uint32_t numUniforms) : shaderBytes(std::move(shaderBytes)), type(type), format(format), numUniforms(numUniforms){}
		constexpr RawShader(std::span<const uint8_t> shaderBytes, ShaderType type, ShaderFormat format, uint32_t numUniforms) : shaderBytes(shaderBytes.begin(), shaderBytes.end()), type(type), format(format), numUniforms(numUniforms){}

		[[nodiscard]] constexpr const std::vector<uint8_t>& GetShaderBytes() const noexcept{ return shaderBytes; }
		[[nodiscard]] constexpr ShaderType GetShaderType() const noexcept{ return type; }
		[[nodiscard]] constexpr ShaderFormat GetShaderFormat() const noexcept{ return format; }
		[[nodiscard]] constexpr uint32_t GetNumUniforms() const noexcept{ return numUniforms; }

	private:
		std::vector<uint8_t> shaderBytes;
		ShaderType type;
		ShaderFormat format;
		uint32_t numUniforms;
	};
}
