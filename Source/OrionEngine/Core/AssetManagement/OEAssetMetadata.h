#pragma once

#include "OEAssetIdentifierHandle.h"

#include <filesystem>

#include <OrionEngine/Core/OECore.h>

namespace OrionEngine::AssetManagement
{
	enum class OE_ENGINE_API OEAssetType
	{
		None = 0,
		Mesh,
		Texture,
		Material,
		Shader, 
		Script
	};

	struct OE_ENGINE_API OEAssetMetadata
	{
		OEAssetIdentifierHandle IdentifierHandle = INVALID_ASSET_IDENTIFIER_HANDLE;
		OEAssetType Type = OEAssetType::None;
		std::filesystem::path Path;
	};
}