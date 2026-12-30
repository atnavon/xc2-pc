using System.Buffers.Binary;
using System.Numerics;

namespace BuildSetup
{
	public class OutfitMenu(SetupContext context) : SetupStep(context)
	{
		public const string MENU = "mnu076_outfit";
		public const string COMMON_FILE = "bdat/common.bdat";

		private const string TEXT_DIR = "bdat";
		private const string TEXT_FILE_NAME = "common_ms.bdat";
		private const string SOURCE_MENU = "mnu055_blade_create";
		private const string CHARACTER_INPUT = "INPUT_PAD_CHAR_SELECT";
		private const string LIST_INPUT = "INPUT_PAD_QLIST_TAB_ITEM";
		private const string TURN_INPUT = "INPUT_PAD_OUTFIT_TURN";
		private const string TURN_OBJECT = "LAY_turn";
		private const int TURN_SELECT = 9;
		private const int TURN_TEXT_ID = 47;

		private const string INPUT_SHEET = "MNU_InputPad";
		private const string ACTION_SHEET = "MNU_InputAct";
		private const string LAYER_SHEET = "MNU_Layer";
		private const string VIEW_SHEET = "MNU_ModelView";
		private const string SELECT_SHEET = "MNU_MsgSelect";
		private const string GUIDE_SHEET = "MNU_Msg_OperationGuide";
		private const string LABEL_SHEET_SUFFIX = "_txt";
		private const string MENU_TEXT_SHEET = "menu_ms";
		private const string ACTION_TEXT_SHEET = "menu_operation_info_ms";
		private const string GUIDE_TEXT_SHEET = "menu_operation_guide";
		private const string OUTFIT_TEXT_SHEET = "menu_outfit_ms";
		private const string TUTORIAL_TEXT_SHEET = "menu_tutorial";
		private const string ITEM_TEXT_SHEET = "itm_precious";

		private const string ITEM_SHEET = "ITM_PreciousListIra";
		private const string OUTFIT_SHEET = "ITM_Outfit";
		private const string OUTFIT_CHARACTER_MEMBER = "Character";
		private const string OUTFIT_MODEL_MEMBER = "Model";
		private const string ITEM_ID_PREFIX = "ItemID";
		private const string SORT_PREFIX = "sort";
		private const string CONDITION_SHEET = "FLD_ConditionItem";
		private const string TORNA_MODEL_PREFIX = "pc/pc7";
		private const int ITEM_CATEGORY = 29;

		private const string TUTORIAL_SHEET = "MNU_Tutorial";
		private const string TUTORIAL_SCRIPT = "tut_outfit";
		private const string SOURCE_TUTORIAL_SCRIPT = "tut_btl02";
		private const string SCRIPT_DIR = "script/jp";
		private const int SOURCE_TUTORIAL_TEXT_ID = 8;
		private const int SCRIPT_INTEGERS_OFFSET = 0x10;
		private const string GIFT_TEXT_SHEET = "qst560214_ms";
		private const string TUTORIAL_ITEM_SHEET = "itm_orb";
		private const int TUTORIAL_ITEM_TEXT_ID = 672;
		private const int TUTORIAL_ITEM_ROW = 494;
		private const int TUTORIAL_MENU_ROW = 495;
		private const int TUTORIAL_TEXT_STYLE = 160;

		private const string SOURCE_LIST = "LAY_core_select";
		private const string SOURCE_TITLE_LABEL = "TXT_core_select_index";
		private const string SOURCE_COUNT_COLUMN = "TXT_core_sel_column@02";
		private const string SOURCE_COUNT_PREFIX = "LAY_core_sel_item_num@";
		private const string SOURCE_ICON_PREFIX = "IMG_core_sel_item_icon@";
		private const string SOURCE_NAME_PREFIX = "TXT_core_sel_item_name@";
		private const int NAME_OFFSET = -34;

		private const string UNUSED_LAYER_MENU = "mnu999_dummyfs";
		private const int LAYER = 21;
		private const int LAYER_PRIORITY = 10;
		private const int OPEN_ACTION = 14;
		private const int SELECT_TEXT_STYLE = 60;

