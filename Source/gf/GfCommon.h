#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

inline constexpr uint32 GF_GAME_VERSION = 15001;

inline constexpr uint32 GF_BDAT_LAYER_EVENT = 2;
inline constexpr uint32 GF_BDAT_LAYER_GMK = 3;
inline constexpr uint32 GF_BDAT_LAYER_LOOKAT = 15;

inline constexpr uint32 GF_PARTY_MAX = 10;
inline constexpr uint32 GF_PARTY_ACTIVE_MAX = 3;
inline constexpr uint32 GF_FORMATION_MAX = 6;

inline constexpr uint32 GF_DRIVER_MAX = 16;
inline constexpr uint32 GF_DRIVER_BLADE_SLOT_MAX = 3;
inline constexpr uint32 GF_DRIVER_BLADE_SLOT_HIKARI = 3;
inline constexpr uint32 GF_DRIVER_BLADE_SLOT_PNEUMA = 4;
inline constexpr uint32 GF_DRIVER_BLADE_SLOT_MOMO = 5;
inline constexpr uint32 GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE = 5;
inline constexpr uint32 GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO = 6;
inline constexpr uint32 GF_BLADE_WEAPON_SLOT_MAX = 4;
inline constexpr uint32 GF_DRIVER_LEVEL_MAX = 99;
inline constexpr uint32 GF_DRIVER_HP_MAX = 9999;
inline constexpr uint32 GF_DRIVER_STR_MAX = 999;
inline constexpr uint32 GF_DRIVER_ETH_MAX = 999;
inline constexpr uint32 GF_DRIVER_DEX_MAX = 999;
inline constexpr uint32 GF_DRIVER_AGI_MAX = 999;
inline constexpr uint32 GF_DRIVER_LUK_MAX = 999;
inline constexpr uint32 GF_DRIVER_IDEA_LEVEL_MAX = 10;
inline constexpr uint32 GF_DRIVER_IDEA_LEVEL_ADD_MAX = 15;
inline constexpr uint32 GF_DRIVER_ACCESSORY_MAX = 3;
inline constexpr uint32 GF_DRIVER_POUCH_MAX = 3;
inline constexpr uint32 GF_DRIVER_ARTS_MAX = 3;
inline constexpr uint32 GF_DRIVER_ARTS_LEVEL_MAX = 5;
inline constexpr uint32 GF_DRIVER_SKILL_LINE_MAX = 5;
inline constexpr uint32 GF_DRIVER_SKILL_LEVEL_MAX = 3;
inline constexpr uint32 GF_DRIVER_SKILL_ROUND_MAX = 2;
inline constexpr uint32 GF_DRIVER_SKILL_MAX = GF_DRIVER_SKILL_LINE_MAX * GF_DRIVER_SKILL_LEVEL_MAX;

inline constexpr uint32 GF_BLADE_MAX = 422;
inline constexpr uint32 GF_BLADE_EXTRA_PART_MAX = 4;
inline constexpr uint32 GF_BLADE_ARTS_MAX = 3;
inline constexpr uint32 GF_BLADE_SUPPORT_ARTS_MAX = 3;
inline constexpr uint32 GF_BLADE_SKILL_MAX = 3;
inline constexpr uint32 GF_BLADE_FIELD_SKILL_MAX = 3;
inline constexpr uint32 GF_BLADE_FAVORITE_MAX = 2;
inline constexpr uint32 GF_BLADE_ORB_MAX = 3;
inline constexpr uint32 GF_BLADE_ACHIEV_LINE_MAX = GF_BLADE_ARTS_MAX + GF_BLADE_SKILL_MAX + GF_BLADE_FIELD_SKILL_MAX + 1;
inline constexpr uint32 GF_BLADE_ACHIEV_LEVEL_MAX = 5;
inline constexpr uint32 GF_BLADE_ACHIEV_MAX = GF_BLADE_ACHIEV_LINE_MAX * GF_BLADE_ACHIEV_LEVEL_MAX;

inline constexpr uint32 GF_HANA_ARTS_ENHANCE_MAX = 3;
inline constexpr uint32 GF_HANA_SUPPORT_ARTS_MAX = 3;
inline constexpr uint32 GF_HANA_SKILL_MAX = 3;
inline constexpr uint32 GF_HANA_SKILL_EX_MAX = 3;
inline constexpr uint32 GF_HANA_POWER_RANK_MAX = 20;

inline constexpr uint32 GF_ENEMY_LEVEL_MAX = 999;
inline constexpr uint32 GF_ENEMY_HP_MAX = 9999;
inline constexpr uint32 GF_ENEMY_STR_MAX = 9999;
inline constexpr uint32 GF_ENEMY_ETH_MAX = 9999;
inline constexpr uint32 GF_ENEMY_DEX_MAX = 9999;
inline constexpr uint32 GF_ENEMY_AGI_MAX = 999;
inline constexpr uint32 GF_ENEMY_LUK_MAX = 999;
inline constexpr uint32 GF_ENEMY_ARTS_MAX = 16;

inline constexpr uint32 GF_WEAPON_TYPE_MAX = 38;
inline constexpr uint32 GF_WEAPON_TYPE_ARTS_MAX = 4;

inline constexpr uint32 GF_ITEM_STACK_MAX = 999;

inline constexpr uint32 GF_POUCH_BUFF_EFFECT_MAX = 3;

inline constexpr uint32 GF_DEVELOP_LEVEL_MAX = 5;
inline constexpr uint32 GF_DEVELOP_POINT_MAX = 99999;

inline constexpr uint32 GF_MERC_LEVEL_MAX = 5;
inline constexpr uint32 GF_MERC_TEAM_MAX = 3;
inline constexpr uint32 GF_MERC_TEAM_BLADE_MAX = 6;
inline constexpr uint32 GF_MERC_MISSION_COND_MAX = 3;
inline constexpr uint32 GF_MERC_POINT_MAX = 99999;

inline constexpr uint32 GF_APPEND_MAX = 10;

inline constexpr uint32 GF_HAND_RIGHT = 0;
inline constexpr uint32 GF_HAND_LEFT = 1;
inline constexpr uint32 GF_HAND_COUNT = 2;

inline constexpr uint32 GF_SAVE_SLOT_AUTO = 22;

inline constexpr uint32 GF_BGM_TRACK_BRANCH_MAX = 4;

inline constexpr uint32 GF_WP_MAX = 9999999;
inline constexpr uint32 GF_SP_MAX = 9999999;
inline constexpr uint32 GF_EXP_MAX = 999999999;
inline constexpr uint32 GF_TRUST_POINT_MAX = 9999;
inline constexpr uint32 GF_GOLD_MAX = 999999999;
inline constexpr uint32 GF_COIN_MAX = 9999;
inline constexpr uint32 GF_ETHER_CRYSTAL_MAX = 999999999;
inline constexpr uint32 GF_ETHER_CUBE_MAX = 99999;
inline constexpr uint32 GF_ARENA_SCORE_MAX = 99999;

inline constexpr uint32 GF_CHAPTER_MIN = 1;
inline constexpr uint32 GF_CHAPTER_MAX = 10;

inline constexpr uint32 GF_ELEMENTAL_COMBO_ROUTE_MAX = 7;

#define GF_SCENARIO(chapter, index) (((chapter) * 1000) + (index))

MM_FORWARD_DECL(using GfDriverIdList = mm::InlineVector<uint16, GF_DRIVER_MAX>);
MM_FORWARD_DECL(using GfBladeIdList = mm::InlineVector<uint16, GF_BLADE_MAX>);
MM_FORWARD_DECL(using GfWeaponTypeIdList = mm::InlineVector<uint16, GF_WEAPON_TYPE_MAX>);

enum GfDriverId : uint16
{
	GfDriverId_Rex = 1,
	GfDriverId_Nia = 2,
	GfDriverId_Sieg = 3,
	GfDriverId_Tora = 4,
	GfDriverId_Vandamme = 5,
	GfDriverId_Melef = 6,
	GfDriverId_Shin = 7,
	GfDriverId_Metsu = 8,
	GfDriverId_Shin_Pc = 9,
	GfDriverId_Sieg_Hood = 10,
	GfDriverId_Rex_Helmet = 11,
	GfDriverId_Shin_Challenge = 12,
};

