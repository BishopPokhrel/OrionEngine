#include "OEngine.h"

#include <OrionEngine/Core/OELogging.h>
#include <OrionEngine/Core/OEAssert.h>
#include <OrionEngine/Core/AssetManagement/AssetLoaders/OEMeshLoader.h>
#include <OrionEngine/Core/AssetManagement/AssetLoaders/OEMaterialLoader.h>
#include <OrionEngine/Core/AssetManagement/AssetLoaders/OETextureLoader.h>
#include <OrionEngine/Core/ECS/OEECSRegistry.h>

#include <algorithm>

namespace OrionEngine
{
	OEngine* OEngine::s_Instance = nullptr;

	void OEngine::OInitEngineSubsystems()
	{
		if (s_Instance != nullptr)
		{
			ORION_ENGINE_ERROR("An active OEngine instance already exists!");
			return;
		}

		s_Instance = this;

		m_Renderer = CreateScope<OrionRenderer::ORRenderer>();
		m_InputSystem = CreateScope<OEInputSystem>();
		m_AssetManager = CreateScope<AssetManagement::OEAssetManager>();
		m_Scene = CreateScope<OEScene>(m_AssetManager.get());
		m_HostingLayer = CreateScope<Scripting::OEDotNetHostingLayer>();

		OE_CORE_ASSERT(m_Renderer, "Renderer is null!");
		OE_CORE_ASSERT(m_InputSystem, "Input System is null!");
		OE_CORE_ASSERT(m_AssetManager, "Asset Manager is null!");
		OE_CORE_ASSERT(m_Scene, "Scene is null!");
		OE_CORE_ASSERT(m_HostingLayer, "Hosting layer is null!");

		m_Renderer->Init(OrionRenderer::ORGraphicsAPI::OpenGL);
		m_AssetManager->RegisterLoader(AssetManagement::OEAssetType::Mesh, CreateScope<AssetManagement::OEMeshLoader>());
		m_AssetManager->RegisterLoader(AssetManagement::OEAssetType::Material, CreateScope<AssetManagement::OEMaterialLoader>());
		m_AssetManager->RegisterLoader(AssetManagement::OEAssetType::Texture, CreateScope<AssetManagement::OETextureLoader>());

		const std::filesystem::path assemblyPath = "D:/dev/OrionEngine/x64/Release/OrionEngine-Scripting-CSharp.dll";

		if (!m_HostingLayer->LoadScriptFile(assemblyPath))
			ORION_ENGINE_ERROR("Failed to load script file at assembly path: ", assemblyPath.string());
		else if (!m_HostingLayer->InitializeScripts())
			ORION_ENGINE_ERROR("Failed to initialize scripts at assembly path: ", assemblyPath.string());
		else
			m_ScriptingInitialized = true;
		
		OrionRenderer::ORDefaultRendererResources::Initialize();

		m_Renderer->InitShadowMap(2048); 

		m_Scene->InitScene();

		m_ScriptingContext.InputSystem = m_InputSystem.get();
		m_ScriptingContext.Registry = &m_Scene->GetRegistry();
		m_ScriptingContext.AssetManager = m_AssetManager.get();

		m_SceneRenderer = CreateScope<OrionRenderer::ORSceneRenderer>(m_Renderer.get(), m_AssetManager.get());
		m_ViewportFramebuffer = OrionRenderer::ORFrameBuffer::CreateFrameBuffer(1280, 720, OrionRenderer::ORRenderer::GetGraphicsAPI());

		if (!m_SceneRenderer->RenderSceneEnvironment(m_Scene->GetEnvironment()))
			ORION_ENGINE_WARNING("IBL Generation failed!");

		ORION_ENGINE_INFO("Engine subsystems initialized!");
	}

	void OEngine::OShutdownEngineSubsystems()
	{
		OE_CORE_ASSERT(m_HostingLayer, "Hosting layer is null!");
		OE_CORE_ASSERT(m_Renderer, "Renderer is null!");

		m_SceneRenderer.reset();
		OrionRenderer::ORDefaultRendererResources::Shutdown();

		if (m_ScriptingInitialized)
		{
			m_HostingLayer->ShutdownScripts();
			m_ScriptingInitialized = false;
		}

		m_HostingLayer->ShutdownHostingLayer();
		m_Renderer->Shutdown();

		s_Instance = nullptr;
	}