		private const string CAMERA = "mnu_outfit";
		private const int SOURCE_VIEW = 1;
		private const float CAMERA_FOV = 40;

		private static readonly string[] _usedObjects = ["LAY_mdl_view", SOURCE_LIST, "LAY_guide"];
		private static readonly string[] _renamedParts = ["_core_select", "_core_sel"];
		private static readonly Vector3 _cameraPosition = new(0.85f, 1.69f, 3.347f);
		private static readonly Vector3 _cameraRotation = new(0.23f, MathF.PI, 0);

		private static readonly MenuText _actionText = new(22, "Change Outfit", "Changer de tenue", "Outfit ändern", "Cambia costume", "Cambiar atuendo", "衣装変更", "更换服装", "更換服裝", "의상 변경");
		private static readonly MenuText _guideText = new(168, "Select an outfit to wear.", "Choisissez la tenue à porter.", "Wähle ein Outfit.", "Scegli il costume che vuoi indossare.", "Elige qué atuendo quieres llevar.", "着用する衣装を選んでください", "请选择要穿着的服装", "請選擇要穿著的服裝", "착용할 의상을 선택해 주십시오");
		private static readonly MenuText _titleText = new(36, "Outfits", "Tenues", "Outfits", "Costumi", "Atuendos", "衣装", "服装", "服裝", "의상");
		private static readonly MenuText _defaultText = new(36, "Default", "Par défaut", "Standard", "Predefinito", "Predeterminado", "デフォルト", "默认", "預設", "기본");

		private static readonly MenuText _captionText = new(61,
			"An outfit to choose with Change Outfit\nin the Characters menu.",
			"Tenue à choisir avec Changer de tenue\ndans le menu Personnages.",
			"Ein Outfit. Wähle es im Menü Charaktere\nüber Outfit ändern aus.",
			"Un costume da scegliere con Cambia\ncostume nel menu Personaggi.",
			"Un atuendo que puedes elegir con Cambiar\natuendo en el menú Personajes.",
			"キャラクターメニューの「衣装変更」で\n着用できる衣装",
			"可以在角色菜单的“更换服装”中\n穿着的服装",
			"可以在角色選單的「更換服裝」中\n穿著的服裝",
			"캐릭터 메뉴의 \"의상 변경\"에서\n입을 수 있는 의상");
		private static readonly MenuText _tutorialItemText = new(TUTORIAL_TEXT_STYLE,
			"With a special item like {0}, you can\nchange the outfit of the character whose\nname it bears.",
			"Un objet spécial comme {0} permet\nde changer la tenue du personnage dont il porte\nle nom.",
			"Mit besonderen Items wie {0}\nkannst du das Outfit des Charakters ändern,\ndessen Namen sie tragen.",
			"Con un oggetto speciale come {0}\npuoi cambiare il costume del personaggio\ndi cui porta il nome.",
			"Con un artículo especial como {0}\npuedes cambiar el atuendo del personaje\ncuyo nombre lleva.",
			"{0}などの特殊なアイテムを入手すると\nアイテム名に名前が含まれるキャラクターの\n衣装を変更することができます",
			"获得{0}等特殊道具后\n可以更换名字出现在道具名中的角色的服装",
			"獲得{0}等特殊道具後\n可以更換名字出現在道具名稱中的角色的服裝",
			"{0} 등 특수한 아이템을 얻으면\n아이템명에 이름이 포함된 캐릭터의\n의상을 변경할 수 있습니다");
		private static readonly MenuText _tutorialMenuText = new(TUTORIAL_TEXT_STYLE,
			"Select the character in the Characters menu,\nthen choose {0}.",
			"Sélectionnez ce personnage dans le menu\nPersonnages, puis choisissez {0}.",
			"Wähle dazu den Charakter im Menü „Charaktere“\nund dann {0}.",
			"Seleziona il personaggio nel menu Personaggi,\npoi scegli {0}.",
			"Selecciona al personaje en el menú Personajes\ny elige {0}.",
			"キャラクターメニューでキャラクターを選び\n{0}を選んでください",
			"请在角色菜单中选择角色\n然后选择{0}",
			"請在角色選單中選擇角色\n然後選擇{0}",
			"캐릭터 메뉴에서 캐릭터를 선택한 후\n{0}을 선택해 주십시오");

