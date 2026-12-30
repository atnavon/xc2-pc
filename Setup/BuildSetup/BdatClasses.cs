using System.IO.Enumeration;
using System.Text;

namespace BuildSetup
{
	public class BdatClasses(SetupContext context) : SourceGenerator(context, "bdat classes", FILE_PREFIX)
	{
		private const string FILE_PREFIX = "GfBdat_";

		private record BdatArray(string Name, BdatValueType Type, int Count, (int Index, string Member)[] Members);

		protected override void Generate()
		{
			foreach (var fileInfo in BdatClassList.Files)
			{
				var file = new BdatFile(MenuTextPatch.ReadPatched(Context.GameFiles, fileInfo.Path));

				if (fileInfo.Path == OutfitMenu.COMMON_FILE)
				{
					OutfitMenu.AddOutfitSheet(file);
				}

				var sheets = file.Sheets.ToDictionary(sheet => sheet.Name);

				foreach (var sheet in sheets.Values.Where(sheet => BdatClassList.IsNeeded(sheet.Name)))
				{
					var fileName = $"{FILE_PREFIX}{fileInfo.ClassPrefix}{sheet.Name}";
					var arrays = GetArrays(fileInfo, sheet);

					AddFile($"{fileName}.h", CreateHeader(sheet, arrays, false));
					AddFile($"{fileName}.cpp", CreateSheetSource(fileName, fileInfo.Layer, sheet, arrays));
				}

				foreach (var groupInfo in fileInfo.Groups)
				{
					var fileName = $"{FILE_PREFIX}{fileInfo.ClassPrefix}{groupInfo.Name}";
					var groupSheets = FindSheets(sheets, groupInfo);
					var group = new BdatSheet(groupInfo.Name, MergeMembers(groupSheets));
					var arrays = GetArrays(fileInfo, group);

					AddFile($"{fileName}.h", CreateHeader(group, arrays, true));
					AddFile($"{fileName}.cpp", CreateGroupSource(fileName, fileInfo.Layer, group, groupSheets, arrays));
				}
			}
		}

		private static BdatMember[] MergeMembers(BdatSheet[] sheets)
		{
			var members = new List<BdatMember>();

			foreach (var member in sheets.SelectMany(sheet => sheet.Members))
			{
				var index = members.FindIndex(other => other.Name == member.Name);

				if (index < 0)
				{
					members.Add(member);
					continue;
				}

				var other = members[index];

				if (member.Type != other.Type || (member.ValueType != other.ValueType && (GetIntegerSize(member.ValueType) == 0 || GetIntegerSize(other.ValueType) == 0 || IsSigned(member.ValueType) != IsSigned(other.ValueType))))
				{
					throw new InvalidDataException($"{member.Name} has different types");
				}

				if (GetIntegerSize(member.ValueType) > GetIntegerSize(other.ValueType))
				{
					members[index] = member;
				}
			}

			return [.. members];
		}

		private static BdatArray[] GetArrays(BdatFileInfo fileInfo, BdatSheet sheet)
		{
			return [.. fileInfo.Arrays.Where(info => info.Sheet == sheet.Name).SelectMany(info => info.Formats.Select(format => CreateArray(sheet, format, info.First, info.Last)))];
		}

		private static BdatArray CreateArray(BdatSheet sheet, string format, int? first, int? last)
		{
			var name = $"{format[..format.IndexOf('{')]}{format[(format.IndexOf('}') + 1)..]}".TrimEnd('_');
			var elements = new List<(int Index, string Member)>();

			bool HasMember(object element)
			{
				return sheet.Members.Any(member => member.Name == string.Format(format, element));
			}

			if (first != null && last != null)
			{
				elements.AddRange(Enumerable.Range(first.Value, last.Value - first.Value + 1).Where(i => HasMember(i)).Select(i => (i - first.Value, string.Format(format, i))));
			}
			else if (HasMember('a') || HasMember('A'))
			{
				for (char c = HasMember('a') ? 'a' : 'A'; HasMember(c); ++c)
				{
					elements.Add((elements.Count, string.Format(format, c)));
				}
			}
			else
			{
				var number = 0;

				if (sheet.Members.Any(member => member.Name == name))
				{
					elements.Add((0, name));
					number = 1;
				}

				if (!HasMember(number))
				{
					++number;
				}

				for (; HasMember(number); ++number)
				{
					elements.Add((elements.Count, string.Format(format, number)));
				}
			}

			var members = elements.Select(element => sheet.Members.First(member => member.Name == element.Member)).ToArray();

			if (members.Length == 0 || members[0].Type == BdatMemberType.Array || members.Any(member => member.Type != members[0].Type))
			{
				throw new InvalidDataException($"{sheet.Name} has no members for the array {name}");
			}

			return new BdatArray(name, members[0].ValueType, last - first + 1 ?? elements.Count, [.. elements]);
		}

		private static string GetParameters(bool hasIndex, bool isGroup)
		{
			return $"uint32 InRowId{(hasIndex ? ", uint32 InIndex" : "")}{(isGroup ? ", const bdat::Sheet* InSheet" : "")}";
		}

