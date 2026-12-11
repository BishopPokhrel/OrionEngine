using System.Runtime.InteropServices;

namespace OrionEngine
{
    public static class OEAssemblyBootstrap
    {
        [UnmanagedCallersOnly]
        public static void InitializeScripts()
        {
            OEScriptManager.Initialize();
        }

        [UnmanagedCallersOnly]
        public static void UpdateScripts()
        {
            OEScriptManager.Update();
        }

        [UnmanagedCallersOnly]
        public static void ShutdownScripts()
        {
            OEScriptManager.Shutdown();
        }
    }
}