#pragma once

#include <glm/glm.hpp>
#include <unordered_map>
#include <cstdint>

#include "OEGameEntity.h"

#include <OrionEngine/OrionRenderer/ORVertexArray.h>
#include <OrionEngine/OrionRenderer/ORShader.h>
#include <OrionEngine/OrionRenderer/ORMesh.h>
#include <OrionEngine/OrionRenderer/SceneRenderer/ORCamera.h>

#include <OrionEngine/Core/OERef.h>
#include <OrionEngine/Core/AssetManagement/OEAssetIdentifierHandle.h>
#include <OrionEngine/Core/AssetManagement/DefaultEngineAssetTypes/OEMaterial.h>
#include <OrionEngine/Core/OECore.h>

namespace OrionEngine
{
	namespace ECS
	{
		struct OE_ENGINE_API OETransformComponent
		{
			glm::vec3 Position{ 0.0f };
			glm::vec3 Rotation{ 0.0f };
			glm::vec3 Scale{ 1.0f };
		};

		struct OE_ENGINE_API OEPhysicsComponent
		{
			float Mass = 0.0f;
			glm::vec3 Velocity{ 0.0f };
			glm::vec3 Accleration{ 0.0f };
			bool IsStatic = true; // default
			float LinearDrag = 0.0f;
			float Radius = 0.0f;
		};

		struct OE_ENGINE_API OERenderableComponent
		{
			bool b_Visible = false;

			AssetManagement::OEAssetIdentifierHandle MeshIdentifierHandle = AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;
			AssetManagement::OEAssetIdentifierHandle MaterialIdentifierHandle = AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;

			Ref<OrionRenderer::ORShader> Shader;
			Ref<OrionRenderer::ORMesh> Mesh;
			Ref<AssetManagement::OEMaterial> Material;
		};

		struct OE_ENGINE_API OECameraComponent
		{
			OrionRenderer::ORCamera Camera;
			
			bool Primary = true;
			float NearClip = 0.1f;
			float FarClip = 1000.0f;

			OECameraComponent()
				: Camera(-10.0f, 10.0f, -10.0f, 10.0f) 
			{
			}
		};

		struct OE_ENGINE_API OEScriptComponent
		{
			AssetManagement::OEAssetIdentifierHandle ScriptIdentifierHandle = AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE;
			std::filesystem::path ScriptPath{};
		};

		template<typename OEComponentType>
		class OE_ENGINE_API OEComponentManager
		{
		public:

			OEComponentType AddComponent(OEGameEntityID gameEntityID, const OEComponentType& type) noexcept
			{
				m_OEComponents[gameEntityID] = type;
				return type;
			}

			void DeleteComponent(uint64_t id) noexcept
			{
				auto it = m_OEComponents.find(id);
				if (it != m_OEComponents.end())
				{
					m_OEComponents.erase(it);
				}
			}

			OEComponentType* GetComponent(uint64_t id)
			{
				auto it = m_OEComponents.find(id);
				return (it != m_OEComponents.end()) ? &it->second : nullptr;
			}

			const OEComponentType* GetComponent(uint64_t id) const
			{
				auto it = m_OEComponents.find(id);
				return (it != m_OEComponents.end()) ? &it->second : nullptr;
			}

			bool HasComponent(uint64_t id) const noexcept {
				return m_OEComponents.find(id) != m_OEComponents.end();
			}

			void Clear() noexcept { m_OEComponents.clear(); }

			const std::unordered_map<uint64_t, OEComponentType>& GetAllComponents() const noexcept { return m_OEComponents; }
			std::unordered_map<uint64_t, OEComponentType>& GetAllComponents() noexcept { return m_OEComponents; }

		private:

			std::unordered_map<uint64_t, OEComponentType> m_OEComponents;
			uint64_t m_NextOEComponentID;
		};
	}
} 