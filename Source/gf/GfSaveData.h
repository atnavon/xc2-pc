#pragma once

#include "gf.h"

#include "GfArenaCommon.h"
#include "GfItemCommon.h"
#include "GfQuestCommon.h"
#include "GfTime.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

static constexpr uint32 GF_SAVE_DATA_MAGIC = 0x3A15B;

struct GfOptionsData
{
	uint32 Magic = GF_SAVE_DATA_MAGIC;
	uint8 CameraInvertUpDown;
	uint8 CameraInvertLeftRight;
	MM_UNUSED_FIELD(uint8);
	uint8 CameraResetResponseSpeed;
	uint8 AutoCameraResponseSpeed;
	uint8 CameraTurnSpeed;
	uint8 CameraZoomSpeed;
	uint8 CameraGradientCorrection;
	uint8 FrameRate;
	uint8 UpscalingQuality;
	uint8 FrameGeneration;
	uint8 HDR;
	uint8 HDRPaperWhite;
	uint8 HDRPeakBrightness;
	uint8 HDRHighlightIntensity;
	uint8 ShadowQuality;
	uint8 ReflectionQuality;
	uint8 PostProcessingQuality;
	uint8 EnvironmentQuality;
	uint8 CloudQuality;
	uint8 HDRCalibration;
	uint8 UpscalingMethod;
	uint8 WindowMode;
	uint8 TextLanguageSetting;
	uint8 HUDScale;
	MM_UNUSED_FIELDS(uint8, 47);
	uint16 VolumeEventVoice;
	uint16 VolumeEventCutscene;
	uint16 VolumeEventBgm;
	uint16 VolumeEventSe;
	uint16 VolumeGameBgm;
	uint16 VolumeGameEnv;
	uint16 VolumeGameWeather;
	uint16 VolumeGameSe;
	uint16 VolumePlayerVoice;
	uint16 VolumeEnemyVoice;
	uint16 VolumeNarratorVoice;
	uint16 VolumeSystem;
	uint16 VolumeMenuBgm;
	uint16 ScreenBrightness;
	uint8 Subtitles;
	uint8 TextLanguage;
	uint8 VoiceLanguage;
	MM_UNUSED_FIELDS(uint8, 4);
	uint8 Difficulty;
	uint8 DifficultySettings[15];
	uint8 AutoBattle;
	uint8 AutoButtonChallenges;
	uint8 EnemyAggression;
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	uint8 SpecialBgm;
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
};

static_assert(sizeof(GfOptionsData) == 0x88);

struct GfDriverIdeaData
{
	uint32 Point = 0;
	uint32 Level = 0;
};

static_assert(sizeof(GfDriverIdeaData) == 0x8);

struct GfDriverIdeagramData
{
	GfDriverIdeaData Ideas[GfIdea_COUNT];
};

static_assert(sizeof(GfDriverIdeagramData) == 0x20);

struct GfDriverSkillData
{
	uint16 Ids[GF_DRIVER_SKILL_LEVEL_MAX] = {};
	uint16 Index = 0;
	uint16 Level = 0;
};

static_assert(sizeof(GfDriverSkillData) == 0xA);

struct GfDriverWeaponData
{
	uint32 ArtsIds[GF_DRIVER_ARTS_MAX] = {};
	uint32 Point = 0;
	uint32 PointTotal = 0;
};

static_assert(sizeof(GfDriverWeaponData) == 0x14);

struct GfDriverPouchData
{
	float Remaining = 0.0f;
	uint16 FavoriteItemId = 0;
	bool bOpen = false;
};

static_assert(sizeof(GfDriverPouchData) == 0x8);

struct GfDriverAccessoryData
{
	GfItemHandle ItemHandle;
	uint16 ItemId = 0;
};

static_assert(sizeof(GfDriverAccessoryData) == 0x8);

enum GfDriverState : uint16
{
	GfDriverState_Inactive,
	GfDriverState_Active,
};

enum GfDriverAcquireState : uint8
{
	GfDriverAcquireState_Unknown,
	GfDriverAcquireState_Acquired,
};