		private static readonly MenuText _tutorialPaneText = new(TUTORIAL_TEXT_STYLE,
			"You've obtained an outfit! Select a character in\nthe [System:Color name=tutorial ]Characters menu[/System:Color] and press [System:Color name=tutorial ][ML:icon icon=minus ][/System:Color] to change\nwhat they're wearing.",
			"Vous avez obtenu une tenue !\nSélectionnez un personnage dans le [System:Color name=tutorial ]menu Personnages[/System:Color]\net appuyez sur [System:Color name=tutorial ][ML:icon icon=minus ][/System:Color] pour changer sa tenue.",
			"Du hast ein Outfit erhalten! Wähle im\n[System:Color name=tutorial ]Menü „Charaktere“[/System:Color] einen Charakter und drücke\n[System:Color name=tutorial ][ML:icon icon=minus ][/System:Color], um sein Outfit zu ändern.",
			"Hai ottenuto un costume! Seleziona un personaggio\nnel [System:Color name=tutorial ]menu Personaggi[/System:Color] e premi [System:Color name=tutorial ][ML:icon icon=minus ][/System:Color] per cambiargli\ncostume.",
			"¡Has conseguido un atuendo! Selecciona a un\npersonaje en el [System:Color name=tutorial ]menú Personajes[/System:Color] y pulsa [System:Color name=tutorial ][ML:icon icon=minus ][/System:Color]\npara cambiar su atuendo.",
			"衣装を手に入れました\n[System:Color name=tutorial ]キャラクターメニュー[/System:Color]でキャラクターを選び\n[System:Color name=tutorial ][ML:icon icon=minus ][/System:Color]を押すと衣装を変更できます",
			"获得了服装\n在[System:Color name=tutorial ]角色菜单[/System:Color]中选择角色并按下[System:Color name=tutorial ][ML:icon icon=minus ][/System:Color]\n即可更换服装",
			"獲得了服裝\n在[System:Color name=tutorial ]角色選單[/System:Color]中選擇角色並按下[System:Color name=tutorial ][ML:icon icon=minus ][/System:Color]\n即可更換服裝",
			"의상을 손에 넣었습니다\n[System:Color name=tutorial ]캐릭터 메뉴[/System:Color]에서 캐릭터를 선택하고\n[System:Color name=tutorial ][ML:icon icon=minus ][/System:Color]를 누르면 의상을 변경할 수 있습니다");

