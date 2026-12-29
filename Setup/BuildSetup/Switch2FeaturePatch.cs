namespace BuildSetup
{
	public class Switch2FeaturePatch(SetupContext context) : SetupStep(context)
	{
		private const string GIMMICK_FILE = "bdat/common_gmk.bdat";
		private const string COMMON_FILE = "bdat/common.bdat";

		private const string EVENT_SHEET = "ma07a_FLD_EventPop";
		private const string MENU_SHEET = "MNU_MainOrder";

		private const int MENU_ROW_ID = 5;
		private const int MERCENARY_LAYER = 51;
		private const string MERCENARY_MENU = "mnu090_mercenary_root";

		private const string INPUT_SHEET = "MNU_InputPad";
		private const int MERCENARY_INPUT_ROW_ID = 44;
		private const int MAIN_MENU_INPUT_ROW_ID = 94;

		private const string LAYER_SHEET = "MNU_Layer";
		private const int LAYER_MENU_COUNT = 6;

		private static readonly string[] _menuPrefixes = ["mnu094_submenu_mercenary", "mnu30", "mnu31", "mnu32"];
		private static readonly int[] _eventRowIds = [7058, 7059];
		private static readonly (string Sheet, int RowId)[] _styleOptions = [("MNU_OptionGame", 3), ("MNU_OptionGameDlc", 6)];

		public override SetupProgress Progress => new("Patching", 0, 0);

		protected override void Execute()
		{
			PatchFile(GIMMICK_FILE, DisableMercAssaultQuest);

			PatchFile(COMMON_FILE, file =>
			{
				DisableMercAssaultMenu(file);
				RemoveInputs(file);
				RemoveMenus(file);
				RemoveStyleOptions(file);
			});

			Context.Log(SetupMessageType.Info, "Disabled: Merc Assault, new styles, tips, amiibo");
		}

		private static void DisableMercAssaultQuest(BdatFile file)
		{
			var table = file.ReadTable(EVENT_SHEET);

			foreach (var rowId in _eventRowIds)
			{
				table.SetString(rowId, "name", "");
			}

			file.WriteTable(table);
		}

		private static void DisableMercAssaultMenu(BdatFile file)
		{
			var table = file.ReadTable(MENU_SHEET);

			table.SetInteger(MENU_ROW_ID, "layer", MERCENARY_LAYER);
			table.SetString(MENU_ROW_ID, "resName", MERCENARY_MENU);

			file.WriteTable(table);
		}

		private static void RemoveInputs(BdatFile file)
		{
			var table = file.ReadTable(INPUT_SHEET);

			table.SetInteger(MERCENARY_INPUT_ROW_ID, "pad_cancel", 0);
			table.SetInteger(MAIN_MENU_INPUT_ROW_ID, "pad_SELECT", 0);

			file.WriteTable(table);
		}

		private static void RemoveMenus(BdatFile file)
		{
			var table = file.ReadTable(LAYER_SHEET);

			for (int rowId = table.FirstRowId; rowId <= table.LastRowId; ++rowId)
			{
				for (int i = 1; i <= LAYER_MENU_COUNT; ++i)
				{
					if (_menuPrefixes.Any(table.GetString(rowId, $"sheet{i:D2}").StartsWith))
					{
						table.SetString(rowId, $"sheet{i:D2}", "");
						table.SetInteger(rowId, $"prio{i:D2}", 0);
					}
				}
			}

			file.WriteTable(table);
		}

		private static void RemoveStyleOptions(BdatFile file)
		{
			foreach (var (sheet, rowId) in _styleOptions)
			{
				var table = file.ReadTable(sheet);

				if (table.LastRowId != rowId)
				{
					throw new InvalidDataException($"{sheet} has an unknown number of rows");
				}

				table.RemoveLastRow();

				file.WriteTable(table);
			}
		}

		private void PatchFile(string path, Action<BdatFile> patch)
		{
			var file = new BdatFile(Context.GameFiles.Read(path));
			var outputPath = Context.GetWorkPath(path);

			patch(file);

			Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
			File.WriteAllBytes(outputPath, file.ToArray());
		}
	}
}
