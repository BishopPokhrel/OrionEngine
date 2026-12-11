using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;

namespace OrionEngine
{
    public static class OEScriptManager
    {
        private static readonly List<OEGameScript> m_ActiveScripts = new();
        private static readonly HashSet<OEGameScript> m_InitializedScripts = new();

        public static void Initialize()
        {
            m_ActiveScripts.Clear();
            m_InitializedScripts.Clear();

            Assembly[] Assemblies = AppDomain.CurrentDomain.GetAssemblies();

            foreach (Assembly Assembly in Assemblies)
            {
                Type[] ScriptTypes;

                try
                {
                    ScriptTypes = Assembly.GetTypes();
                }
                catch (ReflectionTypeLoadException Exception)
                {
                    ScriptTypes = Exception.Types
                        .Where(Type => Type != null)
                        .ToArray()!;
                }

                foreach (Type ScriptType in ScriptTypes)
                {
                    if (ScriptType.IsAbstract || ScriptType.IsInterface || !typeof(OEGameScript).IsAssignableFrom(ScriptType))
                    {
                        continue;
                    }

                    if (ScriptType.GetConstructor(Type.EmptyTypes) == null)
                        continue;

                    OEGameScript Script;

                    try
                    {
                        Script = (OEGameScript)Activator.CreateInstance(ScriptType)!;
                    }
                    catch
                    {
                        continue;
                    }

                    m_ActiveScripts.Add(Script);

                    try
                    {
                        Script.WhenGameScriptCreated();

                        if (Script.IsGameScriptInitialized)
                            m_InitializedScripts.Add(Script);
                    }
                    catch
                    {
                        // Script initialization failed.
                    }
                }
            }
        }

        public static void Update()
        {
            foreach (OEGameScript Script in m_ActiveScripts)
            {
                if (!m_InitializedScripts.Contains(Script))
                    continue;

                Script.UpdateLoop();
            }
        }

        public static void Shutdown()
        {
            foreach (OEGameScript Script in m_ActiveScripts)
            {
                if (!m_InitializedScripts.Contains(Script))
                    continue;

                try
                {
                    Script.WhenGameScriptDestroyed();
                }
                catch
                {
                    // Script destruction failed.
                }
            }

            m_ActiveScripts.Clear();
            m_InitializedScripts.Clear();
        }
    }
}