		private static readonly Dictionary<string, Dictionary<int, string>> _giftTexts = new()
		{
			["gb"] = new()
			{
				[1] = "Brobro went out to salvage other\nday, came back with special-looking\noutfit.",
				[2] = "But outfit not Brobro's size, so not\nmuch use to Brobro. No reason to\nhold on to.",
				[3] = "How about Brobro give to friends\nas gift? Maybe could try on\nand give it test run.",
				[5] = "How friends getting on with outfit\nthat Brobro gave as present?",
			},
			["fr"] = new()
			{
				[1] = "Brobro a trouvé tenue très spéciale\nen faisant récupéra-pon !",
				[2] = "Mais tenue est pas à taille de Brobro,\nalors peut pas faire grand-chose avec...",
				[4] = "Serait sûrement bonne tenue\npour Lame taillée pour tatouille...",
				[5] = "Amipons ont essayé tenue\nofferte généreusement par Brobro ?",
				[6] = "Brobro pense que tenue permet de\nglorifier machin appelé « lancement ».\nDoit sûrement être truc de Pilote...",
				[8] = "Bah... Brobro pense quand même que\ntenue a quelque chose... d'ultime...\nEst intuition qui dit ça à Brobro !",
			},
			["ge"] = new()
			{
				[1] = "Brobro hat beim Bergungstauchen\nganz besonderliches Outfit\ngeborgen!",
				[2] = "Aber weil Outfit Brobro nicht passt,\nbringt auch tolligstes Outfit nichts.",
				[3] = "Deshalb kriegen Freunde\nOutfit als Geschenk!\nHopp, hopp, schnell anprobieren!",
				[5] = "Na, haben Freunde Spaß mit\ngeschenktem Outfit?",
				[6] = "Ist ganz besondriges Outfit! Hilft\nbeim Wegkatapultieren von Gegnern.\nBUMM!",
				[7] = "Stimmt gar nicht? Outfit ist doof?",
			},
			["it"] = new()
			{
				[1] = "Brobro andato a fare recupero\naltro giorno e tornato con costume\nda aspetto particolare.",
				[2] = "Ma costume non di taglia di Brobro,\nquindi non molto utile a me.\nDeciso che non serve.",
				[3] = "Cosa dice amicipon se Brobro\nregala costume? Forse voi può\nindossare e provare.",
				[5] = "Come va amicipon con costume\nche Brobro regalato?",
				[8] = "... Beh, comunque cosa speciale.\nBrobro ha sensazione che potrebbe\nessere costume definitivo!",
			},
			["sp"] = new()
			{
				[1] = "Brobro encuentra atuendo\ncon pinta rara mientras bucea\nel otro día, pon.",
				[2] = "Pero atuendo no es de talla de Brobro\ny no puede sacarle partido. Pensaba\necharlo de nuevo a mar de nubes.",
				[3] = "Mejor pensado... ¿y si Brobro\nregala a amigos? Quizá vosotros\npuede probárselo...",
				[4] = "Brobro sugiere desde desconocimiento\nponérselo a Blade que gusta mucho\nrepartir tortas en combates locos.",
				[5] = "¿Qué tal sienta atuendo\nque Brobro regala con tanta gentileza\na amigos?",
				[6] = "¿Mejora poder de lanzamiento\ncuando puesto?",
				[8] = "Aun así, atuendo ese más\nespecial que gachas de mamapón.\n¡Casi diría que es objeto definitivo!",
			},
			["jp"] = new()
			{
				[1] = "サルベージしてたら\nスペシャルそうな衣装を\n手に入れたも",
				[2] = "でも　マブマブにはサイズが合わないから\n持ってても役に立たないも",
				[3] = "あんたにプレゼントするから\n実際に着せてあげるといいも",
				[5] = "プレゼントした衣装は\nどうだったも？",
				[6] = "着ると吹き飛ばす力が増えたりしたも？",
			},
			["cn"] = new()
			{
				[1] = "马布马布在打捞的时候\n得到了看上去很特别的\n服装嗼",
				[2] = "不过 这件服装不合马布马布的身\n拿着它也派不上用场嗼",
				[3] = "就把它送给你吧\n你实际穿上看看嗼",
				[5] = "马布马布送给你的服装\n你觉得怎么样嗼？",
				[6] = "穿上之后 击飞敌人的力量有没有增加嗼？",
			},
			["tw"] = new()
			{
				[1] = "馬布馬布在打撈的時候\n獲得了看上去很特別的\n服裝嗼",
				[2] = "不過 這件服裝不合馬布馬布的身\n拿著它也沒什麼用嗼",
				[3] = "就把它送給你吧\n你實際穿上看看嗼",
				[5] = "馬布馬布送給你的服裝\n你覺得好不好嗼？",
				[6] = "穿上它之後 擊飛敵人的力量有沒有增強嗼？",
			},
			["kr"] = new()
			{
				[1] = "샐비지를 했더니 스페셜해 보이는\n의상을 손에 넣었어모",
				[2] = "하지만 마부마부에게는 사이즈가 안 맞으니까\n가지고 있어도 소용이 없어모",
				[3] = "그러니 네게 선물로 줄게모\n입혀 주면 좋겠어모",
				[5] = "선물한 의상은\n어땠어모?",
				[6] = "입으니까 날리는 힘이 늘거나 그랬어모?",
			},
		};

		private static readonly OutfitSource[] _outfitSources =
		[
			new("ITM_PcEquip", "Driver", "itm_pcequip"),
			new("ITM_OrbEquip", "Blade", "itm_orb"),
			new("ITM_HanaAssist", "Blade", "itm_orb"),
		];

		private static readonly string[] _rewardSheets = ["FLD_QuestReward", "FLD_AddItem"];

		private record OutfitSource(string Sheet, string CharacterMember, string TextSheet);

		private record Outfit(int SourceItemId, int Character, string Model, string TextSheet, int TextId, Dictionary<string, long> SortValues);

