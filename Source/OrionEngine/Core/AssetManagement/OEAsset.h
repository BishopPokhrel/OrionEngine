#pragma once

#include "OEAssetMetadata.h"

#include <OrionEngine/Core/OECore.h>

namespace OrionEngine::AssetManagement
{
	// Base class for all engine assets
	class OE_ENGINE_API OEAsset
	{
	public:

		virtual ~OEAsset() noexcept = default;
		virtual void SetAssetMetadata(const OEAssetMetadata& metadata) noexcept {}

	};
}