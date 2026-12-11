#pragma once

#include <OrionEngine/Core/OERef.h>

#include "ORShader.h"
#include "ORVertexArray.h"
#include "ORMesh.h"

#include <OrionEngine/Core/AssetManagement/DefaultEngineAssetTypes/OEMaterial.h>
#include <OrionEngine/Core/OECore.h>

namespace OrionEngine::OrionRenderer
{
	class OE_ENGINE_API ORDefaultRendererResources
	{
	public:

		static void Initialize() noexcept;

		static const Ref<ORShader>& GetDefaultShader() noexcept;
		static const Ref<ORVertexArray>& GetDefaultVertexArray() noexcept;
		static const Ref<ORMesh>& GetDefaultMesh() noexcept; 
		static const Ref<AssetManagement::OEMaterial>& GetDefaultMaterial() noexcept;
		static const Ref<ORShader>& GetDefaultEnvironmentShader() noexcept;
		static const Ref<ORShader>& GetDefaultShadowDepthShader() noexcept;

		static void Shutdown() noexcept;

	private:

		inline static Ref<ORShader> s_DefaultShader;
		inline static Ref<ORVertexArray> s_DefaultVertexArray;
		inline static Ref<ORMesh> s_DefaultMesh;
		inline static Ref<AssetManagement::OEMaterial> s_DefaultMaterial;
		inline static Ref<ORShader> s_DefaultEnvironmentShader;
		inline static Ref<ORShader> s_DefaultShadowDepthShader;
	};
}