		private readonly record struct TextIds(int Title, int Action, int Guide, int Select, int FirstItem, int ItemCaption, int Tutorial);

		public override SetupProgress Progress => new("Patching", 0, 0);

		protected override void Execute()
		{
			var common = ReadSheets(COMMON_FILE);

			if (common.HasSheet($"{MENU}{LABEL_SHEET_SUFFIX}"))
			{
				throw new InvalidDataException("The changed files already have the outfit menu");
			}

			var outfits = GetOutfits(common);
			var textIds = AddTexts(outfits);
			var menu = CreateMenu(Context.GameFiles);

			AddInputs(common, textIds.Action);
			AddGuide(common, textIds.Guide);
			AddLayer(common);
			AddView(common);
			AddSelect(common, textIds.Select);
			AddTutorial(common);
			AddLabels(common, menu, textIds.Title);
			PatchGiftTexts();
			AddOutfitSheet(common);
			AddItems(common, outfits, textIds);

			WriteFile(COMMON_FILE, common.ToArray());
			WriteFile($"menu/object/{MENU}.uio", menu.Save());
			WriteFile($"camera/{CAMERA}.gcp", CreateCamera());
			WriteFile($"{SCRIPT_DIR}/{TUTORIAL_SCRIPT}.sb", CreateTutorialScript(textIds.Tutorial));

			Context.Log(SetupMessageType.Info, $"Added the outfit menu and {outfits.Length} outfits");
		}

		public static UiObjectFile CreateMenu(GameFiles gameFiles)
		{
			var menu = new UiObjectFile(gameFiles.Read($"menu/object/{SOURCE_MENU}.uio"));
			var root = menu.Get("LAY_main");
			var objects = new List<UiObject> { root };

			foreach (var name in _usedObjects)
			{
				objects.AddRange(menu.GetTree(name));
			}

			menu.Objects.Clear();
			menu.Objects.AddRange(objects);

			foreach (var obj in objects.Where(obj => obj.Name.StartsWith(SOURCE_COUNT_PREFIX)))
			{
				menu.Objects.RemoveAll(menu.GetTree(obj.Name).Contains);
			}

			menu.Objects.Remove(menu.Get(SOURCE_COUNT_COLUMN));
			menu.Objects.RemoveAll(obj => obj.Name.StartsWith(SOURCE_ICON_PREFIX));

			foreach (var obj in menu.Objects.Where(obj => obj.Name.StartsWith(SOURCE_NAME_PREFIX)))
			{
				obj.Insert(UiParameterType.Rot, UiParameterType.OffsX, NAME_OFFSET);
			}

			foreach (var obj in menu.Objects)
			{
				obj.Set(UiParameterType.Name, GetName(obj.Name));

				if (obj != root)
				{
					obj.Set(UiParameterType.Parent, GetName(obj.Parent));
				}
			}

			var list = menu.Get(GetName(SOURCE_LIST));
			var turn = list.Clone();

			list.Set(UiParameterType.InputId, LIST_INPUT);
			turn.Set(UiParameterType.InputId, TURN_INPUT);
			turn.Set(UiParameterType.Name, TURN_OBJECT);

			menu.Objects.Add(turn);

			return menu;
		}

		private static string GetName(string sourceName)
		{
			foreach (var part in _renamedParts)
			{
				if (sourceName.Contains(part))
				{
					return sourceName.Replace(part, "_outfit");
				}
			}

			return sourceName;
		}

		internal static void AddOutfitSheet(BdatFile file)
		{
			var members = new BdatMember[]
			{
				new(OUTFIT_CHARACTER_MEMBER, BdatMemberType.Value, BdatValueType.UInt16),
				new(OUTFIT_MODEL_MEMBER, BdatMemberType.Value, BdatValueType.String),
			};

			var table = new BdatTable(new BdatSheet(OUTFIT_SHEET, members), file.ReadTable(ITEM_SHEET).LastRowId + 1);

			foreach (var outfit in GetOutfits(file))
			{
				table.AddRow();
				table.SetInteger(table.LastRowId, OUTFIT_CHARACTER_MEMBER, outfit.Character);
				table.SetString(table.LastRowId, OUTFIT_MODEL_MEMBER, outfit.Model);
			}

			file.WriteTable(table);
		}

