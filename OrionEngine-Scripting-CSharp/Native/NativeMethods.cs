using OrionEngine_Scripting_CSharp.Types;
using OrionEngine_Scripting_CSharp.Components;
using System.Runtime.InteropServices;

namespace OrionEngine_Scripting_CSharp.Native
{
    internal static class NativeMethods
    {
        private const string LibraryName = "OrionEngine-Scripting.dll";

        // SECTION CORE

        [DllImport(LibraryName, EntryPoint = "GetABIVersion", CallingConvention = CallingConvention.Cdecl)]
        internal static extern uint GetABIVersion();

        [DllImport(LibraryName, EntryPoint = "GetEngineVersionNumber", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.LPUTF8Str)]
        internal static extern string GetEngineVersionNumber();

        // SECTION LOGGING

        [DllImport(LibraryName, EntryPoint = "LogMessage", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void LogMessage(OELogLevel level, [MarshalAs(UnmanagedType.LPUTF8Str)] string message);

        // SECTION ENTITY

        [DllImport(LibraryName, EntryPoint = "CreateGameEntity", CallingConvention = CallingConvention.Cdecl)]
        internal static extern ulong CreateGameEntity([MarshalAs(UnmanagedType.LPUTF8Str)] string name);

        [DllImport(LibraryName, EntryPoint = "DeleteGameEntity", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void DeleteGameEntity(ulong id);

        [DllImport(LibraryName, EntryPoint = "CopyGameEntity", CallingConvention = CallingConvention.Cdecl)]
        internal static extern ulong CopyGameEntity(ulong originalEntityID);

        [DllImport(LibraryName, EntryPoint = "GetEntityIDByName", CallingConvention = CallingConvention.Cdecl)]
        internal static extern ulong GetEntityIDByName([MarshalAs(UnmanagedType.LPUTF8Str)] string name);

        [DllImport(LibraryName, EntryPoint = "GetEntityNameByID", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool GetEntityNameByID(ulong id, [Out, MarshalAs(UnmanagedType.LPArray, SizeParamIndex = 2)] byte[] buffer, uint bufferSize);

        [DllImport(LibraryName, EntryPoint = "SetEntityName", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void SetEntityName(ulong id, [MarshalAs(UnmanagedType.LPUTF8Str)] string newEntityName);

        [DllImport(LibraryName, EntryPoint = "IsGameEntityValid", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool IsGameEntityValid(ulong id);

        // SECTION COMPONENTS

        [DllImport(LibraryName, EntryPoint = "AddTransformComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void AddTransformComponent(ulong entityID, OETransformComponent component);

        [DllImport(LibraryName, EntryPoint = "DeleteTransformComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void DeleteTransformComponent(ulong entityID);

        [DllImport(LibraryName, EntryPoint = "AddPhysicsComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void AddPhysicsComponent(ulong entityID, OEPhysicsComponent component);

        [DllImport(LibraryName, EntryPoint = "DeletePhysicsComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void DeletePhysicsComponent(ulong entityID);

        [DllImport(LibraryName, EntryPoint = "AddRenderableComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void AddRenderableComponent(ulong entityID, OERenderableComponent component);

        [DllImport(LibraryName, EntryPoint = "DeleteRenderableComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void DeleteRenderableComponent(ulong entityID);

        [DllImport(LibraryName, EntryPoint = "AddCameraComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void AddCameraComponent(ulong entityID, OECameraComponent component);

        [DllImport(LibraryName, EntryPoint = "DeleteCameraComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern void DeleteCameraComponent(ulong entityID);

        [DllImport(LibraryName, EntryPoint = "GetTransformComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern OETransformComponent GetTransformComponent(ulong id);

        [DllImport(LibraryName, EntryPoint = "GetPhysicsComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern OEPhysicsComponent GetPhysicsComponent(ulong id);

        [DllImport(LibraryName, EntryPoint = "GetRenderableComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern OERenderableComponent GetRenderableComponent(ulong id);

        [DllImport(LibraryName, EntryPoint = "GetCameraComponent", CallingConvention = CallingConvention.Cdecl)]
        internal static extern OECameraComponent GetCameraComponent(ulong id);

        [DllImport(LibraryName, EntryPoint = "HasTransformComponent", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool HasTransformComponent(ulong id);

        [DllImport(LibraryName, EntryPoint = "HasPhysicsComponent", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool HasPhysicsComponent(ulong id);

        [DllImport(LibraryName, EntryPoint = "HasRenderableComponent", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool HasRenderableComponent(ulong id);

        [DllImport(LibraryName, EntryPoint = "HasCameraComponent", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool HasCameraComponent(ulong id);

        // SECTION ASSET MANAGEMENT

        [DllImport(LibraryName, EntryPoint = "RegisterAsset", CallingConvention = CallingConvention.Cdecl)]
        internal static extern ulong RegisterAsset(OEAssetType type, [MarshalAs(UnmanagedType.LPUTF8Str)] string assetPath);

        [DllImport(LibraryName, EntryPoint = "LoadAsset", CallingConvention = CallingConvention.Cdecl)]
        internal static extern ulong LoadAsset(OEAssetType type, [MarshalAs(UnmanagedType.LPUTF8Str)] string assetPath);

        [DllImport(LibraryName, EntryPoint = "GetAssetPath", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool GetAssetPath(ulong identifierHandle, [Out, MarshalAs(UnmanagedType.LPArray, SizeParamIndex = 2)] byte[] buffer, uint bufferSize);

        [DllImport(LibraryName, EntryPoint = "GetAssetIdentifierHandle", CallingConvention = CallingConvention.Cdecl)]
        internal static extern ulong GetAssetIdentifierHandle([MarshalAs(UnmanagedType.LPUTF8Str)] string assetPath);

        // SECTION TIME

        [DllImport(LibraryName, EntryPoint = "GetDeltaTime", CallingConvention = CallingConvention.Cdecl)]
        internal static extern float GetDeltaTime();

        [DllImport(LibraryName, EntryPoint = "GetElapsedTime", CallingConvention = CallingConvention.Cdecl)]
        internal static extern double GetElapsedTime();

        // SECTION INPUT

        [DllImport(LibraryName, EntryPoint = "IsKeyPressed", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool IsKeyPressed(OEKeyCodes key);

        [DllImport(LibraryName, EntryPoint = "IsKeyReleased", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool IsKeyReleased(OEKeyCodes key);

        [DllImport(LibraryName, EntryPoint = "IsKeyHeld", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool IsKeyHeld(OEKeyCodes key);

        [DllImport(LibraryName, EntryPoint = "IsMouseButtonPressed", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool IsMouseButtonPressed(OEMouseButton mouseButton);

        [DllImport(LibraryName, EntryPoint = "IsMouseButtonReleased", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool IsMouseButtonReleased(OEMouseButton mouseButton);

        [DllImport(LibraryName, EntryPoint = "IsMouseButtonHeld", CallingConvention = CallingConvention.Cdecl)]
        [return: MarshalAs(UnmanagedType.I1)]
        internal static extern bool IsMouseButtonHeld(OEMouseButton mouseButton);

        [DllImport(LibraryName, EntryPoint = "GetMousePosition", CallingConvention = CallingConvention.Cdecl)]
        internal static extern OEVector2 GetMousePosition();

        [DllImport(LibraryName, EntryPoint = "GetMouseDelta", CallingConvention = CallingConvention.Cdecl)]
        internal static extern OEVector2 GetMouseDelta();

        [DllImport(LibraryName, EntryPoint = "GetScrollDelta", CallingConvention = CallingConvention.Cdecl)]
        internal static extern int GetScrollDelta();
    }
}