	void OEngine::OEngineShutdown()
	{
		OShutdownEngineSubsystems();
		ORION_ENGINE_INFO("Engine has shutdown!"); // just log or something
	}

	// Private function
	void OEngine::UpdateScripts()
	{
		if (!m_ScriptingInitialized || !m_HostingLayer || !m_Scene) return;

		const std::vector<ECS::OEGameEntityID> CurrentEntityIDs = m_Scene->GetRegistry().GetAllEntityIDs();
		const std::vector<uint64_t> AttachedEntityIDs = m_HostingLayer->GetAttachedEntityIDs();

		for (uint64_t attachedEntityID : AttachedEntityIDs)
		{
			const ECS::OEGameEntityID entity = static_cast<ECS::OEGameEntityID>(attachedEntityID);

			if (std::find(CurrentEntityIDs.begin(), CurrentEntityIDs.end(), entity) == CurrentEntityIDs.end())
			{
				m_HostingLayer->DetachScript(attachedEntityID);
				continue;
			}

			if (!m_Scene->GetRegistry().HasComponent<ECS::OEScriptComponent>(entity))
			{
				m_HostingLayer->DetachScript(attachedEntityID);
				continue;
			}

			ECS::OEScriptComponent* comp = m_Scene->GetRegistry().GetComponent<ECS::OEScriptComponent>(entity);

			if (!comp || comp->ScriptPath.empty() || comp->ScriptIdentifierHandle == AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE)
				m_HostingLayer->DetachScript(attachedEntityID);
		}

		for (ECS::OEGameEntityID entity : CurrentEntityIDs)
		{
			if (!m_Scene->GetRegistry().HasComponent<ECS::OEScriptComponent>(entity)) 
				continue;

			ECS::OEScriptComponent* comp = m_Scene->GetRegistry().GetComponent<ECS::OEScriptComponent>(entity);

			if (!comp || comp->ScriptPath.empty() || comp->ScriptIdentifierHandle == AssetManagement::INVALID_ASSET_IDENTIFIER_HANDLE) 
				continue;

			if (m_HostingLayer->IsScriptAttached(entity))
				continue;

			if (!m_HostingLayer->AttachScript(entity, comp->ScriptPath))
				ORION_ENGINE_ERROR("Failed to attach script to entity ", m_Scene->GetRegistry().GetEntityNameByID(entity));
		}
	}


	void OEngine::OTick(float dt)
	{
		OE_CORE_ASSERT(m_Scene, "Scene is null!");
		OE_CORE_ASSERT(m_SceneRenderer, "Scene renderer is null!");
		OE_CORE_ASSERT(m_HostingLayer, "Hosting layer is null!");

		OEEnvironment& environment = m_Scene->GetEnvironment();

		if (environment.IsIBLDirty())
		{
			if (!m_SceneRenderer->RenderSceneEnvironment(environment))
				ORION_ENGINE_WARNING("IBL regeneration failed!");
		}

		if (m_ScriptingInitialized)
		{
			UpdateScripts();
			m_HostingLayer->UpdateScripts();
		}
	}
	
	void OEngine::OBeginFrame()
	{
		OE_CORE_ASSERT(m_Renderer, "Renderer is null!");
		// TODO: Implement ORRenderer:BeginFrame and call it here
	}

	void OEngine::OEndFrame()
	{
		OE_CORE_ASSERT(m_Renderer, "Renderer is null!");
		// TODO: Implement ORRenderer::EndFrame and call it here
	}

	void OEngine::Render()
	{
		OE_CORE_ASSERT(m_Renderer, "Renderer is null!");
		OE_CORE_ASSERT(m_SceneRenderer, "Scene renderer is null!");
		OE_CORE_ASSERT(m_ViewportFramebuffer, "Viewport framebuffer is null!");

		OrionRenderer::ORRenderCommand::SetClearColor(0.2f, 0.3f, 0.4f, 1.0F);

		OrionRenderer::ORRenderCommand::Clear();

		m_SceneRenderer->RenderScene(m_Scene->GetRegistry(), m_Scene->GetCurrentCamera(), m_Scene->GetEnvironment(), m_Scene->GetDirectionalLight(), m_Scene->GetCurrentCamera().GetViewProjection());
	}

	OEScriptingContext* OEngine::GetCurrentScriptingContext() noexcept
	{
		OE_CORE_ASSERT(s_Instance, "No active OEngine instance!");
		return &s_Instance->m_ScriptingContext;
	}
}
