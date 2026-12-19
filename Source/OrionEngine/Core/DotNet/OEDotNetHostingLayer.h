#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

#include <hostfxr.h>
#include <coreclr_delegates.h>

#include <OrionEngine/Core/OECore.h>

namespace OrionEngine::Scripting
{
	using OEScriptBootstrapFunction = void(CORECLR_DELEGATE_CALLTYPE*)();
	using OEIsScriptAttachedFunction = int32_t(CORECLR_DELEGATE_CALLTYPE*)(uint64_t);
	using OEAttachScriptFunction = int32_t(CORECLR_DELEGATE_CALLTYPE*)(uint64_t, const wchar_t*);
	using OEDetachScriptFunction = int32_t(CORECLR_DELEGATE_CALLTYPE*)(uint64_t);
	using OEGetAttachedEntityIDsFunction = int32_t(CORECLR_DELEGATE_CALLTYPE*)(uint64_t*, int32_t);
	using OEGetAttachedEntityCountFunction = int32_t(CORECLR_DELEGATE_CALLTYPE*)();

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

		bool IsScriptAttached(uint64_t entityID);
		bool AttachScript(uint64_t entityID, const std::filesystem::path& scriptPath);
		bool DetachScript(uint64_t entityID);

		std::vector<uint64_t> GetAttachedEntityIDs();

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

		OEIsScriptAttachedFunction m_IsScriptAttached = nullptr;
		OEAttachScriptFunction m_AttachScript = nullptr;
		OEDetachScriptFunction m_DetachScript = nullptr;
		OEGetAttachedEntityIDsFunction m_GetAttachedEntityIDs = nullptr;
		OEGetAttachedEntityCountFunction m_GetAttachedEntityCount = nullptr;
	};
}