struct GfDriverData
{
	GfDriverIdeagramData Ideagram;
	GfDriverState State = {};
	uint16 Id = 0;
	int16 ActiveBladeSlot = -1;
	uint16 BladeIds[GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE] = {};
	GfDriverSkillData Skills[GF_DRIVER_SKILL_ROUND_MAX][GF_DRIVER_SKILL_LINE_MAX];
	uint16 Level = 1;
	uint16 BaseHpMax = 100;
	uint16 BaseStrength = 0;
	uint16 BaseEther = 0;
	uint16 BaseDexterity = 0;
	uint16 BaseAgility = 0;
	uint16 BaseLuck = 0;
	uint16 PhysicalArmor = 0;
	uint16 EtherArmor = 0;
	uint8 CriticalRate = 0;
	uint8 GuardRate = 0;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 Exp = 0;
	uint32 BattleExp = 0;
	uint32 SkillPoint = 0;
	uint32 SkillPointTotal = 0;
	GfDriverWeaponData Weapons[27];
	uint16 OutfitItemId = 0;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint16 AccessoryExItemId = 0;
	int16 AccessoryExEnable = 0;
	GfItemHandle AccessoryExItemHandle;
	uint8 ArtsLevels[640] = {};
	bool bScenarioMask = false;
	GfDriverAcquireState AcquireState = {};
	bool bEquipDefaultAccessory = false;
	uint8 KizunaRingCompleteBitmap = 0;
	GfDriverAccessoryData Accessories[2];
	GfDriverPouchData Pouch[GF_DRIVER_POUCH_MAX];
	uint32 ActivateWeaponBitmap = 0;
};

static_assert(sizeof(GfDriverData) == 0x5A0);

struct GfDriverExData
{
	GfDriverWeaponData Weapons[24];
	uint8 ArtsLevels[320] = {};
	uint32 ActivateWeaponBitmap = 0;
};

static_assert(sizeof(GfDriverExData) == 0x324);

enum GfBladeState : uint16
{
	GfBladeState_Inactive,
	GfBladeState_Active,
	GfBladeState_MercenaryTeam,
};

enum GfBladeAcquireState : uint8
{
	GfBladeAcquireState_Unknown,
	GfBladeAcquireState_Acquired,
	GfBladeAcquireState_Released,
};

struct GfBladeArtData
{
	uint16 Id = 0;
	uint16 Rev = 100;
	uint16 ItemId = 0;
	uint8 AchievementReleaseLevel = 0;
	uint8 Level = 0;
	uint8 LevelMax = 1;
	uint16 ItemHandle = 0;
};

static_assert(sizeof(GfBladeArtData) == 0xC);

struct GfBladeSkillData
{
	uint16 Id = 0;
	uint8 AchievementReleaseLevel = 0;
	uint8 Level = 0;
	uint8 LevelMax = 1;
};

static_assert(sizeof(GfBladeSkillData) == 0x6);

enum GfBladeAchievementQuestFlags : uint16
{
	GfBladeAchievementQuestFlag_None = 0x0,
	GfBladeAchievementQuestFlag_Clear = 0x1,
	GfBladeAchievementQuestFlag_CountComplete = 0x2,
	GfBladeAchievementQuestFlag_ParentQuestComplete = 0x4,
	GfBladeAchievementQuestFlag_ChildQuestComplete = 0x8,
};

enum GfBladeAchievementLine : uint8
{
	GfBladeAchievementLine_Arts1,
	GfBladeAchievementLine_Arts2,
	GfBladeAchievementLine_Arts3,
	GfBladeAchievementLine_Skill1,
	GfBladeAchievementLine_Skill2,
	GfBladeAchievementLine_Skill3,
	GfBladeAchievementLine_FieldSkill1,
	GfBladeAchievementLine_FieldSkill2,
	GfBladeAchievementLine_FieldSkill3,
	GfBladeAchievementLine_Key,
	GfBladeAchievementLine_COUNT,
};

struct GfBladeAchievementQuestData
{
	GfQuestHandle QuestHandle;
	uint32 QuestCount = 0;
	uint32 QuestMax = 0;
	GfBladeAchievementQuestFlags Flags = GfBladeAchievementQuestFlag_None;
	uint16 StatsId = 0;
	uint16 TaskType = 0;
	uint16 Line = 0;
	uint16 Level = 0;
	uint16 BladeId = 0;
	uint16 AchievementId = 0;
};

