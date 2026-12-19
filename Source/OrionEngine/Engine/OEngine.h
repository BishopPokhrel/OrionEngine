#pragma once

#include <OrionEngine/OrionRenderer/ORRenderer.h>
#include <OrionEngine/OrionRenderer/SceneRenderer/ORSceneRenderer.h>
#include <OrionEngine/OrionRenderer/Platform/Window/GLFWWindow.h>
#include <OrionEngine/OrionRenderer/ORDefaultRendererResources.h>
#include <OrionEngine/OrionRenderer/ORFramebuffer.h>

#include <OrionEngine/Core/OEInputSystem.h>
#include <OrionEngine/Core/Scene/OEScene.h>
#include <OrionEngine/Core/OERef.h>
#include <OrionEngine/Core/AssetManagement/OEAssetManager.h>
#include <OrionEngine/Core/OEScriptingContext.h>
#include <OrionEngine/Core/OECore.h>
#include <OrionEngine/Core/DotNet/OEDotNetHostingLayer.h>

namespace OrionEngine
{
	class OE_ENGINE_API OEngine
	{
	public:

		OEngine()
		{ 
		}

		void OInitEngineSubsystems();
		void OShutdownEngineSubsystems();
		void OEngineShutdown(); // This function shuts down the engine; OShutdownEngineSystems simply shuts down the engine subsystems
		void OTick(float deltaTime);

		// Renderer functions
		void OBeginFrame();
		void OEndFrame();

		void Render();

		OEInputSystem* GetInputSystem() const noexcept { return m_InputSystem.get(); }
		OEScene* GetScene() const noexcept { return m_Scene.get(); }
		AssetManagement::OEAssetManager* GetAssetManager() { return m_AssetManager.get(); }

		OrionRenderer::ORRenderer* GetRenderer() const noexcept { return m_Renderer.get(); }

		Ref<OrionRenderer::ORFrameBuffer> GetFrameBuffer() const noexcept { return m_ViewportFramebuffer; }
		
		static OEScriptingContext* GetCurrentScriptingContext() noexcept;

	private:

		void UpdateScripts();

	private:

		Scope<OrionRenderer::ORRenderer> m_Renderer; 
		Scope<OEInputSystem> m_InputSystem;
		Scope<OEScene> m_Scene; // there will only be one scene 
		Scope<AssetManagement::OEAssetManager> m_AssetManager;

		Scope<OrionRenderer::ORSceneRenderer> m_SceneRenderer;
		Ref<OrionRenderer::ORFrameBuffer> m_ViewportFramebuffer;

		OEScriptingContext m_ScriptingContext;
		Scope<Scripting::OEDotNetHostingLayer> m_HostingLayer;

		bool m_ScriptingInitialized = false;

		static OEngine* s_Instance;
	};
}