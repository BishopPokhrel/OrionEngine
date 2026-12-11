#include "OEEditorIconRenderer.h"

#include <OrionEngine/OS/Windows/WindowsOSAPI.h>

namespace OrionEngine::OrionEditor::EditorSpecificRendering
{
    OEEditorIconRenderer::~OEEditorIconRenderer()
    {
        Shutdown();
    }

    void OEEditorIconRenderer::LoadEditorIcon(const std::string& iconName)
    {
        if (m_IconTextures.contains(iconName))
            return;

        unsigned int width = 0;
        unsigned int height = 0;

        const std::filesystem::path iconPath = std::filesystem::path("../Assets/Icons") / (iconName + ".png");

        std::vector<unsigned char> pixels = OS::LoadWindowsImage(iconPath, width, height);

        if (pixels.empty() || width == 0 || height == 0)
            return;

        AssetManagement::OETextureData textureData;

        textureData.Width = width;
        textureData.Height = height;
        textureData.Channels = 4;
        textureData.IsImageHDR = false;
        textureData.PixelData = std::move(pixels);

        Ref<OrionRenderer::ORTexture> texture = OrionRenderer::ORTexture::CreateTexture(textureData);

        if (!texture)
            return;

        m_IconTextures.emplace(iconName, std::move(texture));
    }

    uintptr_t OEEditorIconRenderer::GetIcon(const std::string& iconName) const noexcept
    {
        const auto iterator = m_IconTextures.find(iconName);

        if (iterator == m_IconTextures.end())
            return 0;

        return iterator->second->GetNativeHandle();
    }

    void OEEditorIconRenderer::Shutdown() noexcept
    {
        m_IconTextures.clear();
    }
}