using System.Text;

namespace BuildSetup
{
	public class UiNames(SetupContext context) : SourceGenerator(context, "menu names", FILE_PREFIX)
	{
		private const string FILE_PREFIX = "UIO_";
		private const string MENU_DIR = "menu";
		private const string IGNORED_PREFIX = "dlc3";
		private const char NUMBER_SEPARATOR = '@';

		protected override void Generate()
		{
			var paths = Context.GameFiles.Find(".uio", MENU_DIR).Where(path => !Path.GetFileName(path).StartsWith(IGNORED_PREFIX));
			var files = paths.Select(path => (Name: Path.GetFileNameWithoutExtension(path), File: MenuPatch.ReadPatched(Context.GameFiles, path))).Append((Name: OutfitMenu.MENU, File: OutfitMenu.CreateMenu(Context.GameFiles))).OrderBy(menu => menu.Name, StringComparer.OrdinalIgnoreCase).ToArray();
			var menus = files.Select(menu => menu.Name).ToArray();

			CheckNames("The menus", menus);

			foreach (var (menu, file) in files)
			{
				AddFile($"{FILE_PREFIX}{menu}.h", CreateMenuHeader(menu, file.Objects));
			}

			AddFile($"{FILE_PREFIX}root.h", CreateHeader(text =>
			{
				foreach (var menu in menus)
				{
					AppendName(text, menu, 0);
				}
			}));
		}

		private static void CheckNames(string owner, IEnumerable<string> names)
		{
			var hashes = new HashSet<uint>();

			foreach (var name in names)
			{
				if (!hashes.Add(NameHash.Get(name)))
				{
					throw new InvalidDataException($"{owner} have two objects with the hash of {name}");
				}
			}
		}

		private static string CreateMenuHeader(string menu, List<UiObject> objects)
		{
			CheckNames(menu, objects.Select(obj => obj.Name));

			var children = objects.ToLookup(obj => obj.Parent, obj => obj.Name);

			void AppendTree(StringBuilder text, string name, int depth)
			{
				AppendName(text, name, depth);

				foreach (var child in children[name])
				{
					AppendTree(text, child, depth + 1);
				}
			}

			return CreateHeader(text =>
			{
				AppendName(text, menu, 0);

				foreach (var name in children[""])
				{
					AppendTree(text, name, 1);
				}

				AppendLists(text, objects);
			});
		}

		private static string CreateHeader(Action<StringBuilder> appendNames)
		{
			var text = new StringBuilder();

			text.AppendLine("#pragma once");
			text.AppendLine();
			text.AppendLine("#define UINAME(x,y,z) static constexpr ui::Name x { y, z };");
			text.AppendLine("#define UINAMELIST_START(x) static constexpr ui::Name x##$(uint32 InIndex) { switch (InIndex) {");
			text.AppendLine("#define UINAMELIST_UINAME(x,y) case x: return y;");
			text.AppendLine("#define UINAMELIST_END(x) default: return ui::Name(); } };");
			text.AppendLine();

			appendNames(text);

			text.AppendLine();
			text.AppendLine("#undef UINAME");
			text.AppendLine("#undef UINAMELIST_START");
			text.AppendLine("#undef UINAMELIST_UINAME");
			text.AppendLine("#undef UINAMELIST_END");

			return text.ToString();
		}

		private static string GetIdentifier(string name)
		{
			return name.Replace(NUMBER_SEPARATOR, '$');
		}

		private static void AppendName(StringBuilder text, string name, int depth)
		{
			text.Append('\t', depth).AppendLine($"UINAME({GetIdentifier(name)}, \"{name}\", {NameHash.Get(name)})");
		}

		private static void AppendLists(StringBuilder text, List<UiObject> objects)
		{
			var lists = new Dictionary<string, SortedDictionary<int, string>>();

			foreach (var name in objects.Select(obj => obj.Name))
			{
				if (name.Split(NUMBER_SEPARATOR, 2) is [var listName, var number] && !number.Contains('_'))
				{
					if (!lists.TryGetValue(listName, out var list))
					{
						list = [];
						lists.Add(listName, list);
					}

					list[int.Parse(number)] = name;
				}
			}

			foreach (var (listName, list) in lists)
			{
				var firstNumber = list.ContainsKey(0) ? 0 : 1;

				text.AppendLine();
				text.AppendLine($"UINAMELIST_START({listName})");

				foreach (var (number, name) in list)
				{
					text.AppendLine($"\tUINAMELIST_UINAME({number - firstNumber}, {GetIdentifier(name)})");
				}

				text.AppendLine($"UINAMELIST_END({listName})");
			}
		}
	}
}
