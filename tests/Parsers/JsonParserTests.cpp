#include <catch2/catch_all.hpp>

#include <GCore/Parsers/JsonParser.hpp>

#include "TestUtils.hpp"

using namespace Gadget;

TEST_CASE("Json::ParseString", "[json_parse_string]")
{
	SECTION("Parses valid JSON string")
	{
		const char* validStr = R"({ "pi": 3.141, "happy": true })";

		const auto result = Json::ParseString(validStr);
		REQUIRE(result.has_value());
		if (result.has_value())
		{
			const auto& json = result.value();
			REQUIRE(json["pi"] == 3.141);
			REQUIRE(json["happy"] == true);
		}
	}

	SECTION("Returns nullopt for invalid JSON string")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		const auto result = Json::ParseString("foo");
		REQUIRE(!result.has_value());
	}

	SECTION("Returns nullopt for empty string")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		const auto result = Json::ParseString("");
		REQUIRE(!result.has_value());
	}
}

TEST_CASE("Json::ParseFile", "[json_parse_file]")
{
	const TestUtils::ScopedTempDir tempDir("JsonParserTests");

	SECTION("Parses valid JSON file")
	{
		const auto filePath = TestUtils::WriteTextFile(tempDir.path / "valid.json", R"({ "pi": 3.141, "happy": true })");

		const auto result = Json::ParseFile(filePath);
		REQUIRE(result.has_value());
		REQUIRE(result.value()["pi"] == 3.141);
		REQUIRE(result.value()["happy"] == true);
	}

	SECTION("Returns FileIO error for missing file")
	{
		const auto result = Json::ParseFile(tempDir.path / "does_not_exist.json");
		REQUIRE(!result.has_value());
		REQUIRE(result.error() == ErrorCode::FileIO);
	}

	SECTION("Returns ParseError for invalid JSON file")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		const auto filePath = TestUtils::WriteTextFile(tempDir.path / "invalid.json", "foo");

		const auto result = Json::ParseFile(filePath);
		REQUIRE(!result.has_value());
		REQUIRE(result.error() == ErrorCode::ParseError);
	}

	SECTION("Returns ParseError for empty JSON file")
	{
		const TestUtils::ScopedLogSilencer silenceLogs;
		const auto filePath = TestUtils::WriteTextFile(tempDir.path / "empty.json", "");

		const auto result = Json::ParseFile(filePath);
		REQUIRE(!result.has_value());
		REQUIRE(result.error() == ErrorCode::ParseError);
	}
}