enum GfBladeId : uint16
{
	GfBladeId_START = 1001,
	GfBladeId_Homura = 1001,
	GfBladeId_Hikari = 1002,
	GfBladeId_Pneuma = 1003,
	GfBladeId_Byakko = 1004,
	GfBladeId_HanaJS = 1005,
	GfBladeId_HanaJK = 1006,
	GfBladeId_HanaJD = 1007,
	GfBladeId_Suzaku = 1008,
	GfBladeId_Kagutsuchi = 1009,
	GfBladeId_Saika = 1010,
	GfBladeId_Nia = 1011,
	GfBladeId_RexDummy = 1012,
	GfBladeId_ShinDummy = 1013,
	GfBladeId_Wadatsumi = 1014,
	GfBladeId_Guren = 1015,
	GfBladeId_Djikarao = 1016,
	GfBladeId_Vasara = 1017,
	GfBladeId_Mei = 1018,
	GfBladeId_Menou = 1019,
	GfBladeId_Yuuou = 1020,
	GfBladeId_Idaten = 1021,
	GfBladeId_Kubira = 1022,
	GfBladeId_Kasane = 1023,
	GfBladeId_Mikumari = 1024,
	GfBladeId_Seori = 1025,
	GfBladeId_Tokiha = 1026,
	GfBladeId_Zakuro = 1027,
	GfBladeId_Azami = 1028,
	GfBladeId_Nanakoori = 1029,
	GfBladeId_Nyuutsu = 1030,
	GfBladeId_Uka = 1031,
	GfBladeId_Rinne = 1032,
	GfBladeId_Musubi = 1033,
	GfBladeId_Shiki = 1034,
	GfBladeId_Raiko = 1035,
	GfBladeId_Yaegiri = 1036,
	GfBladeId_Ibuki = 1037,
	GfBladeId_Hotaru = 1038,
	GfBladeId_KOS_MOS = 1039,
	GfBladeId_Teni = 1040,
	GfBladeId_Tsuki = 1041,
	GfBladeId_Zantetsu_Metsu = 1042,
	GfBladeId_Yoshitsune = 1043,
	GfBladeId_Benkei = 1044,
	GfBladeId_Satahiko = 1045,
	GfBladeId_Kamui = 1046,
	GfBladeId_Ragou = 1047,
	GfBladeId_Ootsuchi = 1048,
	GfBladeId_Zantetsu = 1049,
	GfBladeId_Kubira_Powered = 1050,
	GfBladeId_Common_Male_Axe = 1051,
	GfBladeId_Common_Male_Lance = 1052,
	GfBladeId_Common_Male_EtherCannon = 1053,
	GfBladeId_Common_Male_Hammer = 1054,
	GfBladeId_Common_Male_Katana = 1055,
	GfBladeId_Common_Male_Ball = 1056,
	GfBladeId_Common_Male_KnuckleClaws = 1057,
	GfBladeId_Common_Male2_Axe = 1058,
	GfBladeId_Common_Male2_Lance = 1059,
	GfBladeId_Common_Male2_EtherCannon = 1060,
	GfBladeId_Common_Male2_Hammer = 1061,
	GfBladeId_Common_Male2_Katana = 1062,
	GfBladeId_Common_Male2_Ball = 1063,
	GfBladeId_Common_Male2_KnuckleClaws = 1064,
	GfBladeId_Common_Female_Axe = 1065,
	GfBladeId_Common_Female_Lance = 1066,
	GfBladeId_Common_Female_EtherCannon = 1067,
	GfBladeId_Common_Female_Hammer = 1068,
	GfBladeId_Common_Female_Katana = 1069,
	GfBladeId_Common_Female_Ball = 1070,
	GfBladeId_Common_Female_KnuckleClaws = 1071,
	GfBladeId_Common_Animal_TwinRings = 1072,
	GfBladeId_ShinDummy_Pc = 1073,
	GfBladeId_PneumaHikari = 1074,
	GfBladeId_Sever_Enemy = 1077,
	GfBladeId_Kamui_Enemy_WingsClosed = 1078,
	GfBladeId_Kamui_Enemy = 1079,
	GfBladeId_Ragou_Enemy = 1080,
	GfBladeId_Ootsuchi_Enemy = 1081,
	GfBladeId_CommonEnemy_MaleWhite_Lance = 1082,
	GfBladeId_CommonEnemy_MaleWhite_Axe = 1083,
	GfBladeId_CommonEnemy_MaleWhite_Katana = 1084,
	GfBladeId_CommonEnemy_FemaleWhite_Lance = 1085,
	GfBladeId_CommonEnemy_FemaleWhite_Axe = 1086,
	GfBladeId_CommonEnemy_FemaleWhite_Katana = 1087,
	GfBladeId_CommonEnemy_Male2White_Lance = 1088,
	GfBladeId_CommonEnemy_Male2White_Axe = 1089,
	GfBladeId_CommonEnemy_Male2White_Katana = 1090,
	GfBladeId_CommonEnemy_AnimalWhite_TwinRings = 1091,
	GfBladeId_CommonEnemy_MaleBlack_Lance = 1092,
	GfBladeId_CommonEnemy_MaleBlack_Axe = 1093,
	GfBladeId_CommonEnemy_MaleBlack_Katana = 1094,
	GfBladeId_CommonEnemy_FemaleBlack_Lance = 1095,
	GfBladeId_CommonEnemy_FemaleBlack_Axe = 1096,
	GfBladeId_CommonEnemy_FemaleBlack_Katana = 1097,
	GfBladeId_CommonEnemy_Male2Black_Lance = 1098,
	GfBladeId_CommonEnemy_Male2Black_Axe = 1099,
	GfBladeId_CommonEnemy_Male2Black_Katana = 1100,
	GfBladeId_CommonEnemy_AnimalBlack_TwinRings = 1101,
	GfBladeId_Kagutsuchi_Enemy = 1103,
	GfBladeId_T_Elos = 1104,
	GfBladeId_Hanabuster = 1105,
	GfBladeId_Shulk = 1106,
	GfBladeId_Fiorung = 1107,
	GfBladeId_Kamuya = 1108,
	GfBladeId_Hibana = 1109,
	GfBladeId_ShinDummy_Challenge = 1110,
	GfBladeId_Elma = 1111,
	GfBladeId_Momo = 1113,
	GfBladeId_MomoImaginary = 1114,
	GfBladeId_END = 1999,
};

enum GfNpcId : uint16
{
	GfNpcId_START = 2001,
	GfNpcId_Jiji = 2001,
	GfNpcId_ChairmanBan = 2002,
	GfNpcId_Punin = 2003,
	GfNpcId_Nirunii = 2004,
	GfNpcId_Muimui = 2005,
	GfNpcId_Minstrel1 = 3360,
	GfNpcId_Minstrel2 = 3361,
	GfNpcId_Minstrel3 = 3362,
	GfNpcId_Minstrel4 = 3363,
	GfNpcId_Minstrel5 = 3445,
	GfNpcId_NoponArchsage = 3523,
	GfNpcId_Minstrel6 = 3643,
	GfNpcId_Minstrel7 = 3644,
	GfNpcId_Minstrel8 = 3645,
	GfNpcId_Minstrel9 = 3646,
	GfNpcId_Minstrel10 = 3647,
	GfNpcId_Minstrel11 = 3648,
	GfNpcId_Minstrel12 = 3649,
	GfNpcId_Seiryu = 3661,
	GfNpcId_END = 3999,
};

enum GfAccessoryItemId : uint16
{
	GfAccessoryItemId_START = 1,
	GfAccessoryItemId_END = 4999,
};

enum GfWeaponItemId : uint16
{
	GfWeaponItemId_START = 5001,
	GfWeaponItemId_END = 9999,
};

enum GfWeaponChipItemId : uint16
{
	GfWeaponChipItemId_START = 10001,
	GfWeaponChipItemId_END = 14999,
};

enum GfEmptyOrbItemId : uint16
{
	GfEmptyOrbItemId_START = 15001,
	GfEmptyOrbItemId_END = 16999,
};

enum GfOrbItemId : uint16
{
	GfOrbItemId_START = 17001,
	GfOrbItemId_END = 19999,
};

enum GfSalvageItemId : uint16
{
	GfSalvageItemId_START = 20001,
	GfSalvageItemId_END = 24999,
};

enum GfPreciousItemId : uint16
{
	GfPreciousItemId_START = 25001,
	GfPreciousItemId_NoponDoubloon = 25027,
	GfPreciousItemId_AdvancedGameOption = 25495,
	GfPreciousItemId_AdvancedDifficulty = 25496,
	GfPreciousItemId_Deeds_First = 25249,
	GfPreciousItemId_Deeds_Last = 25300,
	GfPreciousItemId_PouchOpen = 25305,
	GfPreciousItemId_WeaponManualLow = 25405,
	GfPreciousItemId_WeaponManualMedium = 25406,
	GfPreciousItemId_WeaponManualHigh = 25407,
	GfPreciousItemId_BladeOwnerChange = 25408,
	GfPreciousItemId_DlcQuest1 = 25410,
	GfPreciousItemId_DlcQuest2 = 25411,
	GfPreciousItemId_DlcQuest3 = 25412,
	GfPreciousItemId_DlcQuest4 = 25413,
	GfPreciousItemId_DlcQuest5 = 25414,
	GfPreciousItemId_DlcQuest6 = 25415,
	GfPreciousItemId_DlcQuest7 = 25416,
	GfPreciousItemId_DlcQuest8 = 25417,
	GfPreciousItemId_DlcQuest9 = 25418,
	GfPreciousItemId_DlcQuest10 = 25419,
	GfPreciousItemId_DlcQuest11 = 25420,
	GfPreciousItemId_DlcQuest12 = 25421,
	GfPreciousItemId_DlcQuest13 = 25422,
	GfPreciousItemId_DlcQuest14 = 25423,
	GfPreciousItemId_DlcQuest15 = 25424,
	GfPreciousItemId_DlcQuest16 = 25425,
	GfPreciousItemId_DlcQuest17 = 25426,
	GfPreciousItemId_DlcQuest18 = 25427,
	GfPreciousItemId_DlcQuest19 = 25428,
	GfPreciousItemId_DlcQuest20 = 25429,
	GfPreciousItemId_BattleChallengeEnable = 25443,
	GfPreciousItemId_EquipSlotExpand = 25450,
	GfPreciousItemId_HanaBusterQuest = 25467,
	GfPreciousItemId_ShulkFiorungField = 25472,
	GfPreciousItemId_BattleChallengeEnable2 = 25497,
	GfPreciousItemId_KamuyaEnable = 25498,
	GfPreciousItemId_HibanaEnable = 25499,
	GfPreciousItemId_NanakooriVocal = 25175,
	GfPreciousItemId_NanakooriVisual = 25176,
	GfPreciousItemId_NanakooriSoul = 25177,
	GfPreciousItemId_END = 25499,
};

