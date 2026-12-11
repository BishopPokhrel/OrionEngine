#pragma once

#include <OrionEngine/Core/OERef.h>
#include <OrionEngine/OrionRenderer/ORTexture.h>

#include <cstdint>
#include <string>
#include <unordered_map>

namespace OrionEngine::OrionEditor::EditorSpecificRendering
{
    class OEEditorIconRenderer
    {
    public:
        OEEditorIconRenderer() = default;
        ~OEEditorIconRenderer();

        void LoadEditorIcon(const std::string& iconName);

        uintptr_t GetIcon(const std::string& iconName) const noexcept;

        void Shutdown() noexcept;

    private:
        std::unordered_map<std::string, Ref<OrionRenderer::ORTexture>> m_IconTextures;
    };
}