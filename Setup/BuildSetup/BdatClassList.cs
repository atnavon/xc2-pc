namespace BuildSetup
{
	internal record BdatArrayInfo(string Sheet, string[] Formats, int? First = null, int? Last = null);

	internal record BdatGroupInfo(string Name, string[] Sheets);

	internal record BdatFileInfo(string Path, int Layer, string ClassPrefix, BdatGroupInfo[] Groups, BdatArrayInfo[] Arrays);

	internal static class BdatClassList
	{
		public static BdatFileInfo[] Files { get; } =
		[
			new("bdat/common.bdat", 0, "",
			[
				new("FLD_QuestList_All", ["FLD_QuestList", "FLD_QuestListMini", "FLD_QuestListNormal", "FLD_QuestListMercenaries", "FLD_QuestListBlade", "FLD_QuestListAchievement"]),
				new("FLD_QuestTask_All", ["FLD_QuestTask", "FLD_QuestTaskMini", "FLD_QuestTaskNormal", "FLD_QuestTaskMercenaries", "FLD_QuestTaskBlade", "FLD_QuestTaskAchievement"]),
				new("BTL_Arts", ["BTL_Arts_Dr", "BTL_Arts_Bl", "BTL_Arts_En", "BTL_Arts_BlSp"]),
				new("BTL_Skill_Dr_Table", ["BTL_Skill_Dr_Table01", "BTL_Skill_Dr_Table02", "BTL_Skill_Dr_Table03", "BTL_Skill_Dr_Table04", "BTL_Skill_Dr_Table05", "BTL_Skill_Dr_Table06"]),
				new("Vo_Battle", ["Vo_Battle_Driver", "Vo_Battle_Blade", "Vo_Battle_Enemy"]),
				new("EVT_list", ["EVT_listBf", "EVT_listBl", "EVT_listQst01", "EVT_listFev01", "EVT_listTlk01", "EVT_listDeb01"]),
				new("EVT_chg", ["EVT_chg*"]),
				new("EVT_facial", ["EVT_facialTemplate*", "EVT_facial_*"]),
				new("MNU_Option_All", ["MNU_OptionCamera", "MNU_OptionSound", "MNU_OptionGame", "MNU_OptionGameDlc", "MNU_OptionGameDif", "MNU_OptionDisp"]),
				new("RSC_GmkObjList_All", ["RSC_MapObjList", "RSC_TboxList"]),
			],
			[
				new("BLD_BladeModelList", ["Parts{0}"]),
				new("BLD_RareList", ["Prob{0}", "Assure{0}"]),
				new("BTL_ArtsDirection", ["MotionNo{0}", "Startf{0}", "Keepf{0}", "SlowRate{0}"]),
				new("BTL_Arts_Bl", ["Enhance{0}", "AtrEff{0}Ca", "AtrEff{0}S", "AtrEff{0}E"]),
				new("BTL_Arts_Bl_Cam", ["Camera{0}"]),
				new("BTL_Arts_BlSpVo", ["Talker{0}", "MotionNum{0}", "Motionf{0}", "VoiceNum{0}"]),
				new("BTL_Arts_Dr", ["DmgMgn{0}", "Enhance{0}", "Recast{0}", "ReleaseLv{0}"]),
				new("BTL_Bl_Personality", ["Custom{0:00}", "CustomParam{0:00}"]),
				new("BTL_ChainAttackFull", ["Wpn{0:00}"]),
				new("BTL_ChainAttackStart", ["Wpn{0:00}b", "Wpn{0:00}"]),
				new("BTL_ChBtl", ["Driver{0}", "TresureNeed{0}", "TresureResource{0}", "TresureSet{0}", "Voice{0}"]),
				new("BTL_ChBtlRewardSet", ["ItemValueMin{0}", "ItemValueMax{0}", "UpCategory{0}", "DownCategory{0}", "UpItemID{0}", "DownItemID{0}", "AppointItem{0}", "AppointItemNum{0}"]),
				new("BTL_ChBtlWpnRev", ["WpnDmg{0}"]),
				new("BTL_Class", ["Role{0}"]),
				new("BTL_CmnBl_Capacity", ["ArtsLv{0}Prob", "SkillNum{0}Prob", "SkillLv{0}Prob", "OrbNum{0}Prob", "NartsNum{0}Prob", "ArtsNum{0}Prob"]),
				new("BTL_CmnBl_NewBlArts", ["NBA_{0:00}"]),
				new("BTL_CmnBl_Power", ["Pow{0:00}"]),
				new("BTL_CmnBl_StatusType", ["Status{0:00}"]),
				new("BLD_CommonList", ["ArtsAchievementSet{0}", "SkillAchievementSet{0}", "FskillAchivementSet{0}"]),
				new("BTL_ElementalCombo", ["DDf{0}", "DmgRt{0}", "ReAct{0}"]),
				new("BTL_EnDropItem", ["FirstNamed{0}", "ItemID{0}", "DropProb{0}", "NoGetByEnh{0}"]),
				new("BTL_EnDropQuest", ["ItemID{0}", "DropProb{0}", "GetConditon{0}"]),
				new("BTL_HanaBase", ["Circuit{0}Num"]),
				new("BTL_HanaChipset", ["NArtsParts{0}", "NCondParts{0}"]),
				new("BTL_HitEffect", ["x{0}", "y{0}", "z{0}"]),
				new("BTL_MapRev", ["PC{0:00}Atk", "PC{0:00}Def"]),
				new("BTL_Reaction", ["PowLv{0}_S", "PowLv{0}_M", "PowLv{0}_L", "PowLv{0}_LL"]),
				new("BTL_PouchBuffSet", ["PBuff{0}", "PBuffParam{0}"]),
				new("BLD_ReleaceReward", ["Releace{0:000}"]),
				new("BTL_Skill_Bl", ["Enhance{0}"]),
				new("CHR_Bl", ["ExtraParts{0}", "ArtsAchievement{0}", "FskillAchivement{0}", "SkillAchievement{0}", "BArts{0}", "NArts{0}", "NArtsRecastRev{0}", "BSkill{0}", "FSkill{0}"]),
				new("CHR_Dr", ["DefBlade{0}"]),
				new("CHR_EnArrange", ["EnhanceID{0}"]),
				new("CHR_EnParam", ["ArtsNum{0}"]),
				new("FLD_AchievementSet", ["AchievementID{0}"]),
				new("FLD_AddItem", ["ItemID{0}", "ItemNumber{0}"]),
				new("FLD_ConditionList", ["ConditionType{0}", "Condition{0}"]),
				new("FLD_ConditionPT", ["PCID{0}"]),
				new("FLD_ConditionQuest", ["QuestFlag{0}", "QuestFlagMin{0}", "QuestFlagMax{0}", "NotQuestFlag{0}", "NotQuestFlagMin{0}", "NotQuestFlagMax{0}"]),
				new("FLD_EnemyGroup", ["EnemyID{0}"]),
				new("FLD_FieldSkillRandom", ["Level{0}Chance"]),
				new("FLD_LODList", ["VisibleChange{0}", "AnimReverseChange{0}", "AnimReverseSkip{0}", "AnimPause{0}", "ScenarioFlagMin{0}", "ScenarioFlagMax{0}", "QuestFlag{0}", "QuestFlagMin{0}", "QuestFlagMax{0}", "Condition{0}"]),
				new("FLD_maplist", ["w{0}_type", "w{0}_pop_rate", "w{0}_end_time", "w{0}_time_BNS", "w{0}_ON_cndID", "w{0}_OFF_cndID"]),
				new("FLD_QuestHints", ["FSkillID{0}"]),
				new("FLD_QuestReward", ["ItemID{0}", "ItemNumber{0}"]),
				new("FLD_QuestTalkDummyGroup", ["NpcID{0}"]),
				new("FLD_RequestItemSet", ["ItemID{0}", "Count{0}"]),
				new("FLD_SalvageEnemySet", ["ene{0}Per", "ene{0}ID", "ene{0}Lv"]),
				new("FLD_SalvageTable", ["ColleTable{0}", "ColleTablePercent{0}", "TresureTable{0}", "TresureTablePercent{0}", "EnemyPopTable{0}", "EnemyPopTablePercent{0}"]),
				new("FLD_UniquePreset", ["Chara{0}", "Motion{0}", "Delay{0}"]),
				new("FLD_UniqueTable", ["Frequency{0}"]),
				new("FLD_VoiceTable", ["Driver{0}"]),
				new("FLD_VoiceTableBlade", ["Blade{0}"]),
				new("FLD_VoiceTableCommon", ["CommonBlade{0}"]),
				new("FLD_VoiceTableRare", ["RareBlade{0}"]),
				new("ITM_OrbRecipe", ["ItemID{0}", "ItemNumber{0}"]),
				new("ITM_PcEquip", ["EqPC{0:00}"]),
				new("ITM_PcWpnChip", ["CreateWpn{0}"]),
				new("MIN_TT_Tbox", ["tdef{0}", "cond{0}"]),
				new("MIN_TT_Tdef", ["item{0}", "rate{0}"]),
				new("MNU_BlImageID", ["offs_x{0}", "offs_y{0}", "scale{0}"]),
				new("MNU_BtnChallenge2", ["BtnType{0}", "End{0}", "Hit{0}", "Param{0}", "Point{0}", "Start{0}"]),
				new("MNU_BtnChallengeSeq", ["challenge{0:00}"]),
				new("MNU_DrImageID", ["offs_x{0}", "offs_y{0}", "scale{0}"]),
				new("MNU_ModelView", ["obj_model{0:00}"]),
				new("MNU_MsgQListTab", ["item{0:00}"]),
				new("MNU_SortEnhance", ["enhance{0}"]),
				new("MNU_ShopChange", ["DefTaskSet{0}", "AddTaskSet{0}", "AddCondition{0}"]),
				new("MNU_ShopChangeTask", ["SetItem{0}", "SetNumber{0}"]),
				new("MNU_ShopList", ["Discount{0}"]),
				new("MNU_ShopNormal", ["DefItem{0}", "Addtem{0}", "AddCondition{0}", "PrivilegeCheck{0}"]),
				new("MNU_SortTable", ["sort_type{0}"]),
				new("MNU_WorldMapCond", ["cond{0}", "pos{0}"]),
				new("RSC_BgmCondition", ["BgmID{0}", "Condition{0}"]),
				new("RSC_En", ["ExtraParts{0}", "WeaponNum{0}"]),
				new("RSC_MobList", ["ExtraParts{0}"]),
				new("RSC_NpcList", ["ExtraParts{0}"]),
				new("RSC_PcWpnMount", ["Wpn{0:00}rOut", "Wpn{0:00}rIn", "Wpn{0:00}lOut", "Wpn{0:00}lIn"], 0, 36),
				new("BTL_Arts", ["DmgMgn{0}", "Enhance{0}", "Recast{0}"], 1, 6),
				new("BTL_Arts", ["HitFrm{0}", "HitDirID{0}", "DmgRt{0}", "ReAct{0}", "Efp{0}"]),
				new("FLD_QuestTask_All", ["TaskType{0}", "TaskID{0}", "Branch{0}", "TaskLog{0}", "TaskUI{0}", "TaskCondition{0}"]),
			]),
			new("bdat/gb/common_ms.bdat", 1, "MSG_", [], []),
			new("bdat/common_gmk.bdat", 3, "",
			[
				new("FLD_EnemyPop", ["ma*_FLD_EnemyPop*"]),
				new("FLD_NpcPop", ["ma*_FLD_NpcPop*"]),
				new("FLD_MobPop", ["ma*_FLD_MobPop"]),
				new("FLD_TboxPop", ["ma*_FLD_TboxPop"]),
				new("FLD_CollectionPopList", ["ma*_FLD_CollectionPopList"]),
				new("FLD_LandmarkPop", ["ma*_FLD_LandmarkPop"]),
				new("FLD_EventPop", ["ma*_FLD_EventPop"]),
				new("FLD_MapObjPop", ["ma*_FLD_MapObjPop"]),
				new("FLD_PreciousPopList", ["ma*_FLD_PreciousPopList"]),
				new("FLD_AutoTalk", ["ma*_FLD_AutoTalk"]),
			],
			[
				new("FLD_EnemyPop", ["ene{0}ID", "ene{0}Lv", "ene{0}Per", "ene{0}num", "ene{0}move", "pop_smn{0}"]),
				new("FLD_NpcPop", ["FSID{0}"]),
				new("FLD_MapGimmick", ["G{0}_LODmodel", "G{0}_LODanime_play", "G{0}_LOD_switchtype", "G{0}_LOD_SE", "G{0}_LOD_SE_type", "G{0}_LOD_size", "nextwait{0}"]),
				new("FLD_MobGroupList", ["MOBID{0}"]),
				new("FLD_SalvagePointList", ["BtnChallenge{0}", "SalvageTable{0}"]),
				new("RSC_dropitemList", ["paramid{0}"]),
			]),
			new("bdat/lookat.bdat", 15, "",
			[
				new("FLD_LookSet", ["FLD_LookSet*"]),
				new("FLD_LookType", ["FLD_LookType*"]),
			],
			[]),
		];

		private static readonly string[] _ignoredPrefixes =
		[
			"EVT_facial_",
			"EVT_facialTemplate",
			"autotalk",
			"dlc",
			.. Enumerable.Range(0, 10).Select(i => $"mnu{i}"),
			.. Enumerable.Range(1, 99).Select(i => $"ma{i:D2}"),
		];

		private static readonly string[] _ignoredSuffixes = ["Ira", "Ir"];
		private static readonly string[] _ignoredParts = ["_ira", "_Ira"];
		private static readonly string[] _neededSheets = ["ITM_PreciousListIra"];

		public static bool IsNeeded(string sheet)
		{
			return _neededSheets.Contains(sheet) || !(_ignoredPrefixes.Any(sheet.StartsWith) || _ignoredSuffixes.Any(sheet.EndsWith) || _ignoredParts.Any(sheet.Contains));
		}
	}
}