		private static string GetDeclaration(BdatSheet sheet, BdatMember member, bool isGroup)
		{
			return $"{GetTypeName(member.ValueType)} {sheet.Name}_{member.Name}({GetParameters(member.Type == BdatMemberType.Array, isGroup)})";
		}

		private static string GetDeclaration(BdatSheet sheet, BdatArray array, bool isGroup)
		{
			return $"{GetTypeName(array.Type)} {sheet.Name}_{array.Name}({GetParameters(true, isGroup)})";
		}

		private static string CreateHeader(BdatSheet sheet, BdatArray[] arrays, bool isGroup)
		{
			var text = new StringBuilder();

			text.AppendLine("#pragma once");
			text.AppendLine();
			text.AppendLine("#include \"../gf.h\"");
			text.AppendLine();
			text.AppendLine("MM_NAMESPACE(gf)");
			text.AppendLine();

			if (!isGroup)
			{
				text.AppendLine($"extern const bdat::Sheet* {sheet.Name};");
				text.AppendLine();
			}

			foreach (var member in sheet.Members)
			{
				text.AppendLine($"{GetDeclaration(sheet, member, isGroup)};");
			}

			foreach (var array in arrays)
			{
				text.AppendLine($"{GetDeclaration(sheet, array, isGroup)};");
			}

			if (arrays.Length > 0)
			{
				text.AppendLine();
			}

			foreach (var array in arrays)
			{
				text.AppendLine($"constexpr uint32 {sheet.Name}_{array.Name}_COUNT = {array.Count};");
			}

			if (sheet.Members.Length > 0)
			{
				text.AppendLine();
			}

			text.AppendLine("MM_NAMESPACE_END()");

			return text.ToString();
		}

		private static void AppendArrays(StringBuilder text, BdatSheet sheet, BdatArray[] arrays, bool isGroup)
		{
			foreach (var array in arrays)
			{
				text.AppendLine(GetDeclaration(sheet, array, isGroup));
				text.AppendLine("{");
				text.AppendLine("\tswitch (InIndex)");
				text.AppendLine("\t{");

				foreach (var (index, member) in array.Members)
				{
					text.AppendLine($"\t\tcase {index}:");
					text.AppendLine($"\t\t\treturn {sheet.Name}_{member}(InRowId{(isGroup ? ", InSheet" : "")});");
				}

				text.AppendLine("\t\tdefault:");
				text.AppendLine($"\t\t\treturn {(array.Type == BdatValueType.String ? "\"\"" : GetDefaultValue(array.Type))};");
				text.AppendLine("\t}");
				text.AppendLine("}");
				text.AppendLine();
			}
		}

		private static string CreateSheetSource(string fileName, int layer, BdatSheet sheet, BdatArray[] arrays)
		{
			var text = new StringBuilder();

			text.AppendLine($"#include \"{fileName}.h\"");
			text.AppendLine();
			text.AppendLine("#include \"bdat/Manager.h\"");
			text.AppendLine("#include \"bdat/Sheet.h\"");
			text.AppendLine();
			text.AppendLine("MM_NAMESPACE(gf)");
			text.AppendLine();
			text.AppendLine($"const bdat::Sheet* {sheet.Name};");
			text.AppendLine();

			foreach (var member in sheet.Members)
			{
				text.AppendLine($"static const bdat::Property* Property_{member.Name};");
			}

			if (sheet.Members.Length > 0)
			{
				text.AppendLine();
			}

			foreach (var member in sheet.Members)
			{
				text.AppendLine(GetDeclaration(sheet, member, false));
				text.AppendLine("{");
				text.AppendLine(member.Type switch
				{
					BdatMemberType.Flag => $"\treturn {sheet.Name}->GetFlagValue(Property_{member.FlagMember}, InRowId, Property_{member.Name}) != 0;",
					BdatMemberType.Array => $"\treturn {sheet.Name}->GetArrayValueCheck(Property_{member.Name}, InRowId, InIndex, bdat::ValueType_{member.ValueType}).{member.ValueType};",
					_ => $"\treturn {sheet.Name}->GetValueCheck(Property_{member.Name}, InRowId, bdat::ValueType_{member.ValueType}).{member.ValueType};",
				});
				text.AppendLine("}");
				text.AppendLine();
			}

			AppendArrays(text, sheet, arrays, false);

			text.AppendLine($"class BdatListener_{sheet.Name} : public bdat::IListener");
			text.AppendLine("{");
			text.AppendLine("public:");
			text.AppendLine($"\tBdatListener_{sheet.Name}()");
			text.AppendLine("\t{");
			text.AppendLine($"\t\tbdat::Manager::RegisterListener({layer}, this);");
			text.AppendLine("\t}");
			text.AppendLine();
			text.AppendLine($"\tvirtual ~BdatListener_{sheet.Name}() override");
			text.AppendLine("\t{");
			text.AppendLine($"\t\tbdat::Manager::UnregisterListener({layer}, this);");
			text.AppendLine("\t}");
			text.AppendLine();
			text.AppendLine("\tvirtual void IListener_Load() override");
			text.AppendLine("\t{");
			text.AppendLine($"\t\t{sheet.Name} = bdat::Manager::GetSheet({layer}, \"{sheet.Name}\");");
			AppendPropertyValues(text, sheet, member => $"{sheet.Name}->GetProperty(\"{member.Name}\")");
			text.AppendLine("\t}");
			text.AppendLine();
			text.AppendLine("\tvirtual void IListener_Unload() override");
			text.AppendLine("\t{");
			text.AppendLine($"\t\t{sheet.Name} = nullptr;");
			AppendPropertyValues(text, sheet, member => "nullptr");
			text.AppendLine("\t}");
			text.AppendLine("};");
			text.AppendLine();
			text.AppendLine($"BdatListener_{sheet.Name} Listener_{sheet.Name};");
			text.AppendLine();
			text.AppendLine("MM_NAMESPACE_END()");

			return text.ToString();
		}