enum GfPreciousExItemId : uint16
{
	GfPreciousExItemId_START = 25501,
	GfPreciousExItemId_ToraIdeaBravery = 25537,
	GfPreciousExItemId_ToraIdeaTruth = 25538,
	GfPreciousExItemId_ToraIdeaCompassion = 25539,
	GfPreciousExItemId_ToraIdeaJustice = 25540,
	GfPreciousExItemId_ElmaField = 25541,
	GfPreciousExItemId_BattleChallengeTreasureUp = 25542,
	GfPreciousExItemId_BattleChallengeTreasureUp2 = 25543,
	GfPreciousExItemId_END = 25999,
};

enum GfInfoItemId : uint16
{
	GfInfoItemId_START = 26001,
	GfInfoItemId_END = 26999,
};

enum GfEventItemId : uint16
{
	GfEventItemId_START = 27001,
	GfEventItemId_END = 27999,
};

enum GfCollectionItemId : uint16
{
	GfCollectionItemId_START = 30001,
	GfCollectionItemId_END = 34999,
};

enum GfTreasureItemId : uint16
{
	GfTreasureItemId_START = 35001,
	GfTreasureItemId_END = 39999,
};

enum GfFavoriteItemId : uint16
{
	GfFavoriteItemId_START = 40001,
	GfFavoriteItemId_YuuouCook1 = 40108,
	GfFavoriteItemId_YuuouCook2 = 40110,
	GfFavoriteItemId_HomuraCook1 = 40260,
	GfFavoriteItemId_HomuraCook2 = 40268,
	GfFavoriteItemId_MusubiCook1 = 40269,
	GfFavoriteItemId_MusubiCook2 = 40272,
	GfFavoriteItemId_YuuouCook3 = 40278,
	GfFavoriteItemId_YuuouCook4 = 40281,
	GfFavoriteItemId_TsukiCook1 = 40290,
	GfFavoriteItemId_TsukiCook2 = 40294,
	GfFavoriteItemId_MusubiCook3 = 40305,
	GfFavoriteItemId_MeiCook1 = 40307,
	GfFavoriteItemId_MeiCook2 = 40311,
	GfFavoriteItemId_HomuraCook3 = 40312,
	GfFavoriteItemId_END = 40999,
};

enum GfCoreCrystalItemId : uint16
{
	GfCoreCrystalItemId_START = 45001,
	GfCoreCrystalItemId_Kasandra = 45002,
	GfCoreCrystalItemId_Rinne = 45003,
	GfCoreCrystalItemId_Teni = 45004,
	GfCoreCrystalItemId_Wadatsumi = 45005,
	GfCoreCrystalItemId_Mikumari = 45006,
	GfCoreCrystalItemId_Seori = 45007,
	GfCoreCrystalItemId_Musubi = 45008,
	GfCoreCrystalItemId_Suzaku = 45009,
	GfCoreCrystalItemId_Initial = 45010,
	GfCoreCrystalItemId_Common = 45011,
	GfCoreCrystalItemId_Rare = 45012,
	GfCoreCrystalItemId_Legendary = 45013,
	GfCoreCrystalItemId_Djikarao = 45016,
	GfCoreCrystalItemId_Kamuya = 45056,
	GfCoreCrystalItemId_Hibana = 45057,
	GfCoreCrystalItemId_END = 49999,
};

enum GfBoosterItemId : uint16
{
	GfBoosterItemId_START = 50001,
	GfBoosterItemId_END = 54999,
};

enum GfHealPotionItemId : uint16
{
	GfHealPotionItemId_START = 55001,
	GfHealPotionItemId_END = 55999,
};

enum GfHanaRoleItemId : uint16
{
	GfHanaRoleItemId_START = 56001,
	GfHanaRoleItemId_END = 56999,
};

enum GfHanaAttributeItemId : uint16
{
	GfHanaAttributeItemId_START = 57001,
	GfHanaAttributeItemId_END = 57999,
};

enum GfHanaArtsEnhanceItemId : uint16
{
	GfHanaArtsEnhanceItemId_START = 58001,
	GfHanaArtsEnhanceItemId_END = 58999,
};

enum GfHanaSupportArtsItemId : uint16
{
	GfHanaSupportArtsItemId_START = 59001,
	GfHanaSupportArtsItemId_END = 59999,
};

enum GfHanaSkillItemId : uint16
{
	GfHanaSkillItemId_START = 60001,
	GfHanaSkillItemId_END = 60999,
};

enum GfHanaCrystalItemId : uint16
{
	GfHanaCrystalItemId_START = 61001,
	GfHanaCrystalItemId_Perfect = 61004,
	GfHanaCrystalItemId_END = 61999,
};

enum GfWeaponTypeId : uint16
{
	GfWeaponTypeId_START = 1,
	GfWeaponTypeId_GrailSword = 1,
	GfWeaponTypeId_Scimitar = 2,
	GfWeaponTypeId_TwinRings = 3,
	GfWeaponTypeId_HanaShield = 4,
	GfWeaponTypeId_HanaArms = 5,
	GfWeaponTypeId_HanaSaber = 6,
	GfWeaponTypeId_Sabers = 7,
	GfWeaponTypeId_Greatsword = 8,
	GfWeaponTypeId_TwinScythes = 9,
	GfWeaponTypeId_Axe = 10,
	GfWeaponTypeId_Lance = 11,
	GfWeaponTypeId_EtherCannon = 12,
	GfWeaponTypeId_Hammer = 13,
	GfWeaponTypeId_Katana = 14,
	GfWeaponTypeId_Ball = 15,
	GfWeaponTypeId_KnuckleClaws = 16,
	GfWeaponTypeId_Broadsword = 17,
	GfWeaponTypeId_Nodachi = 18,
	GfWeaponTypeId_Tonfa = 19,
	GfWeaponTypeId_Sickle = 20,
	GfWeaponTypeId_Naginata = 21,
	GfWeaponTypeId_Fan = 22,
	GfWeaponTypeId_Kodachi = 23,
	GfWeaponTypeId_Cannon = 24,
	GfWeaponTypeId_Gauntlets = 25,
	GfWeaponTypeId_TonfaPc = 26,
	GfWeaponTypeId_Monado = 33,
	GfWeaponTypeId_Knives = 34,
	GfWeaponTypeId_DualSwords = 35,
	GfWeaponTypeId_Uchigatana = 36,
	GfWeaponTypeId_END = 36,
};

enum GfEnemyArrangeId : uint16
{
	GfEnemyArrangeId_GulaBattleship = 192,
	GfEnemyArrangeId_Benkei = 239,
	GfEnemyArrangeId_Serpent = 247,
	GfEnemyArrangeId_AionElysium = 265,
	GfEnemyArrangeId_AionSecondBattle = 275,
	GfEnemyArrangeId_TyrantGiantBeastKurodil = 1022,
	GfEnemyArrangeId_TemperantiaBossCord = 1342,
	GfEnemyArrangeId_DonAuraGarlus = 1683,
};

enum GfMapId : uint16
{
	GfMapId_Seiryuu = 2,
	GfMapId_Avaritia = 3,
	GfMapId_CSEVMaelstrom = 4,
	GfMapId_AncientShip = 5,
	GfMapId_Gula = 6,
	GfMapId_GulaFlashback = 7,
	GfMapId_GulaSuperbiaBattleship = 8,
	GfMapId_Invidia = 9,
	GfMapId_Superbia = 10,
	GfMapId_Temperantia = 11,
	GfMapId_Arcadia = 12,
	GfMapId_Luxuria = 13,
	GfMapId_Liberalitas = 14,
	GfMapId_ElpisSpiritCave = 15,
	GfMapId_CliffOfMors = 16,
	GfMapId_CliffOfMorsFlashback = 17,
	GfMapId_LandOfMors = 18,
	GfMapId_LandOfMorsFlashback = 19,
	GfMapId_WorldTree = 20,
	GfMapId_FirstLowEarthOrbitStation = 21,
	GfMapId_DreamworldEden = 22,
	GfMapId_Acedia = 23,
	GfMapId_Ira = 52,
	GfMapId_LandOfChallenge = 58,
};