		private static Outfit[] GetOutfits(BdatFile file)
		{
			var rewardItemIds = new HashSet<long>();

			foreach (var table in _rewardSheets.Select(file.ReadTable))
			{
				foreach (var member in GetItemIdMembers(table))
				{
					rewardItemIds.UnionWith(Enumerable.Range(table.FirstRowId, table.RowCount).Select(rowId => table.GetInteger(rowId, member)));
				}
			}

			var outfits = new List<Outfit>();

			foreach (var source in _outfitSources)
			{
				var table = file.ReadTable(source.Sheet);
				var sortMembers = table.Sheet.Members.Select(member => member.Name).Where(name => name.StartsWith(SORT_PREFIX)).ToArray();

				for (int rowId = table.FirstRowId; rowId <= table.LastRowId; ++rowId)
				{
					var model = table.GetString(rowId, "Model");

					if (model != "" && !model.StartsWith(TORNA_MODEL_PREFIX) && rewardItemIds.Contains(rowId))
					{
						outfits.Add(new Outfit(rowId, (int)table.GetInteger(rowId, source.CharacterMember), model, source.TextSheet, (int)table.GetInteger(rowId, "Name"), sortMembers.ToDictionary(member => member, member => table.GetInteger(rowId, member))));
					}
				}
			}

			return [.. outfits];
		}

		private static string[] GetItemIdMembers(BdatTable table)
		{
			return [.. table.Sheet.Members.Select(member => member.Name).Where(name => name.StartsWith(ITEM_ID_PREFIX))];
		}

		private static void AddItems(BdatFile file, Outfit[] outfits, TextIds textIds)
		{
			var items = file.ReadTable(ITEM_SHEET);
			var itemIds = new Dictionary<long, int>();

			for (int i = 0; i < outfits.Length; ++i)
			{
				items.AddRow();
				items.SetInteger(items.LastRowId, "Name", textIds.FirstItem + i);
				items.SetInteger(items.LastRowId, "Caption", textIds.ItemCaption);
				items.SetInteger(items.LastRowId, "Category", ITEM_CATEGORY);
				items.SetInteger(items.LastRowId, "ValueMax", 1);

				foreach (var (member, value) in outfits[i].SortValues)
				{
					items.SetInteger(items.LastRowId, member, value);
				}

				itemIds.Add(outfits[i].SourceItemId, items.LastRowId);
			}

			file.WriteTable(items);

			foreach (var table in _rewardSheets.Append(CONDITION_SHEET).Select(file.ReadTable))
			{
				foreach (var member in GetItemIdMembers(table))
				{
					for (int rowId = table.FirstRowId; rowId <= table.LastRowId; ++rowId)
					{
						if (itemIds.TryGetValue(table.GetInteger(rowId, member), out var itemId))
						{
							table.SetInteger(rowId, member, itemId);
						}
					}
				}

				file.WriteTable(table);
			}
		}

		private TextIds AddTexts(Outfit[] outfits)
		{
			var textIds = new HashSet<TextIds>();

			foreach (var path in Context.GameFiles.Find(TEXT_FILE_NAME, TEXT_DIR).Where(path => Path.GetFileName(path).Equals(TEXT_FILE_NAME, StringComparison.OrdinalIgnoreCase)))
			{
				var file = ReadSheets(path);
				var language = GetLanguage(path);

				PatchTutorial(file, language);

				textIds.Add(new TextIds(
					AddText(file, MENU_TEXT_SHEET, _titleText, language),
					AddText(file, ACTION_TEXT_SHEET, _actionText, language),
					AddText(file, GUIDE_TEXT_SHEET, _guideText, language),
					AddText(file, MENU_TEXT_SHEET, _actionText with { Style = SELECT_TEXT_STYLE }, language),
					AddItemNames(file, outfits),
					AddText(file, ITEM_TEXT_SHEET, _captionText, language),
					AddText(file, TUTORIAL_TEXT_SHEET, _tutorialPaneText, language)));

				file.WriteTable(BdatTextSheet.Create(OUTFIT_TEXT_SHEET, [(_defaultText.Style, _defaultText.Get(language))]));

				WriteFile(path, file.ToArray());
			}

			return textIds.Count == 1 ? textIds.Single() : throw new InvalidDataException("The languages don't have the same texts");
		}

