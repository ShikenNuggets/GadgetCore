#pragma once

#include <filesystem>

#include "MeshData.hpp"

namespace Gadget::MeshLoader
{
	ModelData LoadMeshFromFile(const std::filesystem::path& filePath);
}