enum GfZoneId : uint16
{
	GfZoneId_Avaritia = 1,
	GfZoneId_Gula = 2,
	GfZoneId_Invidia = 3,
	GfZoneId_Superbia = 4,
	GfZoneId_Liberalitas = 5,
	GfZoneId_Acedia = 6,
	GfZoneId_Luxuria = 7,
	GfZoneId_ElpisSpiritCave = 8,
};

enum GfShopId : uint16
{
	GfShopId_TutorialDeeds = 39,
	GfShopId_HomuraCooking1 = 186,
	GfShopId_HomuraCooking2 = 187,
	GfShopId_HomuraCooking3 = 188,
	GfShopId_Minstrel = 222,
	GfShopId_NoponstoneExchange = 256,
};

enum GfSpecialShopId : uint16
{
	GfSpecialShopId_AccessoryTutorial = 1,
	GfSpecialShopId_OrbTutorial = 2,
};

enum GfQuestRewardId : uint16
{
	GfQuestRewardId_KizunaRingComplete = 931,
};

enum GfArenaChallengeId : uint16
{
	GfArenaChallengeId_ShinChallenge = 23,
	GfArenaChallengeId_ElmaEnable = 25,
};

enum GfFieldSkillId : uint16
{
	GfFieldSkillId_Salvage = 9,
	GfFieldSkillId_Kubira = 33,
};

enum GfIconId : uint16
{
	GfIconId_AttributeNone = 158,
	GfIconId_AttributeFire = 159,
	GfIconId_AttributeWater = 160,
	GfIconId_AttributeWind = 161,
	GfIconId_AttributeEarth = 162,
	GfIconId_AttributeVolt = 163,
	GfIconId_AttributeIce = 164,
	GfIconId_AttributeLight = 165,
	GfIconId_AttributeDark = 166,
	GfIconId_WeatherStart = 167,
	GfIconId_Homura = 207,
	GfIconId_Hikari = 208,
	GfIconId_SaikaClearGlasses = 261,
	GfIconId_RexBeginning = 262,
	GfIconId_RexAwakening = 264,
	GfIconId_CommonBladeMale1 = 266,
	GfIconId_CommonBladeMale2 = 267,
	GfIconId_CommonBladeMale3 = 268,
	GfIconId_CommonBladeMale4 = 269,
	GfIconId_CommonBladeFemale1 = 270,
	GfIconId_CommonBladeFemale2 = 271,
	GfIconId_CommonBladeFemale3 = 272,
	GfIconId_CommonBladeFemale4 = 273,
	GfIconId_CommonBladeBrute1 = 274,
	GfIconId_CommonBladeBrute2 = 275,
	GfIconId_CommonBladeBrute3 = 276,
	GfIconId_CommonBladeBrute4 = 277,
	GfIconId_CommonBladeAnimal1 = 278,
	GfIconId_CommonBladeAnimal2 = 279,
#ifdef SWITCH2_EDITION
	GfIconId_Treasure = 413,
	GfIconId_Scenario = 416,
	GfIconId_Quest = 417,
	GfIconId_Objective = 418,
	GfIconId_ShopMercenaries = 420,
	GfIconId_ShopExchangeQuest = 421,
	GfIconId_ShopExchangeCook = 427,
	GfIconId_ShopExchangeCraft = 428,
	GfIconId_ShopWeaponChip = 431,
	GfIconId_ShopInn = 432,
	GfIconId_ShopOrb = 433,
	GfIconId_Access = 454,
	GfIconId_ScenarioMini = 456,
	GfIconId_QuestMini = 457,
	GfIconId_ObjectiveMini = 458,
#else
	GfIconId_Treasure = 412,
	GfIconId_Scenario = 415,
	GfIconId_Quest = 416,
	GfIconId_Objective = 417,
	GfIconId_ShopMercenaries = 419,
	GfIconId_ShopExchangeQuest = 420,
	GfIconId_ShopExchangeCook = 426,
	GfIconId_ShopExchangeCraft = 427,
	GfIconId_ShopWeaponChip = 430,
	GfIconId_ShopInn = 431,
	GfIconId_ShopOrb = 432,
	GfIconId_Access = 453,
	GfIconId_ScenarioMini = 455,
	GfIconId_QuestMini = 456,
	GfIconId_ObjectiveMini = 457,
#endif
};

enum GfMountId : uint16
{
	GfMountId_Teni = 10,
	GfMountId_TrinityHomura = 11,
	GfMountId_TrinityNia = 12,
	GfMountId_Kamui = 13,
};

enum GfFieldWildcardId : uint16
{
	GfFieldWildcardId_EffectDistance = 1,
	GfFieldWildcardId_CollectEffectHeight = 2,
	GfFieldWildcardId_CollectNameTextId = 3,
	GfFieldWildcardId_CollectWait = 4,
	GfFieldWildcardId_CollectBladeDelay = 5,
	GfFieldWildcardId_CollectBladeDistance = 6,
	GfFieldWildcardId_CollectOffsetId = 7,
	GfFieldWildcardId_GoldS = 8,
	GfFieldWildcardId_GoldM = 9,
	GfFieldWildcardId_GoldL = 10,
	GfFieldWildcardId_GoldLL = 11,
	GfFieldWildcardId_IconDistance = 12,
	GfFieldWildcardId_NameDistance = 13,
	GfFieldWildcardId_EventNameDistance = 14,
	GfFieldWildcardId_ScenarioIconId = 15,
	GfFieldWildcardId_QuestIconId = 16,
	GfFieldWildcardId_ObjectiveIconId = 17,
	GfFieldWildcardId_TalkIconId = 19,
	GfFieldWildcardId_FieldSkillIconId = 20,
	GfFieldWildcardId_TalkActionTextId = 21,
	GfFieldWildcardId_SalvageActionTextId = 22,
	GfFieldWildcardId_TreasureBoxActionTextId = 23,
	GfFieldWildcardId_CollectActionTextId = 24,
	GfFieldWildcardId_ElevatorActionTextId = 25,
	GfFieldWildcardId_WarpActionTextId = 26,
	GfFieldWildcardId_JumpActionTextId = 27,
	GfFieldWildcardId_KizunaActionTextId = 28,
	GfFieldWildcardId_GraveActionTextId = 29,
	GfFieldWildcardId_ActionDistance = 30,
	GfFieldWildcardId_SalvageOffsetId = 32,
	GfFieldWildcardId_PreciousEffectDistance = 34,
	GfFieldWildcardId_PreciousEffectHeight = 35,
	GfFieldWildcardId_DoorActionTextId = 36,
	GfFieldWildcardId_JumpWallOffsetId = 37,
	GfFieldWildcardId_ClimbingIconId = 38,
	GfFieldWildcardId_GraveOffsetId = 39,
	GfFieldWildcardId_GraveNameTextId = 40,
	GfFieldWildcardId_GraveNameDistance = 41,
	GfFieldWildcardId_PreciousIconOffsetId = 42,
	GfFieldWildcardId_TreasureBoxDigTextId = 43,
	GfFieldWildcardId_TreasureBoxDigOffsetId = 44,
	GfFieldWildcardId_TreasureBoxDigActionTextId = 45,
	GfFieldWildcardId_TalkDevelopPointLevel1 = 46,
	GfFieldWildcardId_TalkDevelopPointLevel2 = 47,
	GfFieldWildcardId_TalkDevelopPointLevel3 = 48,
	GfFieldWildcardId_TalkDevelopPointLevel4 = 49,
	GfFieldWildcardId_TalkDevelopPointLevel5 = 50,
	GfFieldWildcardId_TalkBonusIconId = 51,
	GfFieldWildcardId_MoveSpeedChangeTime = 52,
	GfFieldWildcardId_MercenariesLevel2QuestId = 53,
	GfFieldWildcardId_MercenariesLevel3QuestId = 54,
	GfFieldWildcardId_MercenariesLevel4QuestId = 55,
	GfFieldWildcardId_MercenariesLevel5QuestId = 56,
	GfFieldWildcardId_IconNameDistanceFactor = 57,
	GfFieldWildcardId_SalvageEnemyDistance = 58,
	GfFieldWildcardId_MercenariesLevel1PointMax = 59,
	GfFieldWildcardId_MercenariesLevel2PointMax = 60,
	GfFieldWildcardId_MercenariesLevel3PointMax = 61,
	GfFieldWildcardId_MercenariesLevel4PointMax = 62,
	GfFieldWildcardId_BladeRank2KizunaRingMin = 63,
	GfFieldWildcardId_BladeRank3KizunaRingMin = 64,
	GfFieldWildcardId_BladeRank4KizunaRingMin = 65,
	GfFieldWildcardId_BladeRank5KizunaRingMin = 66,
	GfFieldWildcardId_KizunaOffsetId = 67,
	GfFieldWildcardId_TalkDevelopPointOther = 70,
	GfFieldWildcardId_BattleChallengeRewardNameTextId = 71,
	GfFieldWildcardId_BattleChallengeRewardOffsetId = 72,
	GfFieldWildcardId_BattleChallengeRewardPopInterval = 81,
	GfFieldWildcardId_BattleChallengeRewardDepopWait = 82,
	GfFieldWildcardId_BattleChallengePortalWait = 85,
	GfFieldWildcardId_BattleChallengeNextWaveWait = 86,
	GfFieldWildcardId_ShinChallengeSpeedRate = 92,
	GfFieldWildcardId_ShinChallengeDropItemCollectDistance = 93,
};

