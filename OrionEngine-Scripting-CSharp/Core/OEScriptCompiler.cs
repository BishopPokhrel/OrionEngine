
using System;
using System.IO;
using System.Linq;
using System.Text;
using System.Reflection;
using System.Collections.Generic;
using System.Runtime.Loader;

using Microsoft.CodeAnalysis;
using Microsoft.CodeAnalysis.CSharp;
using Microsoft.CodeAnalysis.Emit;
using Microsoft.CodeAnalysis.Text;

namespace OrionEngine
{
    public static class OEScriptCompiler
    {
        public static bool TryCompileScript(string ScriptPath, out Type? ScriptType, out string Diagnostics)
        {
            ScriptType = null;
            Diagnostics = string.Empty;

            if (string.IsNullOrWhiteSpace(ScriptPath) || !File.Exists(ScriptPath))
            {
                Diagnostics = "Script file does not exist.";
                return false;
            }

            string SourceCode;

            try
            {
                SourceCode = File.ReadAllText(ScriptPath);
            }
            catch (Exception Exception)
            {
                Diagnostics = Exception.Message;
                return false;
            }

            string? TrustedAssemblies = AppContext.GetData("TRUSTED_PLATFORM_ASSEMBLIES") as string;

            if (string.IsNullOrEmpty(TrustedAssemblies))
            {
                Diagnostics = "Unable to retrieve .NET reference assemblies.";
                return false;
            }

            HashSet<string> ReferencePaths = TrustedAssemblies
                .Split(Path.PathSeparator)
                .ToHashSet(StringComparer.OrdinalIgnoreCase);

            string ScriptingAssemblyPath = typeof(OEGameScript).Assembly.Location;

            if (!string.IsNullOrEmpty(ScriptingAssemblyPath))
                ReferencePaths.Add(ScriptingAssemblyPath);

            List<MetadataReference> References = new();

            foreach (string ReferencePath in ReferencePaths)
                References.Add(MetadataReference.CreateFromFile(ReferencePath));

            SyntaxTree SyntaxTree = CSharpSyntaxTree.ParseText(
                SourceText.From(SourceCode, Encoding.UTF8),
                new CSharpParseOptions(LanguageVersion.Latest),
                ScriptPath);

            CSharpCompilation Compilation = CSharpCompilation.Create(
                $"OEGameScript_{Guid.NewGuid():N}",
                new[] { SyntaxTree },
                References,
                new CSharpCompilationOptions(OutputKind.DynamicallyLinkedLibrary));

            using MemoryStream AssemblyStream = new();
            using MemoryStream PdbStream = new();

            EmitOptions EmitOptions = new(
                debugInformationFormat: DebugInformationFormat.PortablePdb);

            EmitResult emitResult = Compilation.Emit(
                AssemblyStream,
                pdbStream: PdbStream,
                options: EmitOptions);

            if (!emitResult.Success)
            {
                Diagnostics = string.Join(
                    Environment.NewLine,
                    emitResult.Diagnostics
                        .Where(Diagnostic => Diagnostic.Severity == DiagnosticSeverity.Error)
                        .Select(Diagnostic => Diagnostic.ToString()));

                return false;
            }

            try
            {
                AssemblyLoadContext ScriptLoadContext =
                    AssemblyLoadContext.GetLoadContext(typeof(OEGameScript).Assembly)
                    ?? AssemblyLoadContext.Default;

                AssemblyStream.Position = 0;
                PdbStream.Position = 0;

                Assembly ScriptAssembly = ScriptLoadContext.LoadFromStream(
                    AssemblyStream,
                    PdbStream);

                Type[] ScriptTypes = ScriptAssembly.GetTypes()
                    .Where(Type =>
                        !Type.IsAbstract &&
                        !Type.IsInterface &&
                        typeof(OEGameScript).IsAssignableFrom(Type) &&
                        Type.GetConstructor(Type.EmptyTypes) != null)
                    .ToArray();

                if (ScriptTypes.Length != 1)
                {
                    Diagnostics = "The script file must contain exactly one instantiable OEGameScript subclass.";
                    return false;
                }

                ScriptType = ScriptTypes[0];

                Console.WriteLine("Script compiled successfully: " + ScriptType.FullName);

                return true;
            }
            catch (ReflectionTypeLoadException Exception)
            {
                Diagnostics = string.Join(
                    Environment.NewLine,
                    Exception.LoaderExceptions
                        .Where(LoaderException => LoaderException != null)
                        .Select(LoaderException => LoaderException!.ToString()));

                return false;
            }
            catch (Exception exception)
            {
                Diagnostics = exception.ToString();
                return false;
            }
        }
    }
}
