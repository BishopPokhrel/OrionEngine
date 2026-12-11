using System.Runtime.InteropServices;

namespace OrionEngine_Scripting_CSharp.Types
{
    [StructLayout(LayoutKind.Sequential)]
    public struct OEGameEntityID
    {
        public ulong Value;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OEAssetIdentifierHandle
    {
        public ulong Value;
    }
}