
using System;
using System.Collections.Generic;
using System.Linq;
using System.Reflection;

namespace OrionEngine
{
    public static class OEScriptManager
    {
        private static readonly Dictionary<ulong, OEGameScript> m_ActiveScripts = new();
        private static readonly HashSet<ulong> m_InitializedScripts = new();

        public static void Initialize()
        {
            Shutdown();

            m_ActiveScripts.Clear();
            m_InitializedScripts.Clear();
        }

        public static bool IsScriptAttached(ulong EntityID)
        {
            return m_ActiveScripts.ContainsKey(EntityID);
        }

        public static IEnumerable<ulong> GetAttachedEntityIDs()
        {
            return m_ActiveScripts.Keys.ToArray();
        }

        public static bool AttachScript(ulong EntityID, string ScriptPath)
        {
            if (EntityID == 0 || string.IsNullOrWhiteSpace(ScriptPath))
                return false;

            if (IsScriptAttached(EntityID))
                return true;

            if (!OEScriptCompiler.TryCompileScript(ScriptPath, out Type? ScriptType, out string Diagnostics))
            {
                Console.WriteLine(Diagnostics);
                return false;
            }

            OEGameScript Script;

            try
            {
                Script = (OEGameScript)Activator.CreateInstance(ScriptType!)!;
            }
            catch (Exception Exception)
            {
                Console.WriteLine(Exception.Message);
                return false;
            }

            m_ActiveScripts.Add(EntityID, Script);

            try
            {
                Script.WhenGameScriptCreated();

                Console.WriteLine("Script attached to entity: " + EntityID);

                if (Script.IsGameScriptInitialized)
                    m_InitializedScripts.Add(EntityID);
                else
                    m_ActiveScripts.Remove(EntityID);
            }
            catch (Exception Exception)
            {
                Console.WriteLine(Exception.Message);
                m_ActiveScripts.Remove(EntityID);
                return false;
            }

            return m_ActiveScripts.ContainsKey(EntityID);
        }

        public static void Update()
        {
            KeyValuePair<ulong, OEGameScript>[] Scripts = m_ActiveScripts.ToArray();

            foreach (KeyValuePair<ulong, OEGameScript> Entry in Scripts)
            {
                if (!m_InitializedScripts.Contains(Entry.Key))
                    continue;

                if (!m_ActiveScripts.ContainsKey(Entry.Key))
                    continue;

                try
                {
                    Entry.Value.UpdateLoop();
                }
                catch (Exception Exception)
                {
                    Console.WriteLine(Exception.Message);
                }
            }
        }

        public static bool DetachScript(ulong EntityID)
        {
            if (!m_ActiveScripts.TryGetValue(EntityID, out OEGameScript? Script))
                return false;

            if (m_InitializedScripts.Contains(EntityID))
            {
                try
                {
                    Script.WhenGameScriptDestroyed();
                }
                catch (Exception Exception)
                {
                    Console.WriteLine(Exception.Message);
                }
            }

            m_InitializedScripts.Remove(EntityID);
            m_ActiveScripts.Remove(EntityID);

            return true;
        }

        public static void Shutdown()
        {
            foreach (KeyValuePair<ulong, OEGameScript> Entry in m_ActiveScripts)
            {
                if (!m_InitializedScripts.Contains(Entry.Key))
                    continue;

                try
                {
                    Entry.Value.WhenGameScriptDestroyed();
                }
                catch (Exception Exception)
                {
                    Console.WriteLine(Exception.Message);
                }
            }

            m_ActiveScripts.Clear();
            m_InitializedScripts.Clear();
        }
        public static int GetAttachedEntityCount()
        {
            return m_ActiveScripts.Count;
        }
    }
}