		private static int AddText(BdatFile file, string sheet, MenuText text, string language)
		{
			var table = file.ReadTable(sheet);

			BdatTextSheet.AddRow(table, text.Style, text.Get(language));

			file.WriteTable(table);

			return table.LastRowId;
		}

		private static int AddItemNames(BdatFile file, Outfit[] outfits)
		{
			var table = file.ReadTable(ITEM_TEXT_SHEET);
			var firstRowId = table.LastRowId + 1;

			foreach (var outfit in outfits)
			{
				var names = file.ReadTable(outfit.TextSheet);

				BdatTextSheet.AddRow(table, BdatTextSheet.GetStyle(names, outfit.TextId), BdatTextSheet.GetText(names, outfit.TextId));
			}

			file.WriteTable(table);

			return firstRowId;
		}

		private static void PatchTutorial(BdatFile file, string language)
		{
			var table = file.ReadTable(TUTORIAL_TEXT_SHEET);
			var itemName = BdatTextSheet.GetText(file.ReadTable(TUTORIAL_ITEM_SHEET), TUTORIAL_ITEM_TEXT_ID);

			if (!BdatTextSheet.GetText(table, TUTORIAL_ITEM_ROW).Contains(itemName))
			{
				throw new InvalidDataException($"The tutorial text {TUTORIAL_ITEM_ROW} doesn't mention {itemName}");
			}

			BdatTextSheet.SetText(table, TUTORIAL_ITEM_ROW, string.Format(_tutorialItemText.Get(language), HighlightText(itemName)));
			BdatTextSheet.SetText(table, TUTORIAL_MENU_ROW, string.Format(_tutorialMenuText.Get(language), HighlightText(_actionText.Get(language))));

			file.WriteTable(table);
		}

		private void PatchGiftTexts()
		{
			foreach (var path in Context.GameFiles.Find($"{GIFT_TEXT_SHEET}.bdat", TEXT_DIR))
			{
				var file = ReadSheets(path);
				var table = file.ReadTable(GIFT_TEXT_SHEET);

				foreach (var (rowId, text) in _giftTexts[GetLanguage(path)])
				{
					BdatTextSheet.SetText(table, rowId, text);
				}

				file.WriteTable(table);

				WriteFile(path, file.ToArray());
			}
		}

		private static string GetLanguage(string path)
		{
			return Path.GetFileName(Path.GetDirectoryName(path)!).ToLowerInvariant();
		}

		private static string HighlightText(string text)
		{
			return $"[System:Color name=tutorial ]{text}[/System:Color]";
		}

		private static void AddInputs(BdatFile file, int textId)
		{
			var actions = file.ReadTable(ACTION_SHEET);

			actions.AddRow();
			actions.SetInteger(actions.LastRowId, "act_id", OPEN_ACTION);
			actions.SetInteger(actions.LastRowId, "text", textId);

			file.WriteTable(actions);

			var inputs = file.ReadTable(INPUT_SHEET);

			inputs.SetInteger(inputs.FindRow("name", CHARACTER_INPUT), "pad_SELECT", actions.LastRowId);
			inputs.AddRow();
			inputs.SetString(inputs.LastRowId, "name", TURN_INPUT);
			inputs.SetInteger(inputs.LastRowId, "pad_select", TURN_SELECT);
			inputs.SetInteger(inputs.LastRowId, "select_text", TURN_TEXT_ID);

			file.WriteTable(inputs);
		}

		private static void AddGuide(BdatFile file, int textId)
		{
			var guides = file.ReadTable(GUIDE_SHEET);

			guides.AddRow();
			guides.SetInteger(guides.LastRowId, "name", textId);

			file.WriteTable(guides);
		}

		private static void AddLayer(BdatFile file)
		{
			var layers = file.ReadTable(LAYER_SHEET);

			if (layers.GetString(LAYER, "sheet01") != UNUSED_LAYER_MENU)
			{
				throw new InvalidDataException($"Layer {LAYER} has another menu");
			}

			layers.SetString(LAYER, "sheet01", MENU);
			layers.SetInteger(LAYER, "prio01", LAYER_PRIORITY);

			file.WriteTable(layers);
		}

