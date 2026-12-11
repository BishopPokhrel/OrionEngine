#pragma once

#include <OrionEngine/Core/AssetManagement/OEAsset.h>
#include <OrionEngine/Core/OERef.h>
#include <OrionEngine/OrionRenderer/ORMesh.h>

#include <OrionEngine/Core/OECore.h>

namespace OrionEngine::AssetManagement
{
	class OE_ENGINE_API OEMesh : public OEAsset
	{
	public:

		explicit OEMesh(const Ref<OrionRenderer::ORMesh>& mesh);
		~OEMesh() = default;

		const Ref<OrionRenderer::ORMesh>& GetMesh() const noexcept { return m_Mesh; }
		
	private:

		Ref<OrionRenderer::ORMesh> m_Mesh;
	};
}
