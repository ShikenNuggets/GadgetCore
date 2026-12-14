#include <array>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Graphics/GPU/RawShader.hpp>

using namespace Gadget;

namespace
{
	consteval bool CheckConstexprRawShader()
	{
		std::vector<uint8_t> vecBytes{ 0x03, 0x02, 0x23, 0x07 };
		const RawShader fromVec(std::move(vecBytes), ShaderType::Vertex, ShaderFormat::SPIRV, 2);
		if (fromVec.GetShaderBytes().size() != 4 || fromVec.GetShaderBytes().at(0) != 0x03)
		{
			return false;
		}

		if (fromVec.GetShaderType() != ShaderType::Vertex || fromVec.GetShaderFormat() != ShaderFormat::SPIRV || fromVec.GetNumUniforms() != 2)
		{
			return false;
		}

		const std::array<uint8_t, 3> spanData{ 0xAA, 0xBB, 0xCC };
		const RawShader fromSpan(std::span<const uint8_t>{ spanData }, ShaderType::Fragment, ShaderFormat::MSL, 5);
		return fromSpan.GetShaderBytes().size() == 3
			&& fromSpan.GetShaderBytes().at(2) == 0xCC
			&& fromSpan.GetShaderType() == ShaderType::Fragment
			&& fromSpan.GetShaderFormat() == ShaderFormat::MSL
			&& fromSpan.GetNumUniforms() == 5;
	}

	static_assert(CheckConstexprRawShader());
}

TEST_CASE("RawShader::RawShader", "[raw_shader]")
{
	SECTION("Constructs from moved std::vector<uint8_t> and stores metadata")
	{
		std::vector<uint8_t> bytes{ 0x03, 0x02, 0x23, 0x07, 0x00, 0x01 };
		const std::vector<uint8_t> expected = bytes;

		const RawShader shader(std::move(bytes), ShaderType::Vertex, ShaderFormat::SPIRV, 3);

		REQUIRE(bytes.empty()); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved)
		REQUIRE(shader.GetShaderBytes() == expected);
		REQUIRE(shader.GetShaderType() == ShaderType::Vertex);
		REQUIRE(shader.GetShaderFormat() == ShaderFormat::SPIRV);
		REQUIRE(shader.GetNumUniforms() == 3);
	}

	SECTION("Constructs from std::span<const uint8_t> including const sources and sub-spans")
	{
		const std::array<uint8_t, 6> raw{ 10, 20, 30, 40, 50, 60 };
		const std::span<const uint8_t> fullSpan(raw);
		const std::span<const uint8_t> subSpan = fullSpan.subspan(1, 4);

		const RawShader shader(subSpan, ShaderType::Fragment, ShaderFormat::DXIL, 1);

		REQUIRE(shader.GetShaderBytes() == std::vector<uint8_t>{ 20, 30, 40, 50 });
		REQUIRE(shader.GetShaderType() == ShaderType::Fragment);
		REQUIRE(shader.GetShaderFormat() == ShaderFormat::DXIL);
		REQUIRE(shader.GetNumUniforms() == 1);
	}

	SECTION("Handles empty bytecode and all shader formats")
	{
		const RawShader emptySpan(std::span<const uint8_t>{}, ShaderType::Vertex, ShaderFormat::MSL, 0);
		REQUIRE(emptySpan.GetShaderBytes().empty());
		REQUIRE(emptySpan.GetShaderType() == ShaderType::Vertex);
		REQUIRE(emptySpan.GetShaderFormat() == ShaderFormat::MSL);
		REQUIRE(emptySpan.GetNumUniforms() == 0);

		const RawShader emptyVec(std::vector<uint8_t>{}, ShaderType::Fragment, ShaderFormat::SPIRV, 4);
		REQUIRE(emptyVec.GetShaderBytes().empty());
		REQUIRE(emptyVec.GetShaderType() == ShaderType::Fragment);
		REQUIRE(emptyVec.GetShaderFormat() == ShaderFormat::SPIRV);
		REQUIRE(emptyVec.GetNumUniforms() == 4);
	}
}