		private static void AppendPropertyValues(StringBuilder text, BdatSheet sheet, Func<BdatMember, string> getValue)
		{
			if (sheet.Members.Length > 0)
			{
				text.AppendLine();
			}

			foreach (var member in sheet.Members)
			{
				text.AppendLine($"\t\tProperty_{member.Name} = {getValue(member)};");
			}
		}

		private static BdatSheet[] FindSheets(Dictionary<string, BdatSheet> sheets, BdatGroupInfo groupInfo)
		{
			var groupSheets = new List<BdatSheet>();

			foreach (var name in groupInfo.Sheets)
			{
				var foundSheets = sheets.Values.Where(sheet => FileSystemName.MatchesSimpleExpression(name, sheet.Name, false)).OrderBy(sheet => sheet.Name, StringComparer.Ordinal).ToArray();

				if (foundSheets.Length == 0)
				{
					throw new InvalidDataException($"There is no sheet {name}");
				}

				groupSheets.AddRange(foundSheets);
			}

			return [.. groupSheets];
		}

		private static void AppendNames(StringBuilder text, string name, IEnumerable<string> values)
		{
			text.AppendLine($"static constexpr const char* {name}[] =");
			text.AppendLine("{");

			foreach (var value in values)
			{
				text.AppendLine($"\t\"{value}\",");
			}

			text.AppendLine("};");
			text.AppendLine();
		}

		private static string CreateGroupSource(string fileName, int layer, BdatSheet group, BdatSheet[] sheets, BdatArray[] arrays)
		{
			var text = new StringBuilder();

			text.AppendLine($"#include \"{fileName}.h\"");
			text.AppendLine();
			text.AppendLine("#include \"bdat/SheetGroup.h\"");
			text.AppendLine();
			text.AppendLine("MM_NAMESPACE(gf)");
			text.AppendLine();
			text.AppendLine("enum");
			text.AppendLine("{");

			foreach (var member in group.Members)
			{
				text.AppendLine($"\tProperty_{member.Name},");
			}

			text.AppendLine("};");
			text.AppendLine();

			AppendNames(text, "SheetNames", sheets.Select(sheet => sheet.Name));
			AppendNames(text, "PropertyNames", group.Members.Select(member => member.Name));

			text.AppendLine($"static bdat::SheetGroup SheetGroup({layer}, SheetNames, PropertyNames);");
			text.AppendLine();

			foreach (var member in group.Members)
			{
				text.AppendLine(GetDeclaration(group, member, true));
				text.AppendLine("{");
				text.AppendLine(member.Type switch
				{
					BdatMemberType.Flag => $"\treturn SheetGroup.GetFlagValue(InSheet, Property_{member.FlagMember}, InRowId, Property_{member.Name});",
					BdatMemberType.Array => $"\treturn SheetGroup.GetArrayValue(InSheet, Property_{member.Name}, InRowId, InIndex, bdat::ValueType_{member.ValueType}).{member.ValueType};",
					_ => $"\treturn SheetGroup.GetValue(InSheet, Property_{member.Name}, InRowId, bdat::ValueType_{member.ValueType}).{member.ValueType};",
				});
				text.AppendLine("}");
				text.AppendLine();
			}

			AppendArrays(text, group, arrays, true);

			text.AppendLine("MM_NAMESPACE_END()");

			return text.ToString();
		}

		private static bool IsSigned(BdatValueType type)
		{
			return type is BdatValueType.Int8 or BdatValueType.Int16 or BdatValueType.Int32;
		}

		private static int GetIntegerSize(BdatValueType type)
		{
			return type switch
			{
				BdatValueType.UInt8 or BdatValueType.Int8 => 1,
				BdatValueType.UInt16 or BdatValueType.Int16 => 2,
				BdatValueType.UInt32 or BdatValueType.Int32 => 4,
				_ => 0,
			};
		}

		private static string GetTypeName(BdatValueType type)
		{
			return type == BdatValueType.String ? "const char*" : type.ToString().ToLowerInvariant();
		}

		private static string GetDefaultValue(BdatValueType type)
		{
			return type switch
			{
				BdatValueType.String => "nullptr",
				BdatValueType.Float => "0.0f",
				_ => "0",
			};
		}
	}
}