static_assert(sizeof(GfBladeAchievementQuestData) == 0x1C);

struct GfBladeAchievementData
{
	uint16 SetId = 0;
	GfBladeAchievementQuestData Quests[GF_BLADE_ACHIEV_LEVEL_MAX];
};

static_assert(sizeof(GfBladeAchievementData) == 0x90);

struct GfBladeFavoriteData
{
	uint16 Category = 0;
	uint16 Item = 0;
	uint16 CategoryKnown = 0;
	uint16 ItemKnown = 0;
};

static_assert(sizeof(GfBladeFavoriteData) == 0x8);

struct GfHanaEquipData
{
	uint16 RoleItemId = 0;
	uint16 AttributeItemId = 0;
	GfBladeArtData ArtsEnhance[GF_HANA_ARTS_ENHANCE_MAX];
	GfBladeArtData SupportArts[GF_HANA_SUPPORT_ARTS_MAX];
	uint16 SkillItemIds[GF_HANA_SKILL_MAX] = {};
	uint16 SkillExItemIds[GF_HANA_SKILL_EX_MAX] = {};
	GfItemHandle RoleItemHandle;
	GfItemHandle AttributeItemHandle;
	GfItemHandle SkillItemHandles[GF_HANA_SKILL_MAX];
	GfItemHandle SkillExItemHandles[GF_HANA_SKILL_EX_MAX];
};

static_assert(sizeof(GfHanaEquipData) == 0x78);

struct GfBladeData
{
	GfBladeState State = {};
	uint16 CreatorDriverId = 0;
	uint16 DriverId = 0;
	uint16 Id = 0;
	uint32 BornTime = 0;
	GfDriverIdeagramData Ideagram;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 TrustPoint = 0;
	uint32 TrustRank = 1;
	GfBladeArtData Arts[GF_BLADE_ARTS_MAX];
	GfBladeArtData SupportArts[GF_BLADE_SUPPORT_ARTS_MAX];
	GfBladeArtData ArtsEx[2];
	GfBladeSkillData Skills[GF_BLADE_SKILL_MAX];
	GfBladeSkillData FieldSkills[GF_BLADE_FIELD_SKILL_MAX];
	bool bExtraParts[GF_BLADE_EXTRA_PART_MAX] = {};
	GfBladeAchievementData ArtsAchievements[GF_BLADE_ARTS_MAX];
	GfBladeAchievementData SkillAchievements[GF_BLADE_SKILL_MAX];
	GfBladeAchievementData FieldSkillAchievements[GF_BLADE_FIELD_SKILL_MAX];
	GfBladeAchievementData KeyAchievement;
	uint16 KeyAchievementReleaseLevel = 0;
	GfBladeFavoriteData Favorites[GF_BLADE_FAVORITE_MAX];
	uint16 OutfitItemId = 0;
	uint16 OrbItemIds[GF_BLADE_ORB_MAX] = {};
	GfItemHandle OrbItemHandles[GF_BLADE_ORB_MAX];
	GfHanaEquipData HanaEquip;
	uint16 HanaPowerRank = 0;
	uint16 HanaOpenCircuitBitmap = 0;
	uint8 Race = 0;
	uint8 Gender = 0;
	uint16 StillId = 0;
	mm::Str16 ModelResource;
	mm::Str16 Model2Resource;
	mm::Str16 MotionResource;
	mm::Str16 Motion2Resource;
	mm::Str16 AddMotionResource;
	mm::Str16 VoiceResource;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint8 Favorite = 0;
	MM_UNUSED_FIELDS(uint8, 31);
	mm::Str16 EffectResource;
	mm::Str16 VoResource;
	mm::Str16 CenterBone;
	mm::Str16 CameraBone;
	mm::Str32 SoundResource;
	uint8 Size = 0;
	uint8 WeaponTypeId = 0;
	uint8 OrbSlotCount = 0;
	uint8 Attribute = 0;
	uint8 Personality = 0;
	uint8 ExtraPartDispBitmap = 0;
	uint8 EyeRotationType = 0;
	uint16 CoolTime = 0;
	uint16 ConditionId = 0;
	uint16 WeaponItemId = 0;
	uint16 ChestHeight = 0;
	uint16 LandingHeight = 0;
	uint16 NameId = 0;
	uint16 CommonNameId = 0;
	uint16 Scale = 100;
	uint16 WeaponScale = 100;
	uint16 MenuOffsetId = 0;
	uint16 CollisionId = 0;
	uint8 PhysicalArmor = 0;
	uint8 EtherArmor = 0;
	uint8 HpMaxRev = 0;
	uint8 StrengthRev = 0;
	uint8 EtherRev = 0;
	uint8 DexterityRev = 0;
	uint8 AgilityRev = 0;
	uint8 LuckRev = 0;
	uint8 QuestRace = 1;
	bool bReleaseLock = false;
	uint8 Footstep = 0;
	uint8 FootstepEffect = 0;
	uint16 KizunaLinkSetId = 0;
	uint16 TalkEventId = 0;
	uint32 CreateEventId = 0;
	uint16 MountPoint = 0;
	uint16 MountResourceId = 0;
	mm::Str64 Name;
	uint16 MercIndex = NO_INDEX;
	bool bEnableEngageRex = false;
	GfBladeAcquireState AcquireState = {};
	bool bUnselect = false;
	bool bKizunaRingComplete = false;
};

