using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Runtime.CompilerServices;

namespace BuildTools
{
	class AssertException : Exception
	{
	};

	class Program
	{
		static int Main(string[] args)
		{
			try
			{
				var directory = new DirectoryInfo(args[0]);
				var directoryName = Path.GetFileName(directory.Name);

				Console.WriteLine($"EXECUTING PRE BUILD STEP FOR {directoryName}");

				var mainHeader = new FileInfo(Path.Combine(directory.FullName, directoryName + ".h"));

				Assert(mainHeader.Exists);

				PreprocessMainHeader(directory, mainHeader);
			}
			catch (AssertException)
			{
				return 1;
			}
			catch (Exception e)
			{
				EmitError($"Unhandled exception: \n{e}");

				return 1;
			}

			return 0;
		}

		static FileInfo _currentFile;
		static int _currentLine = -1;

		[DebuggerHidden]
		static void EmitError(string description)
		{
			Console.Error.WriteLine($"{_currentFile.Name}{(_currentLine > 0 ? $"({_currentLine})" : "")}: BuildTools error BT000: {description}");
		}

		[DebuggerHidden]
		static void Assert(bool condition, [CallerArgumentExpression("condition")] string message = null)
		{
			if (!condition)
			{
				EmitError(message);
			}
		}

		[DebuggerHidden]
		static void AssertFatal(bool condition, [CallerArgumentExpression("condition")] string message = null)
		{
			if (!condition)
			{
				EmitError(message);

				throw new AssertException();
			}
		}

		static void PreprocessMainHeader(DirectoryInfo directory, FileInfo mainHeader)
		{
			var rootNspace = new Nspace();

			rootNspace.Name = "";

			foreach (var file in directory.GetFiles("*.h"))
			{
				if (file.FullName == mainHeader.FullName)
				{
					continue;
				}

				_currentFile = file;
				_currentLine = 0;
				CollectTypes(rootNspace, file, mainHeader);
				_currentFile = null;
				_currentLine = 0;
			}

			var patchedLines = new List<string>();
			var inReplaceSection = false;
			var oldTypeLines = new List<string>();
			var newTypeLines = new List<string>();

			EmitTypes(rootNspace, "", newTypeLines);

			foreach (var line in File.ReadLines(mainHeader.FullName))
			{
				if (line == "// FWDECL_START")
				{
					inReplaceSection = true;
					patchedLines.Add(line);
					patchedLines.AddRange(newTypeLines);
				}
				else if (line == "// FWDECL_END")
				{
					inReplaceSection = false;
					patchedLines.Add(line);
				}
				else if (inReplaceSection)
				{
					oldTypeLines.Add(line);
				}
				else
				{
					patchedLines.Add(line);
				}
			}

			var changed = false;

			if (oldTypeLines.Count == newTypeLines.Count)
			{
				for (int i = 0; i < oldTypeLines.Count; ++i)
				{
					if (oldTypeLines[i] != newTypeLines[i])
					{
						changed = true;
						break;
					}
				}
			}
			else
			{
				changed = true;
			}

			if (changed)
			{
				File.WriteAllLines(mainHeader.FullName, patchedLines);
			}
		}

		class Nspace
		{
			public string Name;
			public Nspace Parent;
			public Dictionary<string, Nspace> Children = new Dictionary<string, Nspace>();
			public HashSet<string> Enums = new HashSet<string>();
			public HashSet<string> Structs = new HashSet<string>();
			public HashSet<string> Unions = new HashSet<string>();
			public HashSet<string> Classes = new HashSet<string>();
			public HashSet<string> TemplateClasses = new HashSet<string>();
			public HashSet<string> CustomForwardDeclarations = new HashSet<string>();
		}

