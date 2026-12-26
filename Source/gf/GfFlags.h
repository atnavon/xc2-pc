#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfFlag1 : uint32
{
	GfFlag1_MissionComplete_Start = 1,
	GfFlag1_StoryTaskComplete_Start = 4002,
	GfFlag1_AchievementTaskComplete_Start = 4603,
	GfFlag1_SideTaskComplete_Start = 5804,
	GfFlag1_Salvage = 11804,
	GfFlag1_MapComplete_Start = 13266,
	GfFlag1_CollectionRepop_Start = 29020,
	GfFlag1_Sys_Start = 35322,
	GfFlag1_PneumaNameHikari = 35323,
	GfFlag1_BladeSlotCount2 = 35327,
	GfFlag1_BladeSlotCount3 = 35328,
	GfFlag1_SatahikoUnlock = 35330,
	GfFlag1_HanaJDUnlock = 35331,
	GfFlag1_HanabusterUnlock = 35336,
	GfFlag1_ShulkUnlock = 35337,
	GfFlag1_FiorungUnlock = 35338,
	GfFlag1_ElmaUnlock = 35344,
	GfFlag1_EventPlay = 35423,
	GfFlag1_MapPartDisp_Start = 37424,
	GfFlag1_MapPartAnimReverse_Start = 38449,
	GfFlag1_Menu_Start = 39474,
	GfFlag1_MercenariesMissionSeen_Start = 39575,
	GfFlag1_BladeTaskComplete_Start = 39876,
	GfFlag1_MercenariesTaskComplete_Start = 40877,
	GfFlag1_TalkBonus = 41878,
	GfFlag1_MapGimmickSolved_Start = 43878,
	GfFlag1_ElevatorComplete_Start = 45640,
	GfFlag1_MercenariesMissionComplete_Start = 46285,
	GfFlag1_BladeQuestEventWatched_Start = 46786,
	GfFlag1_BladeCreateEventWatched_Start = 46987,
	GfFlag1_PreciousObtained_Start = 47087,
	GfFlag1_NewGamePlus = 48589,
	GfFlag1_EnemyBookAttack_Start = 48590,
	GfFlag1_Town_Start = 49959,
	GfFlag1_NoponDoubloonSalvage = 50389,
	GfFlag1_TutorialDeedsAvailable = 50547,
	GfFlag1_TutorialSeen = 50960,
	GfFlag1_CoreCrystalNoMultiple_Start = 51061,
	GfFlag1_PreciousNoMultiple_Start = 51091,
	GfFlag1_LandmarkFound_Start = 51161,
	GfFlag1_GmkTutorialStarted_Start = 54162,
	GfFlag1_CoreCrystalReadyWadatsumi = 54665,
	GfFlag1_CoreCrystalReadyMikumari = 54666,
	GfFlag1_CoreCrystalReadySeori = 54667,
	GfFlag1_CoreCrystalReadyMusubi = 54668,
	GfFlag1_Meet_Start = 54865,
	GfFlag1_ClearGameContinue = 55166,
	GfFlag1_AocQuestPack1 = 55169,
	GfFlag1_AocQuestPack2 = 55170,
	GfFlag1_AocQuestPack3 = 55171,
	GfFlag1_AocQuestPack4 = 55172,
	GfFlag1_AocChallengeModePack = 55173,
	GfFlag1_MinstrelEnable = 55174,
	GfFlag1_AocRareBladePack = 55175,
	GfFlag1_Version150 = 55176,
	GfFlag1_Version151 = 55177,
	GfFlag1_Version152 = 55178,
	GfFlag1_ClearGameAny = 55393,
	GfFlag1_TalkBonusEx = 55529,
	GfFlag1_ArenaActive = 56333,
	GfFlag1_KizunaRingQuestEnabled_Start = 57282,
};

enum GfFlag2 : uint32
{
	GfFlag2_Kizuna_Start = 0,
	GfFlag2_ScenarioQuestState_Start = 603,
	GfFlag2_ScenarioQuestChildState_Start = 634,
	GfFlag2_AchievementQuestParent_Start = 1634,
	GfFlag2_AchievementQuestChild_Start = 16635,
	GfFlag2_Menu_Start = 31648,
	GfFlag2_TreasureBox_Start = 31765,
	GfFlag2_MercenariesQuestState = 34767,
	GfFlag2_MercenariesQuestChildState = 35268,
	GfFlag2_SideQuestState_Start = 35769,
	GfFlag2_SideQuestChildState_Start = 36070,
	GfFlag2_Door_Start = 38070,
	GfFlag2_AchievementQuestParentEx_Start = 39671,
	GfFlag2_AchievementQuestChildEx_Start = 49672,
	GfFlag2_FieldSkill_Start = 59675,
};

enum GfFlag4 : uint32
{
	GfFlag4_MercenariesLevel = 2,
	GfFlag4_MercenariesMissionState = 5,
	GfFlag4_Town_Start = 506,
	GfFlag4_RandomInn = 516,
	GfFlag4_Sys_Start = 523,
	GfFlag4_Menu_Start = 534,
	GfFlag4_DevelopLevels_Start = 635,
};

enum GfFlag8 : uint32
{
	GfFlag8_QuestSuppressCount_Start = 18,
	GfFlag8_QuestCollectUseCount_Start = 1519,
	GfFlag8_Town_Start = 2120,
	GfFlag8_NanakooriVocalLevel = 2127,
	GfFlag8_NanakooriVisualLevel = 2128,
	GfFlag8_NanakooriSoulLevel = 2129,
	GfFlag8_Salvager_Point = 2132,
	GfFlag8_CrystalCount = 2133,
	GfFlag8_NamedDefeatCount = 2164,
	GfFlag8_DriverCombo2 = 2172,
	GfFlag8_DriverCombo4 = 2173,
	GfFlag8_BladeCombo2 = 2174,
	GfFlag8_BladeCombo3 = 2175,
	GfFlag8_FusionCombo = 2176,
	GfFlag8_Sys_Start = 2221,
	GfFlag8_Generic_Start = 2223,
	GfFlag8_DummyTalkGroup_Start = 3723,
	GfFlag8_AchievementTotal_Start = 3834,
	GfFlag8_DriverFavorite_Start = 3980,
	GfFlag8_QuestArtsCount_Start = 3997,
};

enum GfFlag16 : uint32
{
	GfFlag16_Scenario = 1,
	GfFlag16_MercenariesPoint = 3,
	GfFlag16_DevelopPoint = 5,
	GfFlag16_DefeatedNamedCount = 46,
	GfFlag16_SalvageCount = 1547,
	GfFlag16_Generic_Start = 1549,
	GfFlag16_NanakooriFan = 1550,
	GfFlag16_MoneyHundreds = 1552,
	GfFlag16_QuestOrderTiming = 1561,
	GfFlag16_EnemyBookAttackArrangeId_Start = 1892,
};

enum GfFlag32 : uint32
{
	GfFlag32_ShopPrivilege_Start = 1,
	GfFlag32_AchievementTotal_Start = 258,
	GfFlag32_KizunaTalkAddCount = 321,
	GfFlag32_EnemyBookDefeatCount = 322,
	GfFlag32_EnemyBookDeadCount = 1323,
	GfFlag32_EnemyBookClearNamedTime = 2324,
};

MM_NAMESPACE_END()
