#pragma once

#include <filesystem>

#include <hostfxr.h>
#include <coreclr_delegates.h>

#include <OrionEngine/Core/OECore.h>

namespace OrionEngine::Scripting
{
	using OEScriptBootstrapFunction = void(CORECLR_DELEGATE_CALLTYPE*)();

	class OE_ENGINE_API OEDotNetHostingLayer
	{
	public:

		OEDotNetHostingLayer() = default;
		~OEDotNetHostingLayer() = default;

		bool InitializeHostingLayer(const std::filesystem::path& assemblyPath);
		void ShutdownHostingLayer();

		bool LoadScriptFile(const std::filesystem::path& path);

		bool InitializeScripts();
		bool UpdateScripts();
		bool ShutdownScripts();

	private:

		void* m_HostFXRLibraryHandle = nullptr;

		hostfxr_initialize_for_runtime_config_fn m_InitializeForRuntimeConfig = nullptr;
		hostfxr_get_runtime_delegate_fn m_GetRuntimeDelegate = nullptr;
		hostfxr_close_fn m_Close = nullptr;

		hostfxr_handle m_HostingContext = nullptr;

		load_assembly_and_get_function_pointer_fn m_LoadAssemblyAndGetFunctionPointer = nullptr;

		OEScriptBootstrapFunction m_InitializeScripts = nullptr;
		OEScriptBootstrapFunction m_UpdateScripts = nullptr;
		OEScriptBootstrapFunction m_ShutdownScripts = nullptr;
	};
}