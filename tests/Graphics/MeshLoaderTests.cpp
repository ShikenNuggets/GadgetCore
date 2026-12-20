#include <array>
#include <atomic>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <format>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include <catch2/catch_all.hpp>

#include <GCore/Graphics/MeshLoader.hpp>
#include <GCore/Logger.hpp>

using namespace Gadget;

namespace
{
	struct ScopedTempDir
	{
		std::filesystem::path path;

		ScopedTempDir()
		{
			static std::atomic<uint64_t> counter{ 0 };
			const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
			const auto dirName = std::format("GadgetCore_MeshLoaderTests_{}_{}", stamp, counter.fetch_add(1));
			path = std::filesystem::temp_directory_path() / dirName;
			std::filesystem::create_directories(path);
		}

		~ScopedTempDir()
		{
			try
			{
				std::error_code ec;
				std::filesystem::remove_all(path, ec);
			}
			catch (...) // NOLINT(bugprone-empty-catch)
			{
			}
		}

		ScopedTempDir(const ScopedTempDir&) = delete;
		ScopedTempDir(ScopedTempDir&&) = delete;
		ScopedTempDir& operator=(const ScopedTempDir&) = delete;
		ScopedTempDir& operator=(ScopedTempDir&&) = delete;
	};

	struct ScopedLoggerReset
	{
		ScopedLoggerReset() = default;

		~ScopedLoggerReset()
		{
			Logger::Init({});
		}

		ScopedLoggerReset(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset(ScopedLoggerReset&&) = delete;
		ScopedLoggerReset& operator=(const ScopedLoggerReset&) = delete;
		ScopedLoggerReset& operator=(ScopedLoggerReset&&) = delete;
	};

	std::filesystem::path WriteTextFile(const std::filesystem::path& filePath, std::string_view contents)
	{
		std::ofstream out(filePath, std::ios::binary);
		out.write(contents.data(), static_cast<std::streamsize>(contents.size()));
		return filePath;
	}

	std::filesystem::path WriteGltfTriangle(
		const std::filesystem::path& dir,
		std::string_view nodesJson,
		std::string_view sceneNodesJson,
		const std::array<float, 3>& normal = { 0.0f, 0.0f, 1.0f }
	)
	{
		struct BinData
		{
			std::array<float, 9> positions{
				0.0f, 0.0f, 0.0f,
				1.0f, 0.0f, 0.0f,
				0.0f, 1.0f, 0.0f
			};
			std::array<float, 9> normals{};
			std::array<float, 6> texCoords{
				0.0f, 0.0f,
				1.0f, 0.0f,
				0.0f, 1.0f
			};
			std::array<uint32_t, 3> indices{ 0, 1, 2 };
		};

		const BinData bin{
			.normals = {
				normal[0], normal[1], normal[2],
				normal[0], normal[1], normal[2],
				normal[0], normal[1], normal[2]
			}
		};
		const auto bytes = std::bit_cast<std::array<char, sizeof(BinData)>>(bin);
		{
			std::ofstream binOut(dir / "mesh.bin", std::ios::binary);
			binOut.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
		}

		const auto gltf = std::format(
			R"json({{
			"asset": {{ "version": "2.0" }},
			"scene": 0,
			"scenes": [{{ "nodes": {} }}],
			"nodes": {},
			"meshes": [{{
				"primitives": [{{
					"attributes": {{ "POSITION": 0, "NORMAL": 1, "TEXCOORD_0": 2 }},
					"indices": 3
				}}]
			}}],
			"buffers": [{{ "uri": "mesh.bin", "byteLength": {} }}],
			"bufferViews": [
				{{ "buffer": 0, "byteOffset": 0, "byteLength": 36 }},
				{{ "buffer": 0, "byteOffset": 36, "byteLength": 36 }},
				{{ "buffer": 0, "byteOffset": 72, "byteLength": 24 }},
				{{ "buffer": 0, "byteOffset": 96, "byteLength": 12 }}
			],
			"accessors": [
				{{ "bufferView": 0, "componentType": 5126, "count": 3, "type": "VEC3", "min": [0, 0, 0], "max": [1, 1, 0] }},
				{{ "bufferView": 1, "componentType": 5126, "count": 3, "type": "VEC3" }},
				{{ "bufferView": 2, "componentType": 5126, "count": 3, "type": "VEC2" }},
				{{ "bufferView": 3, "componentType": 5125, "count": 3, "type": "SCALAR" }}
			]
			}})json",
			sceneNodesJson,
			nodesJson,
			sizeof(bin)
		);

		return WriteTextFile(dir / "scene.gltf", gltf);
	}

	Vector3F ComputeTriangleCross(const MeshData& mesh)
	{
		const auto& p0 = mesh.vertices.at(mesh.indices.at(0)).position;
		const auto& p1 = mesh.vertices.at(mesh.indices.at(1)).position;
		const auto& p2 = mesh.vertices.at(mesh.indices.at(2)).position;
		const Vector3F e1(p1.x - p0.x, p1.y - p0.y, p1.z - p0.z);
		const Vector3F e2(p2.x - p0.x, p2.y - p0.y, p2.z - p0.z);
		return Vector3F{
			(e1.y * e2.z) - (e1.z * e2.y),
			(e1.z * e2.x) - (e1.x * e2.z),
			(e1.x * e2.y) - (e1.y * e2.x)
		};
	}
}