		private static void AddView(BdatFile file)
		{
			var views = file.ReadTable(VIEW_SHEET);

			views.AddRow();
			views.SetString(views.LastRowId, "camera_file", CAMERA);
			views.SetString(views.LastRowId, "efp_file", views.GetString(SOURCE_VIEW, "efp_file"));

			file.WriteTable(views);
		}

		private static void AddSelect(BdatFile file, int textId)
		{
			var selects = file.ReadTable(SELECT_SHEET);

			selects.AddRow();
			selects.SetInteger(selects.LastRowId, "name", textId);

			file.WriteTable(selects);
		}

		private static void AddTutorial(BdatFile file)
		{
			var tutorials = file.ReadTable(TUTORIAL_SHEET);

			tutorials.AddRow();
			tutorials.SetString(tutorials.LastRowId, "script_file", TUTORIAL_SCRIPT);

			file.WriteTable(tutorials);
		}

		private byte[] CreateTutorialScript(int textId)
		{
			var script = Context.GameFiles.Read($"{SCRIPT_DIR}/{SOURCE_TUTORIAL_SCRIPT}.sb");
			var poolOffset = Utils.Read<int>(script, SCRIPT_INTEGERS_OFFSET);
			var valuesOffset = poolOffset + Utils.Read<int>(script, poolOffset);
			var values = Utils.ReadArray<int>(script, valuesOffset, Utils.Read<int>(script, poolOffset + sizeof(int)));
			var index = Array.IndexOf(values, SOURCE_TUTORIAL_TEXT_ID);

			if (index < 0)
			{
				throw new InvalidDataException($"{SOURCE_TUTORIAL_SCRIPT} doesn't show the text {SOURCE_TUTORIAL_TEXT_ID}");
			}

			BinaryPrimitives.WriteInt32LittleEndian(script.AsSpan(valuesOffset + index * sizeof(int)), textId);

			return script;
		}

		private static byte[] CreateCamera()
		{
			var writer = new StructWriter();

			writer.Skip<CameraHeader>(1);
			writer.Write<CameraKeyFrame>([new CameraKeyFrame { Position = _cameraPosition, Rotation = _cameraRotation, Fov = CAMERA_FOV }]);
			writer.WriteAt<CameraHeader>([new CameraHeader { Magic = CameraHeader.MAGIC, KeyFrameCount = 1, Size = writer.Size }], 0);

			return writer.ToArray();
		}

		private static void AddLabels(BdatFile file, UiObjectFile menu, int titleTextId)
		{
			var sourceLabels = file.ReadTable($"{SOURCE_MENU}{LABEL_SHEET_SUFFIX}");
			var sourceTextIds = Enumerable.Range(sourceLabels.FirstRowId, sourceLabels.RowCount).ToDictionary(rowId => GetName(sourceLabels.GetString(rowId, "obj_name")), rowId => (int)sourceLabels.GetInteger(rowId, "text_id"));
			var labels = new BdatTable(new BdatSheet($"{MENU}{LABEL_SHEET_SUFFIX}", sourceLabels.Sheet.Members), 1);

			sourceTextIds[GetName(SOURCE_TITLE_LABEL)] = titleTextId;

			foreach (var name in menu.Objects.Select(obj => obj.Name).Where(name => name.StartsWith("TXT_")))
			{
				labels.AddRow();
				labels.SetString(labels.LastRowId, "obj_name", name);
				labels.SetInteger(labels.LastRowId, "text_id", sourceTextIds[name]);
			}

			file.WriteTable(labels);
		}

		private BdatFile ReadSheets(string path)
		{
			var workPath = Context.GetWorkPath(path);

			return new BdatFile(File.Exists(workPath) ? File.ReadAllBytes(workPath) : Context.GameFiles.Read(path));
		}

		private void WriteFile(string path, byte[] data)
		{
			var outputPath = Context.GetWorkPath(path);

			Directory.CreateDirectory(Path.GetDirectoryName(outputPath)!);
			File.WriteAllBytes(outputPath, data);
		}
	}
}