static_assert(sizeof(GfBladeData) == 0x8A4);

enum GfEnemyDataFlags : uint32
{
	GfEnemyDataFlag_None = 0x0,
	GfEnemyDataFlag_Named = 0x1,
	GfEnemyDataFlag_Boss = 0x2,
	GfEnemyDataFlag_GenusLink = 0x10,
	GfEnemyDataFlag_FieldDamage = 0x200,
	GfEnemyDataFlag_OpenAutoDoor = 0x400,
	GfEnemyDataFlag_NoCameraFade = 0x800,
	GfEnemyDataFlag_WeaponDrawDisp = 0x1000,
};

struct GfEnemyData
{
	uint16 ArrangeId = 0;
	GfEnemyDataFlags Flags = GfEnemyDataFlag_None;
	uint16 ParamId = 0;
	uint16 BladeId = 0;
	uint16 NameId = 0;
	uint8 BaseLevel = 0;
	uint16 ExpRev = 0;
	uint16 GoldRev = 0;
	uint16 DropTableId = 0;
	uint16 QuestDropTableId = 0;
	uint16 CrystalDropTableId = 0;
	uint16 PreciousId = 0;
	uint16 Scale = 0;
	GfCharSize Size = GfCharSize_S;
	uint8 LinkRadius = 0;
	uint8 Detects = 0;
	uint16 SearchRange = 10;
	uint16 SearchAngle = 0;
	uint8 SearchRadius = 0;
	uint8 BattleArea = 0;
	MM_UNUSED_FIELD(uint8);
	uint8 AiGroup = 0;
	uint8 AiGroupCount = 0;
	uint16 BookId = 0;
	uint16 EnhanceIds[3] = {};
	uint16 ParamRevId = 0;
	uint16 DebuffResistanceRev = 0;
	uint16 HealPotTypeRev = 0;
	uint16 SummonId = 0;
	uint8 BgmId = 0;
	uint8 EnvSeId = 0;
	uint8 ZoneId = 0;
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	uint8 BladeAttribute = 0;
	uint8 ExtraPartDispBitmap = 0;
	uint16 ResourceId = 0;
	uint8 WalkSpeed = 0;
	uint8 RunSpeed = 0;
	uint8 BattleSpeed = 0;
	uint8 HpDefault = 0;
	uint8 HpLimit = 0;
	uint8 ScoutStarHp = 0;
	uint8 ScoutEndHp = 0;
	uint16 HpMaxRev = 0;
	uint16 StrengthRev = 0;
	uint16 EtherRev = 0;
	uint16 DexterityRev = 0;
	uint16 AgilityRev = 0;
	uint16 LuckRev = 0;
	uint16 PhysicalArmor = 0;
	uint16 EtherArmor = 0;
	int8 PhysicalResistance = 0;
	int8 EtherResistance = 0;
	uint8 Attribute = 0;
	uint8 CriticalRate = 0;
	uint8 GuardRate = 0;
	uint8 HealPotionDropId = 0;
	uint8 GenusId = 0;
	GfEnemyActType ActType = {};
	uint16 WeaponItemIds[GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE] = {};
	uint16 Level = 1;
	uint32 HpMax = 0;
	uint16 Strength = 0;
	uint16 Ether = 0;
	uint16 Dexterity = 0;
	uint16 Agility = 0;
	uint16 Luck = 0;
};

