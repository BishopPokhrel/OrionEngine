#pragma once

#define OE_ABI_VERSION 1

#include <OrionEngine/Core/OECore.h>

namespace OrionEngine
{
    namespace ECS
    {
        class OEECSRegistry;
    }

    namespace AssetManagement
    {
        class OEAssetManager;
    }

    class OEInputSystem;

    struct OE_ENGINE_API OEScriptingContext
    {
        ECS::OEECSRegistry* Registry = nullptr;
        OEInputSystem* InputSystem = nullptr;
        AssetManagement::OEAssetManager* AssetManager = nullptr;
    };
}