		static void CollectTypes(Nspace rootNspace, FileInfo header, FileInfo mainHeader)
		{
			var projectName = Path.GetFileNameWithoutExtension(mainHeader.Name);
			var hasRootInclude = false;
			var externalFile = true;
			var prevTemplate = "";
			var prevTemplateForwardable = false;
			var currentNspace = rootNspace;

			_currentLine = 1;

			foreach (var line in File.ReadLines(header.FullName))
			{
				if (line == $"#include \"{projectName}.h\"")
				{
					Assert(!hasRootInclude);

					hasRootInclude = true;
				}
				else if (line.StartsWith("MM_NAMESPACE("))
				{
					var startIndex = line.IndexOf('(');
					var endIndex = line.IndexOf(')');
					var nspaceName = line[(startIndex + 1)..endIndex];

					Assert(currentNspace != rootNspace || externalFile);
					Assert(currentNspace != rootNspace || nspaceName == projectName);

					if (!currentNspace.Children.TryGetValue(nspaceName, out var newNspace))
					{
						newNspace = new Nspace();
						newNspace.Name = nspaceName;
						newNspace.Parent = currentNspace;
						currentNspace.Children.Add(nspaceName, newNspace);
					}

					currentNspace = newNspace;
					externalFile = false;
				}
				else if (line == "MM_NAMESPACE_END()")
				{
					AssertFatal(currentNspace != null);

					currentNspace = currentNspace.Parent;
				}
				else if (line.StartsWith("MM_FORWARD_DECL("))
				{
					AssertFatal(currentNspace != null);

					var startIndex = line.IndexOf('(');
					var endIndex = line.LastIndexOf(')');
					var declStr = line[(startIndex + 1)..endIndex];

					currentNspace.CustomForwardDeclarations.Add($"{declStr};");
				}
				else if (line.StartsWith("MM_HANDLE_TYPE("))
				{
					AssertFatal(currentNspace != null);

					var startIndex = line.IndexOf('(');
					var endIndex = line.IndexOf(',');
					var declStr = line[(startIndex + 1)..endIndex];

					currentNspace.Structs.Add($"struct {declStr};");
				}
				else if (currentNspace != rootNspace)
				{
					if (line.StartsWith("class ") || line.StartsWith("struct ") || line.StartsWith("union "))
					{
						var startIndex = line.IndexOf(' ');
						var endIndex = line.LastIndexOf(" : ");

						if (endIndex < 0)
						{
							endIndex = line.Length;
						}

						var constructName = line[..startIndex].Trim();
						var typeName = line[startIndex..endIndex].Trim();
						var typeStartIndex = typeName.LastIndexOf(' ');

						if (typeStartIndex >= 0)
						{
							typeName = typeName[(typeStartIndex + 1)..];
						}

						if (!typeName.EndsWith(';') && !typeName.Contains('<'))
						{
							if (string.IsNullOrEmpty(prevTemplate))
							{
								if (line.StartsWith("struct "))
								{
									currentNspace.Structs.Add($"{constructName} {typeName};");
								}
								else if (line.StartsWith("union "))
								{
									currentNspace.Unions.Add($"{constructName} {typeName};");
								}
								else
								{
									currentNspace.Classes.Add($"{constructName} {typeName};");
								}
							}
							else if (!prevTemplate.Contains("template <>"))
							{
								if (prevTemplateForwardable)
								{
									currentNspace.TemplateClasses.Add($"{prevTemplate} {constructName} {typeName};");
								}
							}
						}
					}
					else if (line.StartsWith("enum "))
					{
						AssertFatal(!line.StartsWith("enum class "));

						var startIndex = line.IndexOf(' ');
						var endIndex = line.IndexOf(':');
						var underlyingTypeName = "";

						if (endIndex < 0)
						{
							endIndex = line.Length;
						}
						else
						{
							underlyingTypeName = line[(endIndex + 1)..].Trim();
						}

						var constructName = line[..startIndex].Trim();
						var typeName = line[startIndex..endIndex].Trim();
						var typeStartIndex = typeName.LastIndexOf(' ');

						if (typeStartIndex >= 0)
						{
							typeName = typeName[(typeStartIndex + 1)..];
						}

						Assert(!typeName.EndsWith(';') && !underlyingTypeName.EndsWith(';'));
						Assert(!string.IsNullOrEmpty(underlyingTypeName), $"Enum {typeName} has no explicit type");

						if (string.IsNullOrEmpty(underlyingTypeName))
						{
							currentNspace.Enums.Add($"{constructName} {typeName};");
						}
						else
						{
							currentNspace.Enums.Add($"{constructName} {typeName} : {underlyingTypeName};");
						}
					}
					else if (line.StartsWith("GF_MSG_BEGIN"))
					{
						var startIndex = line.IndexOf('(') + 1;
						var endIndex = line.IndexOf(',');
						var typeName = line[startIndex..endIndex].Trim();

						currentNspace.Structs.Add($"struct {typeName};");
					}

					if (line.StartsWith("template"))
					{
						prevTemplate = line.Replace("MM_FORWARD_TEMPLATE ", "");
						prevTemplateForwardable = false;
					}
					else if (line.StartsWith("MM_FORWARD_TEMPLATE"))
					{
						prevTemplate = line.Substring(line.IndexOf(' ') + 1);
						prevTemplateForwardable = true;
					}
					else
					{
						prevTemplate = "";
						prevTemplateForwardable = false;
					}
				}

				_currentLine++;
			}

			_currentLine = 0;

			Assert(currentNspace == rootNspace);
			Assert(!hasRootInclude == externalFile);
		}

		static void EmitTypes(Nspace nspace, string name, List<string> lines)
		{
			var isRootNspace = string.IsNullOrEmpty(name);

			if (!isRootNspace)
			{
				lines.Add($"MM_NAMESPACE({name})");
			}

			foreach (var type in nspace.Enums.OrderBy(t => t))
			{
				lines.Add(type);
			}

			foreach (var type in nspace.Structs.OrderBy(t => t))
			{
				lines.Add(type);
			}

			foreach (var type in nspace.Unions.OrderBy(t => t))
			{
				lines.Add(type);
			}

			foreach (var type in nspace.Classes.OrderBy(t => t))
			{
				lines.Add(type);
			}

			foreach (var type in nspace.TemplateClasses.OrderBy(t => t))
			{
				lines.Add(type);
			}

			foreach (var type in nspace.CustomForwardDeclarations.OrderBy(t => t))
			{
				lines.Add(type);
			}

			foreach (var pair in nspace.Children.OrderBy(t => t.Key))
			{
				EmitTypes(pair.Value, pair.Key, lines);
			}

			if (!isRootNspace)
			{
				lines.Add("MM_NAMESPACE_END()");
			}
		}
	}
}