TEST_CASE("MeshLoader::LoadMeshFromFile", "[mesh_loader_load_mesh_from_file]")
{
	const ScopedTempDir temp;

	SECTION("Returns empty model and warns for missing paths or directories")
	{
		const ScopedLoggerReset loggerReset;
		std::vector<Logger::Severity> severities;
		Logger::Init([&](Logger::Severity severity, const std::string&)
		{
			severities.push_back(severity);
		});

		const ModelData missing = MeshLoader::LoadMeshFromFile(temp.path / "missing.obj");
		REQUIRE(missing.meshes.empty());

		const ModelData directory = MeshLoader::LoadMeshFromFile(temp.path);
		REQUIRE(directory.meshes.empty());

	#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(severities.size() == 2);
		REQUIRE(severities.at(0) == Logger::Severity::Warning);
		REQUIRE(severities.at(1) == Logger::Severity::Warning);
	#else
		REQUIRE(severities.empty());
	#endif
	}

	SECTION("Returns empty model and logs error when Assimp fails to parse")
	{
		const ScopedLoggerReset loggerReset;
		std::vector<Logger::Severity> severities;
		Logger::Init([&](Logger::Severity severity, const std::string&)
		{
			severities.push_back(severity);
		});

		const auto badFile = WriteTextFile(temp.path / "broken.gltf", "{ not valid gltf json");
		const ModelData model = MeshLoader::LoadMeshFromFile(badFile);
		REQUIRE(model.meshes.empty());

	#ifndef GADGET_BUILD_LOGGING_NONE
		#ifndef GADGET_BUILD_NO_LOGGING
		REQUIRE(severities.size() == 1);
		REQUIRE(severities.at(0) == Logger::Severity::Error);
		#else
		REQUIRE(severities.empty());
		#endif
	#endif
	}

#ifdef GADGET_BUILD_NO_ASSERT
	SECTION("Throws on empty path when assertions log and throw")
	{
		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		REQUIRE_THROWS_AS(MeshLoader::LoadMeshFromFile(""), std::runtime_error);
	}
#endif

	SECTION("Loads and triangulates a quad OBJ with normals and flipped UVs")
	{
		const auto objFile = WriteTextFile(
			temp.path / "quad.obj",
			"v 0.0 0.0 0.0\n"
			"v 2.0 0.0 0.0\n"
			"v 2.0 2.0 0.0\n"
			"v 0.0 2.0 0.0\n"
			"vt 0.0 0.25\n"
			"vt 1.0 0.25\n"
			"vt 1.0 0.75\n"
			"vt 0.0 0.75\n"
			"vn 0.0 0.0 1.0\n"
			"f 1/1/1 2/2/1 3/3/1 4/4/1\n"
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(objFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE(mesh.vertices.size() == 4);
		REQUIRE(mesh.indices.size() == 6);

		// aiProcess_FlipUVs flips texture V coordinate (1 - v)
		bool foundOriginVertex = false;
		bool foundOppositeCorner = false;
		for (const auto& vert : mesh.vertices)
		{
			REQUIRE(vert.normal.x == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.y == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.z == Catch::Approx(1.0).margin(1e-5));

			if (std::abs(vert.position.x) < 1e-5f && std::abs(vert.position.y) < 1e-5f)
			{
				foundOriginVertex = true;
				REQUIRE(vert.texCoords.x == Catch::Approx(0.0).margin(1e-5));
				REQUIRE(vert.texCoords.y == Catch::Approx(0.75).margin(1e-5));
			}
			else if (std::abs(vert.position.x - 2.0f) < 1e-5f && std::abs(vert.position.y - 2.0f) < 1e-5f)
			{
				foundOppositeCorner = true;
				REQUIRE(vert.texCoords.x == Catch::Approx(1.0).margin(1e-5));
				REQUIRE(vert.texCoords.y == Catch::Approx(0.25).margin(1e-5));
			}
		}

		REQUIRE(foundOriginVertex);
		REQUIRE(foundOppositeCorner);
	}

	SECTION("Applies hierarchical parent and child node transforms")
	{
		// Parent translates by (10, 0, 0) and scales by (2, 1, 1); child translates locally by (0, 3, 0).
		const auto gltfFile = WriteGltfTriangle(
			temp.path,
			R"json([
				{ "children": [1], "translation": [10.0, 0.0, 0.0], "scale": [2.0, 1.0, 1.0] },
				{ "mesh": 0, "translation": [0.0, 3.0, 0.0] }
			])json",
			"[0]"
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(gltfFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE(mesh.vertices.size() == 3);
		REQUIRE(mesh.indices.size() == 3);

		bool hasMinVertex = false;
		bool hasMaxXVertex = false;
		bool hasMaxYVertex = false;
		for (const auto& vert : mesh.vertices)
		{
			REQUIRE(vert.position.z == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.x == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.y == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.z == Catch::Approx(1.0).margin(1e-5));

			if (std::abs(vert.position.x - 10.0f) < 1e-4f && std::abs(vert.position.y - 3.0f) < 1e-4f)
			{
				hasMinVertex = true;
			}
			else if (std::abs(vert.position.x - 12.0f) < 1e-4f && std::abs(vert.position.y - 3.0f) < 1e-4f)
			{
				hasMaxXVertex = true;
			}
			else if (std::abs(vert.position.x - 10.0f) < 1e-4f && std::abs(vert.position.y - 4.0f) < 1e-4f)
			{
				hasMaxYVertex = true;
			}
		}

		REQUIRE(hasMinVertex);
		REQUIRE(hasMaxXVertex);
		REQUIRE(hasMaxYVertex);
	}

	SECTION("Preserves front-face winding order when node scale has negative determinant")
	{
		const auto gltfFile = WriteGltfTriangle(
			temp.path,
			R"json([{ "mesh": 0, "scale": [-1.0, 1.0, 1.0] }])json",
			"[0]"
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(gltfFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE(mesh.vertices.size() == 3);
		REQUIRE(mesh.indices.size() == 3);

		const Vector3F faceCross = ComputeTriangleCross(mesh);
		REQUIRE(faceCross.z > 0.0f);
		REQUIRE(mesh.vertices.at(0).normal.z == Catch::Approx(1.0).margin(1e-5));
	}

	SECTION("Handles zero-scale axis without producing NaN normals")
	{
		const auto gltfFile = WriteGltfTriangle(
			temp.path,
			R"json([{ "mesh": 0, "scale": [1.0, 0.0, 1.0] }])json",
			"[0]"
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(gltfFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE_FALSE(mesh.vertices.empty());
		for (const auto& vert : mesh.vertices)
		{
			REQUIRE(std::isfinite(vert.position.x));
			REQUIRE(std::isfinite(vert.position.y));
			REQUIRE(std::isfinite(vert.position.z));
			REQUIRE(vert.position.y == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(std::isfinite(vert.normal.x));
			REQUIRE(std::isfinite(vert.normal.y));
			REQUIRE(std::isfinite(vert.normal.z));
		}
	}

	SECTION("Transforms tilted normals via inverse-transpose under non-uniform scale")
	{
		constexpr float invSqrt2 = 0.70710678f;
		const auto gltfFile = WriteGltfTriangle(
			temp.path,
			R"json([{ "mesh": 0, "scale": [2.0, 1.0, 1.0] }])json",
			"[0]",
			{ invSqrt2, invSqrt2, 0.0f }
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(gltfFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE(mesh.vertices.size() == 3);

		const double expectedX = 1.0 / std::sqrt(5.0);
		const double expectedY = 2.0 / std::sqrt(5.0);
		for (const auto& vert : mesh.vertices)
		{
			REQUIRE(vert.normal.x == Catch::Approx(expectedX).margin(1e-4));
			REQUIRE(vert.normal.y == Catch::Approx(expectedY).margin(1e-4));
			REQUIRE(vert.normal.z == Catch::Approx(0.0).margin(1e-5));
		}
	}

	SECTION("Filters out point and line primitives while preserving triangles")
	{
		const auto objFile = WriteTextFile(
			temp.path / "mixed_primitives.obj",
			"v 0.0 0.0 0.0\n"
			"v 1.0 0.0 0.0\n"
			"v 0.0 1.0 0.0\n"
			"v 5.0 0.0 0.0\n"
			"v 6.0 0.0 0.0\n"
			"p 4\n"
			"l 4 5\n"
			"f 1 2 3\n"
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(objFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE(mesh.vertices.size() == 3);
		REQUIRE(mesh.indices.size() == 3);
		REQUIRE(mesh.indices.size() % 3 == 0);
		for (const uint32_t idx : mesh.indices)
		{
			REQUIRE(idx < mesh.vertices.size());
		}
	}

	SECTION("Returns empty model for meshes without triangle faces")
	{
		const auto lineAndPointFile = WriteTextFile(
			temp.path / "lines_and_points.obj",
			"v 0.0 0.0 0.0\n"
			"v 1.0 0.0 0.0\n"
			"p 1\n"
			"l 1 2\n"
		);

		const ScopedLoggerReset loggerReset;
		Logger::Init([](Logger::Severity, const std::string&) {});

		REQUIRE(MeshLoader::LoadMeshFromFile(lineAndPointFile).meshes.empty());

		const auto pointsOnlyFile = WriteTextFile(
			temp.path / "points_only.obj",
			"v 0.0 0.0 0.0\n"
			"v 1.0 0.0 0.0\n"
			"v 0.0 1.0 0.0\n"
		);

		REQUIRE(MeshLoader::LoadMeshFromFile(pointsOnlyFile).meshes.empty());
	}

	SECTION("Generates smooth unit normals when source mesh has none")
	{
		const auto objFile = WriteTextFile(
			temp.path / "no_normals.obj",
			"v 0.0 0.0 0.0\n"
			"v 1.0 0.0 0.0\n"
			"v 0.0 1.0 0.0\n"
			"f 1 2 3\n"
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(objFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE(mesh.vertices.size() == 3);
		for (const auto& vert : mesh.vertices)
		{
			const float lenSq = (vert.normal.x * vert.normal.x)
				+ (vert.normal.y * vert.normal.y)
				+ (vert.normal.z * vert.normal.z);
			REQUIRE(std::sqrt(lenSq) == Catch::Approx(1.0).margin(1e-5));
			REQUIRE(vert.normal.x == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.y == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.z == Catch::Approx(1.0).margin(1e-5));
		}
	}

	SECTION("Preserves authored normals on an open planar surface")
	{
		const auto objFile = WriteTextFile(
			temp.path / "open_plane_neg_z.obj",
			"v 0.0 0.0 0.0\n"
			"v 1.0 0.0 0.0\n"
			"v 1.0 1.0 0.0\n"
			"v 0.0 1.0 0.0\n"
			"vn 0.0 0.0 -1.0\n"
			"f 1//1 2//1 3//1 4//1\n"
		);

		const ModelData model = MeshLoader::LoadMeshFromFile(objFile);
		REQUIRE(model.meshes.size() == 1);

		const MeshData& mesh = model.meshes.at(0);
		REQUIRE(mesh.vertices.size() == 4);
		for (const auto& vert : mesh.vertices)
		{
			REQUIRE(vert.normal.x == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.y == Catch::Approx(0.0).margin(1e-5));
			REQUIRE(vert.normal.z == Catch::Approx(-1.0).margin(1e-5));
		}
	}
}
