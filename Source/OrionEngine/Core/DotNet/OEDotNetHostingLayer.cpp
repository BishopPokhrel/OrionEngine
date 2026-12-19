
#include "OEDotNetHostingLayer.h"

#include <nethost.h>
#include <hostfxr.h>
#include <coreclr_delegates.h>

#include <Windows.h>

#include <filesystem>
#include <string>

namespace OrionEngine::Scripting
{
	bool OEDotNetHostingLayer::InitializeHostingLayer(const std::filesystem::path& assemblyPath)
	{
		if (assemblyPath.empty() || !std::filesystem::is_regular_file(assemblyPath)) return false;
		if (m_HostFXRLibraryHandle && m_LoadAssemblyAndGetFunctionPointer) return true;

		ShutdownHostingLayer();

		wchar_t HostFXRPath[MAX_PATH] = {};
		size_t HostFXRPathSize = MAX_PATH;

		int Result = get_hostfxr_path(HostFXRPath, &HostFXRPathSize, nullptr);

		if (Result != 0 || HostFXRPathSize > MAX_PATH) return false;

		m_HostFXRLibraryHandle = LoadLibraryW(HostFXRPath);

		if (!m_HostFXRLibraryHandle) return false;

		m_InitializeForRuntimeConfig = reinterpret_cast<hostfxr_initialize_for_runtime_config_fn>(GetProcAddress(static_cast<HMODULE>(m_HostFXRLibraryHandle), "hostfxr_initialize_for_runtime_config"));
		m_GetRuntimeDelegate = reinterpret_cast<hostfxr_get_runtime_delegate_fn>(GetProcAddress(static_cast<HMODULE>(m_HostFXRLibraryHandle), "hostfxr_get_runtime_delegate"));
		m_Close = reinterpret_cast<hostfxr_close_fn>(GetProcAddress(static_cast<HMODULE>(m_HostFXRLibraryHandle), "hostfxr_close"));

		if (!m_InitializeForRuntimeConfig || !m_GetRuntimeDelegate || !m_Close)
		{
			ShutdownHostingLayer();
			return false;
		}

		const std::filesystem::path RuntimeConfigPath = assemblyPath.parent_path() / "OrionEngine-Scripting-CSharp.runtimeconfig.json";

		if (!std::filesystem::is_regular_file(RuntimeConfigPath))
		{
			ShutdownHostingLayer();
			return false;
		}

		Result = m_InitializeForRuntimeConfig(RuntimeConfigPath.c_str(), nullptr, &m_HostingContext);

		if (Result < 0 || !m_HostingContext)
		{
			ShutdownHostingLayer();
			return false;
		}

		void* RuntimeDelegate = nullptr;

		Result = m_GetRuntimeDelegate(m_HostingContext, hdt_load_assembly_and_get_function_pointer, &RuntimeDelegate);

		if (Result < 0 || !RuntimeDelegate)
		{
			ShutdownHostingLayer();
			return false;
		}

		m_LoadAssemblyAndGetFunctionPointer = reinterpret_cast<load_assembly_and_get_function_pointer_fn>(RuntimeDelegate);

		return true;
	}

	void OEDotNetHostingLayer::ShutdownHostingLayer()
	{
		if (m_HostingContext && m_Close)
		{
			m_Close(m_HostingContext);
			m_HostingContext = nullptr;
		}

		if (m_HostFXRLibraryHandle)
		{
			FreeLibrary(static_cast<HMODULE>(m_HostFXRLibraryHandle));
			m_HostFXRLibraryHandle = nullptr;
		}

		m_InitializeForRuntimeConfig = nullptr;
		m_GetRuntimeDelegate = nullptr;
		m_LoadAssemblyAndGetFunctionPointer = nullptr;
		m_Close = nullptr;

		m_InitializeScripts = nullptr;
		m_UpdateScripts = nullptr;
		m_ShutdownScripts = nullptr;

		m_IsScriptAttached = nullptr;
		m_AttachScript = nullptr;
		m_DetachScript = nullptr;

		m_GetAttachedEntityIDs = nullptr;
		m_GetAttachedEntityCount = nullptr;
	}