enum GfSystemBalanceId : uint16
{
	GfSystemBalanceId_DriverKizunaRingLevel2Unlock = 136,
	GfSystemBalanceId_DriverKizunaRingLevel3Unlock = 137,
	GfSystemBalanceId_MinigameEtherBadgeMultiplier = 140,
	GfSystemBalanceId_MinigameHpBadgeMultiplier = 141,
	GfSystemBalanceId_MinigamePerfectBadgeMultiplier = 142,
	GfSystemBalanceId_MinigameNoKillBadgeMultiplier = 143,
};

enum GfBladeCreateConfigId : uint16
{
	GfBladeCreateConfigId_AssureBase = 40,
	GfBladeCreateConfigId_AssureMul = 41,
	GfBladeCreateConfigId_AttributeDefaultRatio = 42,
	GfBladeCreateConfigId_KizunaRingCompleteReward = 49,
};

enum GfDevelopConfigId : uint16
{
	GfDevelopConfigId_ShopRate = 1,
	GfDevelopConfigId_Level1Point = 3,
};

enum GfFieldSkillRandomId : uint16
{
	GfFieldSkillRandomId_Salvage = 8,
};

enum GfEnhanceEffectId : uint16
{
	GfEnhanceEffectId_MaxHPBoost = 1,
	GfEnhanceEffectId_StrengthBoost = 2,
	GfEnhanceEffectId_EtherBoost = 3,
	GfEnhanceEffectId_DexterityBoost = 4,
	GfEnhanceEffectId_AgilityBoost = 5,
	GfEnhanceEffectId_LuckBoost = 6,
	GfEnhanceEffectId_CriticalRateBoost = 7,
	GfEnhanceEffectId_PhysicalDefenseBoost = 8,
	GfEnhanceEffectId_EtherDefenseBoost = 9,
	GfEnhanceEffectId_GuardRateBoost = 10,
	GfEnhanceEffectId_MaxHPUp = 11,
	GfEnhanceEffectId_StrengthUp = 12,
	GfEnhanceEffectId_EtherUp = 13,
	GfEnhanceEffectId_DexterityUp = 14,
	GfEnhanceEffectId_AgilityUp = 15,
	GfEnhanceEffectId_LuckUp = 16,
	GfEnhanceEffectId_CriticalRateUp = 17,
	GfEnhanceEffectId_PhysicalDefenseUp = 18,
	GfEnhanceEffectId_EtherDefenseUp = 19,
	GfEnhanceEffectId_GuardRateUp = 20,
	GfEnhanceEffectId_DefenseUp = 146,
	GfEnhanceEffectId_ItemCollectRangeUp = 251,
	GfEnhanceEffectId_TerrainDamageDown = 264,
};

enum GfTutorialId : uint16
{
	GfTutorialId_DrawWeapon = 1,
	GfTutorialId_AutoAttack = 2,
	GfTutorialId_DriverArts = 3,
	GfTutorialId_HealPotion = 4,
	GfTutorialId_Angry = 5,
	GfTutorialId_Kizuna = 6,
	GfTutorialId_BladeArts1 = 7,
	GfTutorialId_ElementalCombo = 8,
	GfTutorialId_ElementalComboTry = 9,
	GfTutorialId_SupportArts = 10,
	GfTutorialId_Party = 11,
	GfTutorialId_BladeArts2 = 12,
	GfTutorialId_ElementalComboParty = 13,
	GfTutorialId_ElementalComboRequest = 14,
	GfTutorialId_Hate = 15,
	GfTutorialId_ElementalEffect = 16,
	GfTutorialId_SpAttack = 17,
	GfTutorialId_Rally = 18,
	GfTutorialId_AnchorShotPowerup = 19,
	GfTutorialId_FightCombo = 20,
	GfTutorialId_ChainAttack = 21,
	GfTutorialId_Awakening = 22,
	GfTutorialId_CancelCombo = 24,
	GfTutorialId_AwakeningTry = 26,
	GfTutorialId_BattleChallengeStart = 27,
	GfTutorialId_BattleChallengeEtherCube = 28,
	GfTutorialId_BattleChallengeLose = 29,
	GfTutorialId_BattleChallengeWin = 30,
	GfTutorialId_BattleChallengeNextWave = 32,
	GfTutorialId_BattleChallengeScoreAttack = 33,
	GfTutorialId_BattleChallengeLevelUp = 34,
	GfTutorialId_BattleChallengeThirdParty = 35,
	GfTutorialId_Outfit = 36,
};

enum GfBgmId : uint16
{
	GfBgmId_OCG = 85,
	GfBgmId_WinJingle = 113,
	GfBgmId_LoseJingle = 130,
};

enum GfDropItemId : uint16
{
	GfDropItemId_CollectStart = 3,
	GfDropItemId_Salvage = 8,
	GfDropItemId_Treasure = 9,
	GfDropItemId_GoldS = 10,
	GfDropItemId_GoldM = 11,
	GfDropItemId_GoldL = 12,
	GfDropItemId_GoldLL = 13,
	GfDropItemId_GoldLLL = 14,
	GfDropItemId_WeaponChip = 15,
	GfDropItemId_Accessory = 18,
	GfDropItemId_Orb = 19,
	GfDropItemId_Precious = 23,
	GfDropItemId_Crystal = 24,
	GfDropItemId_EtherCube = 30,
};

enum GfRimBloomId : uint16
{
	GfRimBloomId_Attribute_Start = 1,
	GfRimBloomId_Attribute_End = 8,
	GfRimBloomId_KizunaMax = 9,
	GfRimBloomId_Target = 10,
	GfRimBloomId_OneShotAttribute_Start = 22,
	GfRimBloomId_OneShotAttribute_End = 29,
};

enum GfVolumeFadeId : uint16
{
	GfVolumeFadeId_Attribute_Start = 1,
	GfVolumeFadeId_Attribute_End = 8,
	GfVolumeFadeId_BladeCreate = 9,
	GfVolumeFadeId_Kagutsuchi = 16,
};

enum GfParticleMeshId : uint16
{
	GfParticleMeshId_Attribute_Start = 1,
	GfParticleMeshId_Attribute_End = 8,
	GfParticleMeshId_Portal = 10,
	GfParticleMeshId_Kagutsuchi = 17,
};

