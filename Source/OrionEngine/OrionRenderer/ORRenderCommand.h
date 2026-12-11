#pragma once

#include "ORRendererAPI.h"
#include "Platform/OpenGL/OpenGLRendererAPI.h"

#include <OrionEngine/Core/OERef.h>
#include <OrionEngine/Core/OECore.h>

namespace OrionEngine
{
    namespace OrionRenderer
    {
        class OE_ENGINE_API ORRenderCommand
        {
        public:
            static Scope<OpenGLRendererAPI> s_RendererAPI;

            static void ORInit()
            {
                if (!s_RendererAPI)
                    s_RendererAPI = CreateScope<OpenGLRendererAPI>();

                s_RendererAPI->Init();
            }

            static void Clear()
            {
                s_RendererAPI->Clear();
            }

            static void ClearDepth()
            {
                s_RendererAPI->ClearDepth();
            }

            static void SetViewport(int x, int y, int width, int height)
            {
                s_RendererAPI->SetViewport(x, y, width, height);
            }

            static void SetClearColor(float r, float g, float b, float a)
            {
                s_RendererAPI->SetClearColor(r, g, b, a);
            }

            static void DrawIndexed(uint32_t indexCount)
            {
                s_RendererAPI->DrawIndexed(indexCount);
            }

            static void DrawArrays(uint32_t vertexCount)
            {
                s_RendererAPI->DrawArrays(vertexCount);
            }

            static void SetDepthFunctionLessOrEqual()
            {
                s_RendererAPI->SetDepthFunctionLessOrEqual();
            }

            static void SetDepthFunctionLess()
            {
                s_RendererAPI->SetDepthFunctionLess();
            }
        };
    }
}