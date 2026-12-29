namespace BuildSetup
{
	public class MenuPatch(SetupContext context) : SetupStep(context)
	{
		private const string OPTIONS_FILE = "menu/object/mnu080_option.uio";
		private const string TITLE_FILE = "menu/object/mnu001_title.uio";
		private const string SYSTEM_FILE = "menu/object/mnu094_submenu_system.uio";

		private const string INFORMATION_ITEM = "TXT_information";
		private const string AMIIBO_ITEM = "LAY_item@06";

		private const string DISPLAY_PAGE = "dis";
		private const string GAME_PAGE = "gam";
		private const string GAME_DLC_PAGE = "gam_dlc";
		private const string DIFFICULTY_PAGE = "dif";
		private const string BRIGHTNESS_PAGE = "bri";
		private const string HDR_PAGE = "hdr";

		private const int DISPLAY_ITEM_COUNT = 12;
		private const int DISPLAY_SLIDER_ITEM = 12;
		private const int DIFFICULTY_ITEM_COUNT = 10;
		private const int DIFFICULTY_ITEM_DISTANCE = 42;
		private const int DISPLAY_ITEM_DISTANCE = 35;
		private const int HDR_ITEM_COUNT = 4;
		private const float HDR_WINDOW_SCALE = 107.0f / 121.0f;
		private const int HDR_OFFSET = 21;
		private const int GAME_ITEM_COUNT = 2;
		private const int GAME_DLC_ITEM_COUNT = 5;
		private const float GAME_WINDOW_SCALE = 93.0f / 79.0f;
		private const float GAME_DLC_WINDOW_SCALE = 135.0f / 121.0f;
		private const int GAME_OFFSET = 21;

		public override SetupProgress Progress => new("Patching", 0, 0);

		protected override void Execute()
		{
			string[] paths = Context.Version == GameVersion.Switch2 ? [OPTIONS_FILE, TITLE_FILE, SYSTEM_FILE] : [OPTIONS_FILE];

			foreach (var path in paths)
			{
				var outputPath = Context.GetWorkPath(path);

				Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
				File.WriteAllBytes(outputPath, ReadPatched(Context.GameFiles, path).Save());
			}

			Context.Log(SetupMessageType.Info, $"Patched menus: {string.Join(", ", paths)}");
		}

		public static UiObjectFile ReadPatched(GameFiles gameFiles, string path)
		{
			var file = new UiObjectFile(gameFiles.Read(path));

			if (path.Equals(OPTIONS_FILE, StringComparison.OrdinalIgnoreCase))
			{
				PatchOptions(file);
			}
			else if (path.Equals(TITLE_FILE, StringComparison.OrdinalIgnoreCase))
			{
				RemoveItem(file, INFORMATION_ITEM);
			}
			else if (path.Equals(SYSTEM_FILE, StringComparison.OrdinalIgnoreCase))
			{
				RemoveItem(file, AMIIBO_ITEM);
			}

			return file;
		}

		private static void PatchOptions(UiObjectFile file)
		{
			RemoveItem(file, $"LAY_{GAME_PAGE}_item@{GAME_ITEM_COUNT + 1:D2}");
			RemoveItem(file, $"LAY_{GAME_DLC_PAGE}_item@{GAME_DLC_ITEM_COUNT + 1:D2}");

			var brightnessPage = CopyTree(file, "LAY_dis", DISPLAY_PAGE, BRIGHTNESS_PAGE);
			var hdrPage = CreateHdrPage(file);

			file.Get("LAY_dis").Set(UiParameterType.InputId, "INPUT_PAD_OPT_ITEM");
			file.Get("IMG_dis_base").Set(UiParameterType.AttachLayout, "cmn_window_other_custom");
			file.Get("LAY_dis_index").Set(UiParameterType.AttachLayout, "index_custom");
			file.Get("LAY_dis_info").Set(UiParameterType.AttachLayout, "explanation_custom");

			var items = CopyTree(file, "LAY_dif_item_cursor", DIFFICULTY_PAGE, DISPLAY_PAGE);

			for (int i = 1; i <= DISPLAY_ITEM_COUNT; ++i)
			{
				var sourceIndex = Math.Min(i, DIFFICULTY_ITEM_COUNT);
				var item = CopyTree(file, $"LAY_dif_item@{sourceIndex:D2}", DIFFICULTY_PAGE, DISPLAY_PAGE).Where(obj => i == DISPLAY_SLIDER_ITEM || obj.Parent != $"LAY_dis_item_param@{sourceIndex:D2}").ToList();

				foreach (var obj in item)
				{
					obj.Set(UiParameterType.Name, obj.Name.Replace($"@{sourceIndex:D2}", $"@{i:D2}"));
					obj.Set(UiParameterType.Parent, obj.Parent.Replace($"@{sourceIndex:D2}", $"@{i:D2}"));
				}

				item[0].Insert(UiParameterType.BlendType, UiParameterType.OffsY, (i - 1) * DISPLAY_ITEM_DISTANCE - (sourceIndex - 1) * DIFFICULTY_ITEM_DISTANCE);
				items.AddRange(item);
			}

			var itemIndex = file.GetIndex("LAY_dis_item@01");

			foreach (var obj in file.GetTree("LAY_dis_item@01"))
			{
				file.Objects.Remove(obj);
			}

			file.Objects.InsertRange(itemIndex, items);

			var detail = CopyTree(file, "LAY_gam_dlc_to_detail", GAME_DLC_PAGE, DISPLAY_PAGE);

			detail[0].Insert(UiParameterType.BlendType, UiParameterType.OffsY, -136);

			file.Objects.InsertRange(file.GetIndex(file.GetTree("LAY_dis")[^1].Name) + 1, [.. detail, .. brightnessPage, .. hdrPage]);

			AddGameItem(file, GAME_PAGE, GAME_ITEM_COUNT, GAME_WINDOW_SCALE);
			AddGameItem(file, GAME_DLC_PAGE, GAME_DLC_ITEM_COUNT, GAME_DLC_WINDOW_SCALE);
		}

		private static void RemoveItem(UiObjectFile file, string name)
		{
			if (file.Objects.Any(obj => obj.Name == name))
			{
				foreach (var obj in file.GetTree(name))
				{
					file.Objects.Remove(obj);
				}
			}
		}

		private static void AddGameItem(UiObjectFile file, string page, int itemCount, float windowScale)
		{
			var item = CopyTree(file, $"LAY_{page}_item@01", page, page);
			var lastItem = file.GetTree($"LAY_{page}_item@{itemCount:D2}");

			foreach (var obj in item)
			{
				obj.Set(UiParameterType.Name, obj.Name.Replace("@01", $"@{itemCount + 1:D2}"));
				obj.Set(UiParameterType.Parent, obj.Parent.Replace("@01", $"@{itemCount + 1:D2}"));
			}

			item[0].Set(UiParameterType.AttachLayout, lastItem[0].Parameters.First(parameter => parameter.Type == UiParameterType.AttachLayout).Value);
			item[0].Insert(UiParameterType.BlendType, UiParameterType.OffsY, DIFFICULTY_ITEM_DISTANCE - GAME_OFFSET);

			file.Get($"IMG_{page}_base").Insert(UiParameterType.ImgVFlip, UiParameterType.ScaleY, windowScale);
			file.Get($"LAY_{page}_info").Insert(UiParameterType.BlendType, UiParameterType.OffsY, GAME_OFFSET);

			string[] names = [$"LAY_{page}_index", $"LAY_{page}_to_detail", .. Enumerable.Range(1, itemCount).Select(i => $"LAY_{page}_item@{i:D2}")];

			foreach (var name in names)
			{
				file.Get(name).Insert(UiParameterType.BlendType, UiParameterType.OffsY, -GAME_OFFSET);
			}

			file.Objects.InsertRange(file.GetIndex(lastItem[^1].Name) + 1, item);
		}

		private static List<UiObject> CreateHdrPage(UiObjectFile file)
		{
			var page = CopyObject(file.Get("LAY_gam_dlc"), GAME_DLC_PAGE, HDR_PAGE);
			var window = CopyObject(file.Get("IMG_gam_dlc_base"), GAME_DLC_PAGE, HDR_PAGE);
			var title = CopyTree(file, "LAY_gam_dlc_index", GAME_DLC_PAGE, HDR_PAGE);
			var info = CopyTree(file, "LAY_gam_dlc_info", GAME_DLC_PAGE, HDR_PAGE);

			window.Insert(UiParameterType.ImgVFlip, UiParameterType.ScaleY, HDR_WINDOW_SCALE);
			title[0].Insert(UiParameterType.BlendType, UiParameterType.OffsY, HDR_OFFSET);
			info[0].Insert(UiParameterType.BlendType, UiParameterType.OffsY, -HDR_OFFSET);

			List<UiObject> objects = [page, window, .. title, .. CopyTree(file, "LAY_gam_dlc_item_cursor", GAME_DLC_PAGE, HDR_PAGE)];

			for (int i = 1; i <= HDR_ITEM_COUNT; ++i)
			{
				var item = CopyTree(file, $"LAY_gam_dlc_item@{i:D2}", GAME_DLC_PAGE, HDR_PAGE);

				item[0].Insert(UiParameterType.BlendType, UiParameterType.OffsY, HDR_OFFSET);
				objects.AddRange(item);

				if (i > 1)
				{
					objects.Add(CopyObject(file.Get($"IMG_dif_item_param_base@{i:D2}"), DIFFICULTY_PAGE, HDR_PAGE));
					objects.Add(CopyObject(file.Get($"IMG_dif_item_param_point@{i:D2}"), DIFFICULTY_PAGE, HDR_PAGE));
				}
			}

			return [.. objects, .. info];
		}

		private static List<UiObject> CopyTree(UiObjectFile file, string name, string page, string newPage)
		{
			return [.. file.GetTree(name).Where(obj => !obj.Name.StartsWith("TXT_")).Select(obj => CopyObject(obj, page, newPage))];
		}

		private static UiObject CopyObject(UiObject obj, string page, string newPage)
		{
			var copy = obj.Clone();

			copy.Set(UiParameterType.Name, obj.Name.Replace($"_{page}", $"_{newPage}"));
			copy.Set(UiParameterType.Parent, obj.Parent.Replace($"_{page}", $"_{newPage}"));

			return copy;
		}
	}
}