enum GfStatsId : uint32
{
	GfStatsId_QuestClear = 1,
	GfStatsId_Jump = 2,
	GfStatsId_Talk = 3,
	GfStatsId_Salvage = 4,
	GfStatsId_CollectTotal = 5,
	GfStatsId_CollectTree = 6,
	GfStatsId_CollectFlower = 7,
	GfStatsId_CollectVegetable = 8,
	GfStatsId_CollectInsect = 9,
	GfStatsId_CollectFish = 10,
	GfStatsId_CollectOre = 11,
	GfStatsId_CollectEnemyDrop = 12,
	GfStatsId_CollectMechanical = 13,
	GfStatsId_TreasureTotal = 14,
	GfStatsId_Treasure = 15,
	GfStatsId_Pouch = 19,
	GfStatsId_MissionClear = 20,
	GfStatsId_Dive = 21,
	GfStatsId_TalkTotal = 22,
	GfStatsId_TalkFirst = 23,
	GfStatsId_TalkGula = 24,
	GfStatsId_TalkInvidia = 25,
	GfStatsId_TalkSuperbia = 26,
	GfStatsId_TalkArcadia = 27,
	GfStatsId_TalkLuxuria = 28,
	GfStatsId_TalkNopon = 29,
	GfStatsId_TalkMale = 30,
	GfStatsId_TalkFemale = 31,
	GfStatsId_Buy = 32,
	GfStatsId_Sell = 33,
	GfStatsId_SalvageShop = 34,
	GfStatsId_Stay = 35,
	GfStatsId_Box = 37,
	GfStatsId_Blade = 38,
	GfStatsId_BladeMale = 39,
	GfStatsId_BladeFemale = 40,
	GfStatsId_BladeAnimal = 41,
	GfStatsId_BladeAxe = 42,
	GfStatsId_BladeLance = 43,
	GfStatsId_BladeEtherCannon = 44,
	GfStatsId_BladeHammer = 45,
	GfStatsId_BladeKatana = 46,
	GfStatsId_BladeBall = 47,
	GfStatsId_BladeKnuckleClaws = 48,
	GfStatsId_BladeCreateTotal = 49,
	GfStatsId_BladeCreate = 50,
	GfStatsId_DiscoverLandmark = 51,
	GfStatsId_DiscoverLocation = 52,
	GfStatsId_DiscoverUnexplored = 53,
	GfStatsId_GoldGetTotal = 54,
	GfStatsId_GoldGet = 55,
	GfStatsId_Gold = 56,
	GfStatsId_BuyGold = 57,
	GfStatsId_BuySalvage = 58,
	GfStatsId_SellGold = 59,
	GfStatsId_WalkTotal = 60,
	GfStatsId_Walk = 61,
	GfStatsId_SwimTotal = 62,
	GfStatsId_Swim = 63,
	GfStatsId_MissionBlade = 64,
	GfStatsId_CollectGetTotal = 65,
	GfStatsId_CollectGet = 66,
	GfStatsId_Crystal = 67,
	GfStatsId_Score = 68,
	GfStatsId_RinneGold = 69,
	GfStatsId_CookHomura = 70,
	GfStatsId_CookYuuou = 71,
	GfStatsId_CookMusubi = 72,
	GfStatsId_CookMei = 73,
	GfStatsId_CookTsuki = 74,
	GfStatsId_KizunatalkTotal = 75,
	GfStatsId_TigerStage4 = 76,
	GfStatsId_TigerStage5 = 77,
	GfStatsId_BladeArts1 = 93,
	GfStatsId_BladeArts2 = 94,
	GfStatsId_BladeArts3 = 95,
	GfStatsId_BladeArtsEx = 96,
	GfStatsId_BladeSupportArts = 97,
	GfStatsId_BladeArtsAll = 98,
	GfStatsId_KillEnemyTotal = 99,
	GfStatsId_KillEnemy = 100,
	GfStatsId_BattleTotal = 101,
	GfStatsId_Battle = 102,
	GfStatsId_BattleMale = 103,
	GfStatsId_BattleFemale = 104,
	GfStatsId_BattleHumanoid = 105,
	GfStatsId_BattleAxe = 106,
	GfStatsId_BattleLance = 107,
	GfStatsId_BattleEtherCannon = 108,
	GfStatsId_BattleHammer = 109,
	GfStatsId_BattleKatana = 110,
	GfStatsId_BattleBall = 111,
	GfStatsId_BattleKnuckleClaws = 112,
	GfStatsId_BattleHomura = 113,
	GfStatsId_CriticalHitTotal = 114,
	GfStatsId_CriticalHit = 115,
	GfStatsId_CriticalAttackTotal = 116,
	GfStatsId_CriticalAttack = 117,
	GfStatsId_KizunaTotal = 118,
	GfStatsId_Kizuna = 119,
	GfStatsId_FightComboTotal = 120,
	GfStatsId_FightCombo = 121,
	GfStatsId_FightComboFinishTotal = 122,
	GfStatsId_FightComboFinish = 123,
	GfStatsId_ElementalComboTotal = 124,
	GfStatsId_ElementalCombo = 125,
	GfStatsId_ElementalComboFinishTotal = 126,
	GfStatsId_ElementalComboFinish = 127,
	GfStatsId_ChainAttackTotal = 128,
	GfStatsId_ChainAttack = 129,
	GfStatsId_ButtonChallengeTotal = 130,
	GfStatsId_ButtonChallenge = 131,
	GfStatsId_HelpTotal = 132,
	GfStatsId_Help = 133,
	GfStatsId_PotionTotal = 134,
	GfStatsId_Potion = 135,
	GfStatsId_AvoidTotal = 136,
	GfStatsId_Avoid = 137,
	GfStatsId_GuardTotal = 138,
	GfStatsId_Guard = 139,
	GfStatsId_ChangeTotal = 140,
	GfStatsId_Change = 141,
	GfStatsId_DamageAddTotal = 142,
	GfStatsId_DamageAdd = 143,
	GfStatsId_DamageTotal = 144,
	GfStatsId_Damage = 145,
	GfStatsId_DamageMaxTotal = 146,
	GfStatsId_DamageMax = 147,
	GfStatsId_RecoverTotal = 148,
	GfStatsId_Recover = 149,
	GfStatsId_BackAttack = 150,
	GfStatsId_BattleWadatsumi = 151,
	GfStatsId_BattleMikumari = 152,
	GfStatsId_BattleSeori = 153,
	GfStatsId_BattleMusubi = 154,
	GfStatsId_OverkillCount = 155,
	GfStatsId_BattleChallengeCube = 156,
	GfStatsId_BattleChallengeCubeTotal = 157,
	GfStatsId_BattleChallengeCount = 158,
	GfStatsId_BattleChallengeTotal = 159,
	GfStatsId_BattleChallengeCount1 = 160,
	GfStatsId_BattleChallengeCount2 = 161,
	GfStatsId_BattleChallengeCount3 = 162,
	GfStatsId_BattleChallengeCount4 = 163,
	GfStatsId_BattleChallengeCount5 = 164,
	GfStatsId_BattleChallengeCount6 = 165,
	GfStatsId_BattleChallengeCount7 = 166,
	GfStatsId_BattleChallengeCount8 = 167,
	GfStatsId_BattleChallengeCount9 = 168,
	GfStatsId_BattleChallengeCount10 = 169,
	GfStatsId_BattleChallengeCount11 = 170,
	GfStatsId_BattleChallengeCount12 = 171,
	GfStatsId_BattleChallengeCount13 = 172,
	GfStatsId_BattleChallengeCount14 = 173,
	GfStatsId_BattleChallengeCount15 = 174,
	GfStatsId_BattleChallengeCount16 = 175,
	GfStatsId_BattleChallengeCount17 = 176,
	GfStatsId_BattleChallengeCount18 = 177,
	GfStatsId_BattleChallengeCount19 = 178,
	GfStatsId_BattleChallengeCount20 = 179,
	GfStatsId_BattleChallengeCount21 = 180,
	GfStatsId_BattleChallengeCount22 = 181,
	GfStatsId_BattleChallengeCount23 = 182,
	GfStatsId_BattleChallengeCount24 = 183,
	GfStatsId_BattleChallengeCountTotal1 = 184,
	GfStatsId_BattleChallengeCountTotal2 = 185,
	GfStatsId_BattleChallengeCountTotal3 = 186,
	GfStatsId_BattleChallengeCountTotal4 = 187,
	GfStatsId_BattleChallengeCountTotal5 = 188,
	GfStatsId_BattleChallengeCountTotal6 = 189,
	GfStatsId_BattleChallengeCountTotal7 = 190,
	GfStatsId_BattleChallengeCountTotal8 = 191,
	GfStatsId_BattleChallengeCountTotal9 = 192,
	GfStatsId_BattleChallengeCountTotal10 = 193,
	GfStatsId_BattleChallengeCountTotal11 = 194,
	GfStatsId_BattleChallengeCountTotal12 = 195,
	GfStatsId_BattleChallengeCountTotal13 = 196,
	GfStatsId_BattleChallengeCountTotal14 = 197,
	GfStatsId_BattleChallengeCountTotal15 = 198,
	GfStatsId_BattleChallengeCountTotal16 = 199,
	GfStatsId_BattleChallengeCountTotal17 = 200,
	GfStatsId_BattleChallengeCountTotal18 = 201,
	GfStatsId_BattleChallengeCountTotal19 = 202,
	GfStatsId_BattleChallengeCountTotal20 = 203,
	GfStatsId_BattleChallengeCountTotal21 = 204,
	GfStatsId_BattleChallengeCountTotal22 = 205,
	GfStatsId_BattleChallengeCountTotal23 = 206,
	GfStatsId_BattleChallengeCountTotal24 = 207,
	GfStatsId_BattleChallengeCount25 = 208,
	GfStatsId_BattleChallengeCount26 = 209,
	GfStatsId_BattleChallengeCount27 = 210,
	GfStatsId_BattleChallengeCountTotal25 = 211,
	GfStatsId_BattleChallengeCountTotal26 = 212,
	GfStatsId_BattleChallengeCountTotal27 = 213,
};

enum GfWeatherType : uint32
{
	GfWeatherType_None = 0,
	GfWeatherType_Overcast = 1,
	GfWeatherType_Lightning = 2,
	GfWeatherType_Rain = 3,
	GfWeatherType_Thunderstorm = 4,
	GfWeatherType_Storm = 5,
	GfWeatherType_Fog = 6,
	GfWeatherType_Snow = 7,
	GfWeatherType_Sandstorm = 8,
	GfWeatherType_CrystalSquall = 9,
	GfWeatherType_SurfaceHeat = 10,
	GfWeatherType_NightIncense = 11,
	GfWeatherType_Overcast2 = 12,
	GfWeatherType_Aurora = 13,
	GfWeatherType_CloudSeaMist = 14,
	GfWeatherType_COUNT = 21,
};

enum GfWeatherPreset : uint32
{
	GfWeatherPreset_None = 0,
	GfWeatherPreset_A = 1,
	GfWeatherPreset_B = 2,
	GfWeatherPreset_C = 3,
	GfWeatherPreset_D = 4,
	GfWeatherPreset_Default = 5,
};

enum GfWeatherPresetFlags : uint32
{
	GfWeatherPresetFlag_None = 0x0,
	GfWeatherPresetFlag_A = 1U << (GfWeatherPreset_A - 1),
	GfWeatherPresetFlag_B = 1U << (GfWeatherPreset_B - 1),
	GfWeatherPresetFlag_C = 1U << (GfWeatherPreset_C - 1),
	GfWeatherPresetFlag_D = 1U << (GfWeatherPreset_D - 1),
	GfWeatherPresetFlag_Default = 1U << (GfWeatherPreset_Default - 1),
};

