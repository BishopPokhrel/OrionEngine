#pragma once

#include <OrionEngine/Core/OERef.h>

#include <OrionEngine/Core/OECore.h>

namespace OrionEngine::OrionRenderer
{
	// Forward declare classes
	class ORTexture;
	class ORCubemap;

	struct OE_ENGINE_API ORIBLData
	{
		Ref<ORCubemap> EnvironmentCubemap;
		Ref<ORCubemap> IrradianceCubemap;
		Ref<ORCubemap> PrefilteredCubemap;

		Ref<ORTexture> BRDFLUT;
		Ref<ORTexture> EnvironmentTexture;
	};
}