struct GfPartyMemberData
{
	uint16 DriverId = 0;
	uint16 DriverHierarchy = 0;
	uint16 BladeHierarchy = 0;
};

static_assert(sizeof(GfPartyMemberData) == 0x6);

struct GfPartyData
{
	GfPartyMemberData Members[GF_PARTY_MAX];
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint16 Gauge = 0;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
};

static_assert(sizeof(GfPartyData) == 0x54);

struct GfItemData
{
	union
	{
		struct
		{
			uint32 Index : 13;
			uint32 Type : 6;
			uint32 Count : 11;
			uint32 bEquip : 1;
		};
		uint32 Value = 0;
	};
	GfElapsedTime Time;
	uint32 Serial = 0;
};

static_assert(sizeof(GfItemData) == 0xC);

enum GfItemBoxType : uint8
{
	GfItemBoxType_None,
	GfItemBoxType_WeaponChip,
	GfItemBoxType_Accessory,
	GfItemBoxType_Orb,
	GfItemBoxType_Salvage,
	GfItemBoxType_Precious,
	GfItemBoxType_Info,
	GfItemBoxType_Event,
	GfItemBoxType_Collection,
	GfItemBoxType_Treasure,
	GfItemBoxType_EmptyOrb,
	GfItemBoxType_Favorite,
	GfItemBoxType_Crystal,
	GfItemBoxType_Booster,
	GfItemBoxType_HanaRole,
	GfItemBoxType_HanaAttribute,
	GfItemBoxType_HanaArtsEnhance,
	GfItemBoxType_HanaSupportArt,
	GfItemBoxType_HanaSkill,
	GfItemBoxType_COUNT,
};

struct GfItemBoxData
{
	GfItemData WeaponChip[200];
	GfItemData Accessory[900];
	GfItemData Orb[500];
	GfItemData Salvage[200];
	GfItemData Precious[500];
	GfItemData Info[200];
	GfItemData Event[100];
	GfItemData Collection[500];
	GfItemData Treasure[200];
	GfItemData EmptyOrb[500];
	GfItemData Favorite[500];
	GfItemData Crystal[200];
	GfItemData Booster[200];
	GfItemData HanaRole[200];
	GfItemData HanaAttribute[200];
	GfItemData HanaArtsEnhance[200];
	GfItemData HanaSupportArt[200];
	GfItemData HanaSkill[700];
	uint32 Serials[GfItemBoxType_COUNT];
};

static_assert(sizeof(GfItemBoxData) == 0x122EC);

struct GfItemBoxExData
{
	GfItemData WeaponChip[8];
	GfItemData Accessory[8];
	GfItemData Orb[8];
	GfItemData Salvage[8];
	GfItemData Precious[200];
	GfItemData Info[50];
	GfItemData Event[8];
	GfItemData Collection[200];
	GfItemData Treasure[8];
	GfItemData EmptyOrb[8];
	GfItemData Favorite[8];
	GfItemData Crystal[8];
	GfItemData Booster[8];
	GfItemData HanaRole[8];
	GfItemData HanaAttribute[8];
	GfItemData HanaArtsEnhance[8];
	GfItemData HanaSupportArt[8];
	GfItemData HanaSkill[8];
	uint32 Serials[GfItemBoxType_COUNT];
};

static_assert(sizeof(GfItemBoxExData) == 0x1B04);