enum GfCloudSeaType : uint32
{
	GfCloudSeaType_Low = 0,
	GfCloudSeaType_High = 1,
};

enum GfTimeRange : uint32
{
	GfTimeRange_Morning,
	GfTimeRange_Noontime,
	GfTimeRange_Afternoon,
	GfTimeRange_Evening,
	GfTimeRange_LateNight,
	GfTimeRange_Dawn,
	GfTimeRange_Daytime,
	GfTimeRange_Nighttime,
	GfTimeRange_COUNT,
};

enum GfTimeRangeFlags : uint32
{
	GfTimeRangeFlag_None = 0x0,
	GfTimeRangeFlag_Morning = 1U << GfTimeRange_Morning,
	GfTimeRangeFlag_Noontime = 1U << GfTimeRange_Noontime,
	GfTimeRangeFlag_Afternoon = 1U << GfTimeRange_Afternoon,
	GfTimeRangeFlag_Evening = 1U << GfTimeRange_Evening,
	GfTimeRangeFlag_LateNight = 1U << GfTimeRange_LateNight,
	GfTimeRangeFlag_Dawn = 1U << GfTimeRange_Dawn,
	GfTimeRangeFlag_Daytime = 1U << GfTimeRange_Daytime,
	GfTimeRangeFlag_Nighttime = 1U << GfTimeRange_Nighttime,
	GfTimeRangeFlag_Any = 1U << GfTimeRange_COUNT,
	GfTimeRangeFlag_Rare = 0x4000,
	GfTimeRangeFlag_Night = 0x8000,
};

enum GfAttribute : uint8
{
	GfAttribute_None,
	GfAttribute_Fire,
	GfAttribute_Water,
	GfAttribute_Wind,
	GfAttribute_Earth,
	GfAttribute_Volt,
	GfAttribute_Ice,
	GfAttribute_Light,
	GfAttribute_Dark,
	GfAttribute_COUNT,
};

MM_ENUM_BITMAP(GfAttribute, GfAttributeBitmap);

enum GfRole : uint32
{
	GfRole_None,
	GfRole_Tank,
	GfRole_Attacker,
	GfRole_Healer,
	GfRole_COUNT,
};

enum GfRace : uint8
{
	GfRace_None,
	GfRace_Human,
	GfRace_Animal,
	GfRace_Nopon,
	GfRace_Bird,
	GfRace_Suzaku,
	GfRace_Teni,
	GfRace_Rinne,
	GfRace_Idaten,
	GfRace_Marubeni,
	GfRace_Nanakoori,
};

enum GfGender : uint8
{
	GfGender_None,
	GfGender_Male,
	GfGender_Female,
	GfGender_Animal,
};

enum GfFamily : uint8
{
	GfFamily_Beast,
	GfFamily_Insect,
	GfFamily_Aerial,
	GfFamily_Aquatic,
	GfFamily_Humanoid,
	GfFamily_Machine,
	GfFamily_DivineBeast,
	GfFamily_Blade,
	GfFamily_Symbol,
};

enum GfCharSize : uint8
{
	GfCharSize_S,
	GfCharSize_M,
	GfCharSize_L,
	GfCharSize_LL,
	GfCharSize_COUNT,
};

enum GfTrustRank : uint8
{
	GfTrustRank_F = 0,
	GfTrustRank_E = 1,
	GfTrustRank_D = 2,
	GfTrustRank_C = 3,
	GfTrustRank_B = 4,
	GfTrustRank_A = 5,
	GfTrustRank_S = 6,
	GfTrustRank_S1 = 7,
	GfTrustRank_S2 = 8,
	GfTrustRank_S3 = 9,
	GfTrustRank_S4 = 10,
	GfTrustRank_S5 = 11,
	GfTrustRank_S6 = 12,
	GfTrustRank_S7 = 13,
	GfTrustRank_S8 = 14,
	GfTrustRank_S9 = 15,
	GfTrustRank_SS = 16,
};

enum GfFootstepType : uint8
{
	GfFootstepType_None = 0,
	GfFootstepType_Normal = 1,
	GfFootstepType_Nopon = 2,
	GfFootstepType_Large = 3,
	GfFootstepType_Hana = 4,
	GfFootstepType_Benkei = 5,
	GfFootstepType_Animal = 6,
	GfFootstepType_Float = 7,
	GfFootstepType_Hanabuster = 17,
	GfFootstepType_Hibana = 19,
	GfFootstepType_Kamuya = 20,
	GfFootstepType_COUNT,
};

enum GfEyeRotationType : uint8
{
	GfEyeRotationType_None,
	GfEyeRotationType_Animal,
	GfEyeRotationType_HumanRotate,
	GfEyeRotationType_HumanTranslate,
	GfEyeRotationType_ExRotate,
	GfEyeRotationType_ExTranslate,
	GfEyeRotationType_Nopon,
	GfEyeRotationType_Jiji,
	GfEyeRotationType_COUNT,
};

enum GfEyeIkType : uint8
{
	GfEyeIkType_None,
	GfEyeIkType_Translate,
	GfEyeIkType_Rotate,
	GfEyeIkType_COUNT,
};

enum GfParamList : uint32
{
	GfParamList_Target,
	GfParamList_LookAtIk,
	GfParamList_SpineIk,
	GfParamList_SpcIk,
	GfParamList_FootIk,
	GfParamList_Access,
	GfParamList_Formation,
	GfParamList_Lure,
	GfParamList_Env,
	GfParamList_SpineRotateIk,
	GfParamList_Battle,
	GfParamList_EyeBlink,
	GfParamList_UniqueMotion,
	GfParamList_PcCommon,
	GfParamList_PcActField,
	GfParamList_PcActFieldAi,
	GfParamList_PcAiField,
	GfParamList_PcColi,
	GfParamList_PcSound,
	GfParamList_Camera,
	GfParamList_Menu,
	GfParamList_Enemy,
	GfParamList_LookAtIkEvent,
	GfParamList_SpineIkEvent,
	GfParamList_Footstep,
	GfParamList_COUNT,
};

enum GfParamAccess : uint32
{
	GfParamAccess_Human = 0,
	GfParamAccess_HumanWall = 1,
	GfParamAccess_Dog = 2,
	GfParamAccess_DogWall = 3,
	GfParamAccess_Look = 4,
	GfParamAccess_ItemGet = 5,
};

enum GfParamFormation : uint32
{
	GfParamFormation_Field = 0,
	GfParamFormation_Battle = 1,
	GfParamFormation_RandomTalkWarp = 2,
	GfParamFormation_Elevator = 3,
};

enum GfParamEnv : uint32
{
	GfParamEnv_Sensor = 0,
	GfParamEnv_SensorPc = 1,
	GfParamEnv_Foot = 2,
};

enum GfParamPcCommon : uint32
{
	GfParamPcCommon_Input = 0,
	GfParamPcCommon_Move = 1,
	GfParamPcCommon_Warp = 2,
	GfParamPcCommon_SensorAi = 3,
	GfParamPcCommon_Slide = 4,
};

enum GfParamPcActField : uint32
{
	GfParamPcActField_Common = 0,
	GfParamPcActField_Brake = 1,
	GfParamPcActField_Walk = 2,
	GfParamPcActField_Run = 3,
	GfParamPcActField_Turn = 4,
	GfParamPcActField_IdleTurn = 5,
	GfParamPcActField_Jump = 6,
	GfParamPcActField_JumpBack = 7,
	GfParamPcActField_FallDown = 8,
	GfParamPcActField_WaterCommon = 9,
	GfParamPcActField_Swim = 10,
	GfParamPcActField_WaterTurn = 11,
	GfParamPcActField_WaterSink = 12,
	GfParamPcActField_WaterRise = 13,
	GfParamPcActField_WaterHoleRise = 14,
	GfParamPcActField_WallCommon = 15,
	GfParamPcActField_WallMove = 16,
	GfParamPcActField_SlideMove = 17,
	GfParamPcActField_WaterFade = 18,
	GfParamPcActField_UniqueIdle = 19,
};

enum GfParamPcAiField : uint32
{
	GfParamPcAiField_FollowMain = 0,
	GfParamPcAiField_FollowMainWater = 1,
	GfParamPcAiField_FollowBuddy = 2,
	GfParamPcAiField_FollowBuddyWater = 3,
	GfParamPcAiField_Jump = 4,
	GfParamPcAiField_Wall = 5,
	GfParamPcAiField_BigJump = 6,
	GfParamPcAiField_WaterWarp = 7,
};

enum GfParamCamera : uint32
{
	GfParamCamera_Player = 0,
	GfParamCamera_FusionCombo = 1,
};

enum GfParamFootIk : uint32
{
	GfParamFootIk_Default = 0,
	GfParamFootIk_BigEnemy = 1,
};

enum GfParamLookAtIk : uint32
{
	GfParamLookAtIk_Human = 0,
	GfParamLookAtIk_Nopon = 1,
	GfParamLookAtIk_Dog = 2,
};

