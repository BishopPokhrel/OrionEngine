#include "OEApplication.h"
#include "OELogging.h"
#include "OETime.h"

namespace OrionEngine
{
	bool OEApplication::EngineInit()
	{
		ORION_ENGINE_INFO("Orion Engine is initializing!");

		OETime::OETimeInit();

		// Intialize or create the window
		m_WindowProps.Width = 1280;
		m_WindowProps.Height = 800;
		m_WindowProps.Title = "Orion Engine";
		m_WindowProps.VSyncEnabled = true;
		m_Window = CreateScope<OrionRenderer::GLFWWindow>(m_WindowProps);

		m_OEngine = CreateScope<OEngine>();
		m_OEngine->OInitEngineSubsystems();
		
		m_ImGuiLayer.InitImGui(m_Window->GetNativeWindow());
		return true;
	}

	bool OEApplication::EngineRun(int width, int height, const char* title)
	{
		ORION_ENGINE_INFO("Orion Engine is running!");

		m_Running = true;

		while (m_Running && !m_Window->ShouldClose())
		{
			OETime::OETimeUpdate();
			float dt = OETime::OEGetDeltaTime();

			m_OEngine->OBeginFrame();
			m_OEngine->OTick(dt);
			m_OEngine->GetInputSystem()->Update(m_Window->GetNativeWindow());

			m_OEngine->GetRenderer()->SetViewport(0, 0, static_cast<int>(m_OEngine->GetFrameBuffer()->GetWidth()), static_cast<int>(m_OEngine->GetFrameBuffer()->GetHeight()));

			m_OEngine->GetFrameBuffer()->Bind();
			m_OEngine->Render();
			//m_ImGuiLayer.ShowViewportGrid(m_OEngine->GetScene());
			m_OEngine->GetFrameBuffer()->Unbind();

			m_ImGuiLayer.StartImGuiNewFrame();

			m_ImGuiLayer.CreateDockspace();
			m_ImGuiLayer.CreateMenuBar(m_OEngine->GetScene());

			m_ImGuiLayer.DrawViewport(m_OEngine->GetFrameBuffer(), m_OEngine->GetScene(), m_OEngine->GetAssetManager());

			m_ImGuiLayer.ShowSceneHierarchyPanel(m_OEngine->GetScene());
			m_ImGuiLayer.ShowDetailsPanel(m_OEngine->GetScene());
			m_ImGuiLayer.ShowSceneManagerPanel(m_OEngine->GetScene());
			m_ImGuiLayer.ShowCommandPanel(m_OEngine->GetScene());
			m_ImGuiLayer.ShowResourceBrowserPanel(m_OEngine->GetAssetManager(), m_OEngine->GetScene());
			m_ImGuiLayer.ShowEnvironmentDetailsPanel(m_OEngine->GetScene());
			m_ImGuiLayer.ShowConsolePanel();

			m_ImGuiLayer.RenderImGui();

			m_Window->OnUpdate();

			m_OEngine->OEndFrame();
		}
		return true;
	}

	bool OEApplication::EngineShutdown()
	{
		ORION_ENGINE_INFO("Orion Engine is shutting down!");
		
		m_ImGuiLayer.ShutdownImGui();
		m_OEngine->OShutdownEngineSubsystems(); // Shutdown the subsystems first
		m_OEngine->OEngineShutdown(); // Fully shut down the engine
		return true;
	}

	Scope<OEApplication> OEApplication::CreateApplication()
	{
		return CreateScope<OEApplication>();
	}
}