struct GfFlagsData
{
	uint32 Flags1[2048];
	uint32 Flags2[4096];
	uint32 Flags4[1024];
	uint8 Flags8[8192];
	uint16 Flags16[3072];
	uint32 Flags32[3336];
};

static_assert(sizeof(GfFlagsData) == 0xDC20);

struct GfMapData
{
	mm::Vec3 DriverPositions[GF_PARTY_ACTIVE_MAX] = {};
	mm::Vec3 BladePositions[GF_PARTY_ACTIVE_MAX] = {};
	mm::Vec3 DriverRotations[GF_PARTY_ACTIVE_MAX] = {};
	mm::Vec3 BladeRotations[GF_PARTY_ACTIVE_MAX] = {};
	uint32 MapJumpId = 0;
	uint32 MapId = 0;
	MM_UNUSED_FIELDS(uint32, 2);
};

static_assert(sizeof(GfMapData) == 0xD0);

struct GfMercenaryTeamData
{
	uint16 BladeIds[GF_MERC_TEAM_BLADE_MAX] = {};
	GfQuestHandle MissionQuestHandle;
	uint32 TeamId = 0;
	uint32 MissionId = 0;
	float TimeRemainder = 0.0f;
	GfElapsedTime MissionElapsed;
	GfElapsedTime MissionDuration;
	bool bForceMissionComplete = false;
};

static_assert(sizeof(GfMercenaryTeamData) == 0x28);

struct GfAchievementTaskData
{
	uint16 QuestId = 0;
	uint16 PurposeId = 0;
	uint16 TaskIndex = 0;
	uint32 Count = 0;
};

static_assert(sizeof(GfAchievementTaskData) == 0xC);

struct GfWeatherData
{
	char MapName[8] = { '\0' };
	GfWeatherType Type = {};
	GfWeatherPreset Preset = {};
	float Elapsed = 0.0f;
	float Duration = 0.0f;
	uint32 MapId = 0;
	GfCloudSeaType CloudSeaType = GfCloudSeaType_Low;
};

static_assert(sizeof(GfWeatherData) == 0x20);