enum GfPadResource : uint32
{
	GfPadResource_Field = 0,
	GfPadResource_Battle = 1,
	GfPadResource_Camera = 2,
	GfPadResource_Target = 3,
	GfPadResource_System = 4,
	GfPadResource_COUNT = 5,
};

enum GfSkelLabel : uint32
{
	GfSkelLabel_FootL = 0,
	GfSkelLabel_FootR = 1,
	GfSkelLabel_LegL = 2,
	GfSkelLabel_LegR = 3,
	GfSkelLabel_ThighL = 4,
	GfSkelLabel_ThighR = 5,
	GfSkelLabel_HandL = 6,
	GfSkelLabel_HandR = 7,
	GfSkelLabel_ElbowL = 8,
	GfSkelLabel_ElbowR = 9,
	GfSkelLabel_ArmL = 10,
	GfSkelLabel_ArmR = 11,
	GfSkelLabel_Head = 12,
	GfSkelLabel_Neck = 13,
	GfSkelLabel_Spine = 14,
	GfSkelLabel_TwoChara = 15,
};

enum GfColiPrio : uint32
{
	GfColiPrio_PartyBuddy3 = 0,
	GfColiPrio_PartyBuddy2 = 1,
	GfColiPrio_PartyMain3 = 2,
	GfColiPrio_PartyMain2 = 3,
	GfColiPrio_PartyBuddy1 = 4,
	GfColiPrio_MovableMob = 100,
	GfColiPrio_MovableNpc = 200,
	GfColiPrio_PartyMain1 = 300,
	GfColiPrio_MovableEnemySmall = 400,
	GfColiPrio_MovableEnemyMedium = 500,
	GfColiPrio_MovableEnemyBig = 600,
	GfColiPrio_MovableEnemyHuge = 700,
	GfColiPrio_BladeArts = 700,
	GfColiPrio_StaticEnemy = 710,
	GfColiPrio_Barrier = 799,
	GfColiPrio_StaticMob = 800,
	GfColiPrio_StaticNpc = 900,
	GfColiPrio_PartyDead = 900,
	GfColiPrio_StaticGmk = 1000,
};

enum GfGameDifficulty : uint8
{
	GfGameDifficulty_Normal = 0,
	GfGameDifficulty_Easy = 1,
	GfGameDifficulty_Hard = 2,
	GfGameDifficulty_Ultimate_DEPRECATED = 3,
	GfGameDifficulty_Custom = 4,
	GfGameDifficulty_COUNT,
	GfGameDifficulty_INVALID,
};

enum GfDifficultySettingId : uint32
{
	GfDifficultySettingId_EnemyPower = 1,
	GfDifficultySettingId_EnemyRecastSpeed = 2,
	GfDifficultySettingId_EnemyHpMax = 3,
	GfDifficultySettingId_EnemyDebuffDuration = 4,
	GfDifficultySettingId_ElementalComboSpeed = 5,
	GfDifficultySettingId_PlayerPartyGauge = 6,
	GfDifficultySettingId_PlayerArtsRecastSpeed = 7,
	GfDifficultySettingId_PlayerHpRecovery = 8,
	GfDifficultySettingId_ChainAttackDamage = 9,
	GfDifficultySettingId_AwakeningPartyGauge = 10,
	GfDifficultySettingId_EnemyFightComboSpeed = 11,
	GfDifficultySettingId_AngryBuff = 12,
};

enum GfIdea : uint8
{
	GfIdea_Bravery,
	GfIdea_Truth,
	GfIdea_Compassion,
	GfIdea_Justice,
	GfIdea_COUNT,
};

enum GfActivateType : uint8
{
	GfActivateType_Unuse,
	GfActivateType_Reserve,
	GfActivateType_Party,
	GfActivateType_Mercenary,
};

enum GfOwnerBonusType : uint8
{
	GfOwnerBonusType_SpeedEffect = 0,
	GfOwnerBonusType_EnvDamageDown = 2,
	GfOwnerBonusType_FavoriteMax = 3,
	GfOwnerBonusType_IdeaPointGet = 4,
	GfOwnerBonusType_DevelopPointGet = 5,
	GfOwnerBonusType_ExpRate = 6,
	GfOwnerBonusType_GoldRate = 7,
	GfOwnerBonusType_ItemDropRate = 8,
	GfOwnerBonusType_EnemyDetectDown = 9,
	GfOwnerBonusType_ItemGetRange = 10,
	GfOwnerBonusType_LureRange = 11,
	GfOwnerBonusType_PartyGaugeDrainDown = 12,
	GfOwnerBonusType_BoosterMax = 13,
	GfOwnerBonusType_COUNT,
};

struct GfOwnerBonus
{
	int16 Values[GfOwnerBonusType_COUNT] = {};
	float SpeedRate = 1.0f;
};

enum GfDeadType : uint8
{
	GfDeadType_None,
	GfDeadType_Battle,
	GfDeadType_Field,
	GfDeadType_FallHit,
	GfDeadType_FallOut,
	GfDeadType_FallIntoColi,
	GfDeadType_SelfDestruct,
};

enum GfDamageType : uint32
{
	GfDamageType_Battle,
	GfDamageType_FallHit,
	GfDamageType_Field,
	GfDamageType_FallOut,
};

enum GfHealType : uint8
{
	GfHealType_Auto,
	GfHealType_Full,
	GfHealType_Rate,
};

enum GfArtsType : uint8
{
	GfArtsType_None = 0,
	GfArtsType_Physical = 1,
	GfArtsType_Ether = 2,
	GfArtsType_Heal = 3,
	GfArtsType_Buff = 4,
	GfArtsType_Debuff = 5,
	GfArtsType_Summon = 8,
	GfArtsType_Reinforcements = 9,
	GfArtsType_HateReset = 10,
	GfArtsType_Guard = 11,
	GfArtsType_Eat = 12,
	GfArtsType_PauseElementalOrb = 14,
};

enum GfArtsRange : uint8
{
	GfArtsRange_OneTarget,
	GfArtsRange_Ahead,
	GfArtsRange_Circle,
	GfArtsRange_All,
};

enum GfMapJumpType : uint32
{
	GfMapJumpType_Normal,
	GfMapJumpType_StartGame,
	GfMapJumpType_PlayerDead,
};

enum GfShopType : uint32
{
	GfShopType_Store,
	GfShopType_Exchange,
	GfShopType_Inn,
	GfShopType_Orb,
};

enum GfDriverType : uint8
{
	GfDriverType_Unique = 0,
	GfDriverType_Common = 1,
	GfDriverType_Monster = 2,
	GfDriverType_ManEater = 3,
	GfDriverType_Player = 4,
};

enum GfShiftPaletteType : uint8
{
	GfShiftPaletteType_Awakening,
	GfShiftPaletteType_Left,
	GfShiftPaletteType_Right,
	GfShiftPaletteType_Exit,
	GfShiftPaletteType_COUNT,
};

enum GfFavoriteType : uint8
{
	GfFavoriteType_Category1,
	GfFavoriteType_Category2,
	GfFavoriteType_Item1,
	GfFavoriteType_Item2,
	GfFavoriteType_COUNT,
};

enum GfEventTheaterCategory : uint32
{
	GfEventTheaterCategory_ScenarioEvent = 1,
	GfEventTheaterCategory_BladeQuest = 2,
	GfEventTheaterCategory_BladeCreate = 3,
	GfEventTheaterCategory_SpecialArtwork = 4,
};

enum GfBattleReaction : uint16
{
	GfBattleReaction_Flee = 0,
	GfBattleReaction_Vanish = 1,
	GfBattleReaction_Stay = 2,
};

struct GfPartyPositionMemberInfo
{
	mm::Vec3 Position = mm::Vec3::Zero;
	float Rotation = 0.0f;
	bool bValid = false;
};

struct GfPartyPositionInfo
{
	GfPartyPositionMemberInfo Members[GF_FORMATION_MAX];
};

struct GfPartyMemberInfo
{
	uint32 DriverId = 0;
	uint32 BladeSlot = NO_INDEX;
	uint32 BladeIds[GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE] = {};
};

struct GfPartyInfo
{
	GfPartyMemberInfo Members[GF_PARTY_MAX];
};

struct GfPartyDriverInfo
{
	uint16 DriverIds[GF_PARTY_MAX];
	uint16 LeaderId = 0;
};

struct GfPartySetupParams
{
	GfPartyInfo PartyInfo;
	GfPartyPositionInfo PositionInfo;
	bool bWithSaveData = false;
};

struct GfMapJumpParams
{
	GfMapJumpType Type = GfMapJumpType_Normal;
	uint32 MapJumpId = 0;
	uint32 MapId = 0;
	float PartyHealth = 1.0f;
	bool bWithSaveData = false;
	bool bNoIntroFade = false;
	bool bNoOutroFade = false;
	bool bLandmarkSpawn = false;
	bool bSkipTravel = false;
	bool bForceReload = false;
	bool bWaitSeamRead = false;
	GfPartyPositionInfo PartyPositionInfo;
};

MM_NAMESPACE_END()
