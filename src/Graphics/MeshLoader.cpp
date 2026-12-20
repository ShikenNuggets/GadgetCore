#include "Graphics/MeshLoader.hpp"

#include <span>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include "Assert.hpp"
#include "FileSystem.hpp"
#include "Logger.hpp"
#include "Math/Vector.hpp"

using namespace Gadget;

static constexpr unsigned int gBaseFlags = 
	aiProcess_Triangulate
	| aiProcess_FlipUVs
	| aiProcess_JoinIdenticalVertices
	| aiProcess_GenSmoothNormals
	//| aiProcess_LimitBoneWeights // TODO: Re-add this for importing skeletal meshes
	| aiProcess_ImproveCacheLocality
	| aiProcess_RemoveRedundantMaterials
	| aiProcess_FindInvalidData
	| aiProcess_GenUVCoords
	| aiProcess_OptimizeMeshes
	| aiProcess_OptimizeGraph
	//| aiProcess_PopulateArmatureData // TODO: Re-add this for importing skeletal meshes
	| aiProcess_SortByPType;

#ifdef GADGET_BUILD_DEBUG
	static constexpr unsigned int gLoadFlags = gBaseFlags | aiProcess_ValidateDataStructure;
#else
	static constexpr unsigned int gLoadFlags = gBaseFlags;
#endif // GADGET_BUILD_DEBUG

static inline void ProcessMesh(const aiMesh* mesh, const aiMatrix4x4& transform, std::vector<MeshData>& outMeshes)
{
	GADGET_BASIC_ASSERT(mesh != nullptr);
	if (mesh == nullptr || !mesh->HasPositions() || !mesh->HasFaces())
	{
		return;
	}

	std::vector<Vertex> verts;
	std::vector<uint32_t> indices;

	verts.reserve(mesh->mNumVertices);
	indices.reserve(static_cast<size_t>(mesh->mNumFaces) * 3);

	const auto sourceVerts = std::span(mesh->mVertices, mesh->mNumVertices);
	const auto sourceNormals = mesh->HasNormals() ? std::span(mesh->mNormals, mesh->mNumVertices) : std::span<aiVector3D>();
	const auto sourceTexCoords = mesh->HasTextureCoords(0) ? std::span(mesh->mTextureCoords[0], mesh->mNumVertices) : std::span<aiVector3D>();

	GADGET_BASIC_ASSERT(!sourceVerts.empty());
	GADGET_BASIC_ASSERT(sourceNormals.empty() || sourceNormals.size() == sourceVerts.size());
	GADGET_BASIC_ASSERT(sourceTexCoords.empty() || sourceTexCoords.size() == sourceVerts.size());

	auto normalMatrix = aiMatrix3x3(transform);
	const bool hasValidNormalMatrix = normalMatrix.Determinant() != 0.0f;
	if (hasValidNormalMatrix)
	{
		normalMatrix.Inverse().Transpose();
	}

	for (size_t i = 0; i < sourceVerts.size(); i++)
	{
		const auto transformedPos = transform * sourceVerts[i];
		const auto pos = Vector3F(transformedPos.x, transformedPos.y, transformedPos.z);

		auto norm = Vector3F(0.0f, 0.0f, 1.0f);
		if (!sourceNormals.empty() && i < sourceNormals.size())
		{
			aiVector3D transformedNorm = sourceNormals[i];
			if (hasValidNormalMatrix)
			{
				transformedNorm = normalMatrix * transformedNorm;
			}

			transformedNorm.NormalizeSafe();
			if (Math::IsValidNumber(transformedNorm.x) && Math::IsValidNumber(transformedNorm.y) && Math::IsValidNumber(transformedNorm.z))
			{
				norm = Vector3F(transformedNorm.x, transformedNorm.y, transformedNorm.z);
			}
		}

		const auto& texCoord = !sourceTexCoords.empty() && i < sourceTexCoords.size() ? sourceTexCoords[i] : aiVector3D(0.0f, 0.0f, 0.0f);
		const auto tex = Vector2F(texCoord.x, texCoord.y);

		verts.emplace_back(pos, norm, tex);
	}

	const bool flipWinding = transform.Determinant() < 0.0f;
	const auto sourceFaces = std::span(mesh->mFaces, mesh->mNumFaces);
	for (const auto& face : sourceFaces)
	{
		if (face.mNumIndices != 3)
		{
			continue; // Skip non-triangular faces
		}

		const auto sourceIndices = std::span(face.mIndices, face.mNumIndices);
		if (flipWinding)
		{
			for (size_t i = sourceIndices.size(); i > 0; i--)
			{
				indices.push_back(sourceIndices[i - 1]);
			}
		}
		else
		{
			for (const auto& idx : sourceIndices)
			{
				indices.push_back(idx);
			}
		}
	}

	if (indices.empty())
	{
		return;
	}

	outMeshes.emplace_back(MeshData{ .vertices = std::move(verts), .indices = std::move(indices) });
}

static inline void ProcessNode(const aiNode* node, const aiScene* scene, const aiMatrix4x4& parentTransform, std::vector<MeshData>& outMeshes)
{
	GADGET_BASIC_ASSERT(node != nullptr);
	GADGET_BASIC_ASSERT(scene != nullptr);
	if (node == nullptr || scene == nullptr)
	{
		return;
	}

	const aiMatrix4x4 worldTransform = parentTransform * node->mTransformation;

	outMeshes.reserve(outMeshes.size() + node->mNumMeshes);

	const auto sourceMeshIndices = std::span(node->mMeshes, node->mNumMeshes);
	const auto sourceMeshes = std::span(scene->mMeshes, scene->mNumMeshes);
	for (const auto& meshIdx : sourceMeshIndices)
	{
		GADGET_BASIC_ASSERT(meshIdx < sourceMeshes.size());
		if (meshIdx >= sourceMeshes.size())
		{
			continue;
		}

		ProcessMesh(sourceMeshes[meshIdx], worldTransform, outMeshes);
	}

	const auto sourceChildren = std::span(node->mChildren, node->mNumChildren);
	for (const auto& child : sourceChildren)
	{
		GADGET_BASIC_ASSERT(child != nullptr);
		ProcessNode(child, scene, worldTransform, outMeshes);
	}
}

ModelData MeshLoader::LoadMeshFromFile(const std::filesystem::path& filePath)
{
	const auto filePathStr = filePath.string();

	GADGET_BASIC_ASSERT(!filePath.empty());
	if (!FileSystem::FileExists(filePath))
	{
		GADGET_LOG_WARNING("Tried to load mesh from an invalid file path: {}", filePathStr);
		return {};
	}

	Assimp::Importer importer;
	importer.SetPropertyInteger(AI_CONFIG_PP_SBP_REMOVE, aiPrimitiveType_POINT | aiPrimitiveType_LINE);
	const aiScene* scene = importer.ReadFile(filePathStr, gLoadFlags);
	if (scene == nullptr || static_cast<bool>(scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || scene->mRootNode == nullptr)
	{
		GADGET_LOG_ERROR("Assimp could not load model! Assimp Error: {}", importer.GetErrorString());
		return {};
	}

	ModelData model;
	ProcessNode(scene->mRootNode, scene, aiMatrix4x4(), model.meshes);
	return model;
}
