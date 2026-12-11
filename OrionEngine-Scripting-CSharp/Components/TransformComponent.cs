using System.Runtime.InteropServices;
using OrionEngine_Scripting_CSharp.Types;

namespace OrionEngine_Scripting_CSharp.Components
{
    [StructLayout(LayoutKind.Sequential)]
    public struct OECameraValues
    {
        public float Left;
        public float Right;
        public float Top;
        public float Bottom;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OETransformComponent
    {
        public OEVector3 Position;
        public OEVector3 Rotation;
        public OEVector3 Scale;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OEPhysicsComponent
    {
        public float Mass;
        public OEVector3 Velocity;
        public OEVector3 Acceleration;

        [MarshalAs(UnmanagedType.I1)]
        public bool IsStatic;
        public float LinearDrag;
        public float Radius;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OERenderableComponent
    {
        [MarshalAs(UnmanagedType.I1)]
        public bool Visible;
        public OEAssetIdentifierHandle MeshIdentifierHandle;
        public OEAssetIdentifierHandle MaterialIdentifierHandle;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct OECameraComponent
    {
        public OECameraValues Camera;

        [MarshalAs(UnmanagedType.I1)]
        public bool Primary;
        public float NearClip;
        public float FarClip;
    }
}