using System;
using System.Linq;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

namespace OrionEngine
{
    public static class OEAssemblyBootstrap
    {
        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static void InitializeScripts()
        {
            OEScriptManager.Initialize();
        }

        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static void UpdateScripts()
        {
            OEScriptManager.Update();
        }

        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static void ShutdownScripts()
        {
            OEScriptManager.Shutdown();
        }

        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static int IsScriptAttached(ulong EntityID)
        {
            return OEScriptManager.IsScriptAttached(EntityID) ? 1 : 0;
        }

        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static int AttachScript(ulong EntityID, IntPtr ScriptPath)
        {
            try
            {
                if (ScriptPath == IntPtr.Zero)
                    return 0;

                string? Path = Marshal.PtrToStringUni(ScriptPath);

                if (string.IsNullOrWhiteSpace(Path))
                    return 0;

                return OEScriptManager.AttachScript(EntityID, Path) ? 1 : 0;
            }
            catch (Exception Exception)
            {
                Console.WriteLine(Exception.ToString());
                return 0;
            }
        }

        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static int DetachScript(ulong EntityID)
        {
            return OEScriptManager.DetachScript(EntityID) ? 1 : 0;
        }

        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static int GetAttachedEntityCount()
        {
            return OEScriptManager.GetAttachedEntityCount();
        }

        [UnmanagedCallersOnly(CallConvs = new[] { typeof(CallConvCdecl) })]
        public static int GetAttachedEntityIDs(IntPtr Buffer, int BufferCapacity)
        {
            if (Buffer == IntPtr.Zero || BufferCapacity <= 0)
                return 0;

            ulong[] EntityIDs = OEScriptManager.GetAttachedEntityIDs().ToArray();

            int Count = Math.Min(EntityIDs.Length, BufferCapacity);

            for (int i = 0; i < Count; i++)
                Marshal.WriteInt64(Buffer, i * sizeof(ulong), unchecked((long)EntityIDs[i]));

            return Count;
        }
    }
}