	bool OEDotNetHostingLayer::LoadScriptFile(const std::filesystem::path& path)
	{
		m_InitializeScripts = nullptr;
		m_UpdateScripts = nullptr;
		m_ShutdownScripts = nullptr;

		m_IsScriptAttached = nullptr;
		m_AttachScript = nullptr;
		m_DetachScript = nullptr;

		m_GetAttachedEntityIDs = nullptr;
		m_GetAttachedEntityCount = nullptr;

		if (path.empty() || !std::filesystem::is_regular_file(path)) return false;

		if (!m_LoadAssemblyAndGetFunctionPointer)
		{
			if (!InitializeHostingLayer(path)) return false;
		}

		const std::wstring AssemblyPath = path.wstring();

		const wchar_t* TypeName = L"OrionEngine.OEAssemblyBootstrap, OrionEngine-Scripting-CSharp";

		const wchar_t* InitMethodName = L"InitializeScripts";
		const wchar_t* UpdateMethodName = L"UpdateScripts";
		const wchar_t* ShutdownMethodName = L"ShutdownScripts";

		const wchar_t* IsScriptAttachedMethodName = L"IsScriptAttached";
		const wchar_t* AttachScriptMethodName = L"AttachScript";
		const wchar_t* DetachScriptMethodName = L"DetachScript";

		const wchar_t* GetAttachedEntityIDsMethodName = L"GetAttachedEntityIDs";
		const wchar_t* GetAttachedEntityCountMethodName = L"GetAttachedEntityCount";

		if (AssemblyPath.empty()) return false;

		HRESULT InitScriptResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, InitMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_InitializeScripts));
		HRESULT UpdateScriptResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, UpdateMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_UpdateScripts));
		HRESULT ShutdownScriptResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, ShutdownMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_ShutdownScripts));

		HRESULT IsScriptAttachedResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, IsScriptAttachedMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_IsScriptAttached));
		HRESULT AttachScriptResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, AttachScriptMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_AttachScript));
		HRESULT DetachScriptResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, DetachScriptMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_DetachScript));

		HRESULT GetAttachedEntityIDResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, GetAttachedEntityIDsMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_GetAttachedEntityIDs));
		HRESULT GetAttachedEntityCountResult = m_LoadAssemblyAndGetFunctionPointer(AssemblyPath.c_str(), TypeName, GetAttachedEntityCountMethodName, UNMANAGEDCALLERSONLY_METHOD, nullptr, reinterpret_cast<void**>(&m_GetAttachedEntityCount));

		if (InitScriptResult < 0 || UpdateScriptResult < 0 || ShutdownScriptResult < 0 || IsScriptAttachedResult < 0 || AttachScriptResult < 0 || DetachScriptResult < 0 || 
			!m_InitializeScripts || !m_UpdateScripts || !m_ShutdownScripts || !m_IsScriptAttached || !m_AttachScript || !m_DetachScript || GetAttachedEntityIDResult < 0 || 
			GetAttachedEntityCountResult < 0 || !m_GetAttachedEntityCount || !m_GetAttachedEntityIDs)
		{
			m_InitializeScripts = nullptr;
			m_UpdateScripts = nullptr;
			m_ShutdownScripts = nullptr;

			m_IsScriptAttached = nullptr;
			m_AttachScript = nullptr;
			m_DetachScript = nullptr;

			m_GetAttachedEntityCount = nullptr;
			m_GetAttachedEntityIDs = nullptr;
			return false;
		}

		return true;
	}

	bool OEDotNetHostingLayer::InitializeScripts()
	{
		if (!m_InitializeScripts) return false;

		m_InitializeScripts();

		return true;
	}

	bool OEDotNetHostingLayer::UpdateScripts()
	{
		if (!m_UpdateScripts) return false;

		m_UpdateScripts();

		return true;
	}

	bool OEDotNetHostingLayer::ShutdownScripts()
	{
		if (!m_ShutdownScripts) return false;

		m_ShutdownScripts();

		return true;
	}

	bool OEDotNetHostingLayer::IsScriptAttached(uint64_t entityID)
	{
		if (!m_IsScriptAttached) return false;

		return m_IsScriptAttached(entityID) != 0;
	}

	bool OEDotNetHostingLayer::AttachScript(uint64_t entityID, const std::filesystem::path& scriptPath)
	{
		if (!m_AttachScript || entityID == 0 || scriptPath.empty()) return false;

		const std::wstring ScriptPath = scriptPath.wstring();

		if (ScriptPath.empty()) return false;

		return m_AttachScript(entityID, ScriptPath.c_str()) != 0;
	}

	bool OEDotNetHostingLayer::DetachScript(uint64_t entityID)
	{
		if (!m_DetachScript) return false;

		return m_DetachScript(entityID) != 0;
	}

	std::vector<uint64_t> OEDotNetHostingLayer::GetAttachedEntityIDs()
	{
		if (!m_GetAttachedEntityCount || !m_GetAttachedEntityIDs)
			return {};

		const int32_t BufferCapacity = m_GetAttachedEntityCount();

		if (BufferCapacity <= 0)
			return {};

		std::vector<uint64_t> EntityIDs(static_cast<size_t>(BufferCapacity));

		const int32_t Count = m_GetAttachedEntityIDs(EntityIDs.data(), BufferCapacity);

		if (Count < 0 || Count > BufferCapacity)
			return {};

		EntityIDs.resize(static_cast<size_t>(Count));

		return EntityIDs;
	}
}
