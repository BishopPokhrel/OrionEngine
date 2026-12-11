using OrionEngine_Scripting_CSharp.Components;
using OrionEngine_Scripting_CSharp.Native;
using OrionEngine_Scripting_CSharp.Types;

using System;

namespace OrionEngine_Scripting_CSharp.Core
{
    public static class OE
    {
        // SECTION CORE

        public static uint GetABIVersion()
        {
            return NativeMethods.GetABIVersion();
        }

        public static string GetEngineVersionNumber()
        {
            return NativeMethods.GetEngineVersionNumber();
        }

        // SECTION LOGGING

        public static void LogMessage(OELogLevel level, string message)
        {
            ArgumentException.ThrowIfNullOrEmpty(message);
            NativeMethods.LogMessage(level, message);
        }

        // SECTION ENTITY

        public static ulong CreateGameEntity(string name)
        {
            ArgumentException.ThrowIfNullOrEmpty(name);
            return NativeMethods.CreateGameEntity(name);
        }

        public static void DeleteGameEntity(ulong id)
        {
            NativeMethods.DeleteGameEntity(id);
        }

        public static ulong CopyGameEntity(ulong originalEntityID)
        {
            return NativeMethods.CopyGameEntity(originalEntityID);
        }

        public static ulong GetEntityIDByName(string name)
        {
            ArgumentException.ThrowIfNullOrEmpty(name);
            return NativeMethods.GetEntityIDByName(name);
        }

        public static bool GetEntityNameByID(ulong id, out string name)
        {
            const uint BufferSize = 256;

            byte[] buffer = new byte[BufferSize];

            bool success = NativeMethods.GetEntityNameByID(id, buffer, BufferSize);

            if (!success)
            {
                name = string.Empty;
                return false;
            }

            int nullTerminatorIndex = Array.IndexOf(buffer, (byte)'\0');
            int length = nullTerminatorIndex >= 0 ? nullTerminatorIndex : buffer.Length;

            name = System.Text.Encoding.UTF8.GetString(buffer, 0, length);
            return true;
        }

        public static void SetEntityName(ulong id, string newEntityName)
        {
            ArgumentException.ThrowIfNullOrEmpty(newEntityName);
            NativeMethods.SetEntityName(id, newEntityName);
        }

        public static bool IsGameEntityValid(ulong id)
        {
            return NativeMethods.IsGameEntityValid(id);
        }

        // SECTION COMPONENTS

        public static void AddTransformComponent(ulong entityID, OETransformComponent component)
        {
            NativeMethods.AddTransformComponent(entityID, component);
        }

        public static void DeleteTransformComponent(ulong entityID)
        {
            NativeMethods.DeleteTransformComponent(entityID);
        }

        public static void AddPhysicsComponent(ulong entityID, OEPhysicsComponent component)
        {
            NativeMethods.AddPhysicsComponent(entityID, component);
        }

        public static void DeletePhysicsComponent(ulong entityID)
        {
            NativeMethods.DeletePhysicsComponent(entityID);
        }

        public static void AddRenderableComponent(ulong entityID, OERenderableComponent component)
        {
            NativeMethods.AddRenderableComponent(entityID, component);
        }

        public static void DeleteRenderableComponent(ulong entityID)
        {
            NativeMethods.DeleteRenderableComponent(entityID);
        }

        public static void AddCameraComponent(ulong entityID, OECameraComponent component)
        {
            NativeMethods.AddCameraComponent(entityID, component);
        }

        public static void DeleteCameraComponent(ulong entityID)
        {
            NativeMethods.DeleteCameraComponent(entityID);
        }

        public static OETransformComponent GetTransformComponent(ulong id)
        {
            return NativeMethods.GetTransformComponent(id);
        }

        public static OEPhysicsComponent GetPhysicsComponent(ulong id)
        {
            return NativeMethods.GetPhysicsComponent(id);
        }

        public static OERenderableComponent GetRenderableComponent(ulong id)
        {
            return NativeMethods.GetRenderableComponent(id);
        }

        public static OECameraComponent GetCameraComponent(ulong id)
        {
            return NativeMethods.GetCameraComponent(id);
        }

        public static bool HasTransformComponent(ulong id)
        {
            return NativeMethods.HasTransformComponent(id);
        }

        public static bool HasPhysicsComponent(ulong id)
        {
            return NativeMethods.HasPhysicsComponent(id);
        }

        public static bool HasRenderableComponent(ulong id)
        {
            return NativeMethods.HasRenderableComponent(id);
        }

        public static bool HasCameraComponent(ulong id)
        {
            return NativeMethods.HasCameraComponent(id);
        }

        // SECTION ASSET MANAGEMENT

        public static ulong RegisterAsset(OEAssetType type, string assetPath)
        {
            ArgumentException.ThrowIfNullOrEmpty(assetPath);
            return NativeMethods.RegisterAsset(type, assetPath);
        }

        public static ulong LoadAsset(OEAssetType type, string assetPath)
        {
            ArgumentException.ThrowIfNullOrEmpty(assetPath);
            return NativeMethods.LoadAsset(type, assetPath);
        }

        public static bool GetAssetPath(ulong identifierHandle, out string assetPath)
        {
            const uint BufferSize = 1024;

            byte[] buffer = new byte[BufferSize];

            bool success = NativeMethods.GetAssetPath(identifierHandle, buffer, BufferSize);

            if (!success)
            {
                assetPath = string.Empty;
                return false;
            }

            int nullTerminatorIndex = Array.IndexOf(buffer, (byte)'\0');
            int length = nullTerminatorIndex >= 0 ? nullTerminatorIndex : buffer.Length;

            assetPath = System.Text.Encoding.UTF8.GetString(buffer, 0, length);
            return true;
        }

        public static ulong GetAssetIdentifierHandle(string assetPath)
        {
            ArgumentException.ThrowIfNullOrEmpty(assetPath);
            return NativeMethods.GetAssetIdentifierHandle(assetPath);
        }

        // SECTION TIME

        public static float GetDeltaTime()
        {
            return NativeMethods.GetDeltaTime();
        }

        public static double GetElapsedTime()
        {
            return NativeMethods.GetElapsedTime();
        }

        // SECTION INPUT

        public static bool IsKeyPressed(OEKeyCodes key)
        {
            return NativeMethods.IsKeyPressed(key);
        }

        public static bool IsKeyReleased(OEKeyCodes key)
        {
            return NativeMethods.IsKeyReleased(key);
        }

        public static bool IsKeyHeld(OEKeyCodes key)
        {
            return NativeMethods.IsKeyHeld(key);
        }

        public static bool IsMouseButtonPressed(OEMouseButton mouseButton)
        {
            return NativeMethods.IsMouseButtonPressed(mouseButton);
        }

        public static bool IsMouseButtonReleased(OEMouseButton mouseButton)
        {
            return NativeMethods.IsMouseButtonReleased(mouseButton);
        }

        public static bool IsMouseButtonHeld(OEMouseButton mouseButton)
        {
            return NativeMethods.IsMouseButtonHeld(mouseButton);
        }

        public static OEVector2 GetMousePosition()
        {
            return NativeMethods.GetMousePosition();
        }

        public static OEVector2 GetMouseDelta()
        {
            return NativeMethods.GetMouseDelta();
        }

        public static int GetScrollDelta()
        {
            return NativeMethods.GetScrollDelta();
        }
    }
}