struct GfEventData
{
	uint16 EventId = 0;
	uint16 DriverId = 0;
	uint16 BladeId = 0;
	uint16 BladeVoId = 0;
	uint16 BladeAttribute = 0;
	uint16 BladeExtraPartIndex = 0;
	uint16 WeaponItemIds[16] = {};
	uint16 BladeIds[16] = {};
	GfGameTime Time;
	uint16 WeatherPreset = 0;
	uint16 WeatherType = 0;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

static_assert(sizeof(GfEventData) == 0x64);

struct GfMinigameHighScoreData
{
	uint32 Score = 0;
	char Name[4] = {};
};

static_assert(sizeof(GfMinigameHighScoreData) == 0x8);

#pragma pack(push, 4)

struct GfMinigameData
{
	uint8 Version = 0;
	MM_UNUSED_FIELDS(uint8, 2);
	uint8 Credits = 0;
	uint32 LastTime = 0;
	GfMinigameHighScoreData HighScores[5];
	uint64 TotalScore = 0;
	uint32 TotalPlay = 0;
	uint32 TotalClear = 0;
	uint32 TotalOver = 0;
	uint32 TotalEther = 0;
	uint32 TotalItem = 0;
	uint32 TotalKills[33] = {};
};

#pragma pack(pop)

static_assert(sizeof(GfMinigameData) == 0xD0);

struct GfArenaChallengeRecordData
{
	uint32 ClearTime = 0;
	uint32 Score = 0;
	union
	{
		struct
		{
			uint32 EtherCube : 17;
			uint32 bPlayEvent : 1;
		};
		uint32 Value = 0;
	};
};

static_assert(sizeof(GfArenaChallengeRecordData) == 0xC);

struct GfArenaChallengeData
{
	GfArenaChallengeRecordData Records[GfGameDifficulty_COUNT];
	GfArenaChallengeState State = GfArenaChallengeState_None;
	bool bSetup = false;
	bool bCondition = false;
};

static_assert(sizeof(GfArenaChallengeData) == 0x40);

struct GfArenaData
{
	GfArenaChallengeData Challenges[48];
};

static_assert(sizeof(GfArenaData) == 0xC00);

struct GfSaveAchievementPopupData
{
	uint16 BladeId = 0;
	uint8 Line = 0;
	uint8 Level = 0;
};

static_assert(sizeof(GfSaveAchievementPopupData) == 0x4);

struct GfNamedEnemyClearData
{
	uint32 ClearTimeNormal = 0;
	uint32 ClearTimeEasy = 0;
	uint32 ClearTimeHard = 0;
	uint32 ClearTimeCustom = 0;
	uint8 ClearDifficultyBitmap = 0;
};

static_assert(sizeof(GfNamedEnemyClearData) == 0x14);

struct GfGameData
{
	uint32 Money = 0;
	uint32 LandmarkMapJumpId = 0;
	mm::Vec3 LandmarkPosition = mm::Vec3::Zero;
	float LandmarkRotation = 0.0f;
	uint16 TimeStop = 0;
	uint16 ChapterSaveScenario = 0;
	uint16 ChapterSaveEventId = 0;
	GfDriverData Drivers[GF_DRIVER_MAX];
	GfBladeData Blades[GF_BLADE_MAX];
	GfPartyData Party;
	GfItemBoxData ItemBox;
	GfFlagsData Flags;
	GfQuestHandle ScenarioQuestHandle;
	GfQuestHandle SelectQuestHandle;
	GfMapData Map;
	GfGameTime GameTime;
	GfElapsedTime ElapsedTime;
	GfMercenaryTeamData MercTeams[GF_MERC_TEAM_MAX];
	uint64 MercTeamCount = 0;
	uint16 MercPresetBladeIds_DEPRECATED[8][GF_MERC_TEAM_BLADE_MAX];
	uint16 MercCommonBladeIds[192];
	float CameraDistance = 6.0f;
	uint32 GameClearCount = 0;
	GfAchievementTaskData AchievementTasks[128];
	uint64 AchievementTaskCount = 0;
	GfQuestHandle OrderParentQuestHandles[256];
	uint32 OrderParentQuestCount = 0;
	GfWeatherData Weathers[64];
	uint32 EtherCrystal = 0;
	float WalkDistance = 0.0f;
	float SwimDistance = 0.0f;
	uint32 BladeCreateAssurePoint = 0;
	uint32 BladeCreateAssureCount = 0;
	uint16 BladeCreateRareAppearType = 0;
	uint32 Coin = 0;
	uint32 EnemySavedHp[3];
	GfRealTime SaveTime;
	float CameraHeight = -0.5f;
	GfMinigameData Minigame;
	MM_UNUSED_FIELDS(uint32, 12);
	float CameraYaw = 0.0f;
	float CameraPitch = 0.0f;
	bool bCameraManual = false;
	bool bHikariCurrent = false;
	uint16 LoadEventId = 0;
	MM_UNUSED_FIELD(uint8);
	bool bEndGameSave = false;
	uint8 CameraSide = 1;
	bool bMomoImaginaryCurrent = false;
	GfEventData Events[500];
	uint32 EventCount;
	GfSaveAchievementPopupData SaveAchievementPopups[100];
	MM_UNUSED_FIELD(uint32);
	uint32 AocInstalled[5];
	uint16 GameVersion;
	MM_UNUSED_FIELDS(uint32, 193);
	uint32 SaveAchievementPopupCount = 0;
	GfDriverExData DriversEx[GF_DRIVER_MAX];
	GfArenaData Arena;
	GfNamedEnemyClearData NamedEnemyClears[300];
	uint16 NamedEnemyDefeatCount[800];
	GfItemBoxExData ItemBoxEx;
	MM_UNUSED_FIELDS(uint32, 8192);
};

static_assert(sizeof(GfGameData) == 0x126D80);

struct GfSystemData
{
	uint32 Magic = GF_SAVE_DATA_MAGIC;
	MM_UNUSED_FIELD(uint32);
	GfRealTime SaveTime;
};

static_assert(sizeof(GfSystemData) == 0x10);

struct GfSaveData
{
	GfSystemData System;
	GfGameData Game;
};

static_assert(sizeof(GfSaveData) == 0x126D90);

MM_NAMESPACE_END()
