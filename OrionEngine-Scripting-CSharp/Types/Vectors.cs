using System.Runtime.InteropServices;

namespace OrionEngine_Scripting_CSharp.Types
{
    [StructLayout(LayoutKind.Sequential)]
    public struct OEVector
    {
        public float X;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OEVector2
    {
        public float X;
        public float Y;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OEVector3
    {
        public float X;
        public float Y;
        public float Z;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OEVector4
    {
        public float X;
        public float Y;
        public float Z;
        public float A;
    }
}