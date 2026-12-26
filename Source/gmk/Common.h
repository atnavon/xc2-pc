#pragma once

#include "gmk.h"

MM_NAMESPACE(gmk)

enum Type : uint32
{
	Type_Enemy = 0,
	Type_RoutedEnemy = 1,
	Type_RoutedEnemyPoint = 2,
	Type_Npc = 3,
	Type_RoutedNpc = 4,
	Type_RoutedNpcPoint = 5,
	Type_MapObj = 6,
	Type_RoutedMapObj = 7,
	Type_RoutedMapObjPoint = 8,
	Type_TreasureBox = 9,
	Type_Event = 10,
	Type_BattleLock = 11,
	Type_FieldLock = 12,
	Type_Effect = 13,
	Type_EffectLocator = 14,
	Type_Se = 15,
	Type_SeLine = 16,
	Type_SeLinePoint = 17,
	Type_Mob = 18,
	Type_RoutedMob = 19,
	Type_RoutedMobPoint = 20,
	Type_Landmark = 21,
	Type_Route = 22,
	Type_RoutePoint = 23,
	Type_FormPc = 24,
	Type_FormNpc = 25,
	Type_FormPcEvent = 26,
	Type_FormNpcEvent = 27,
	Type_Collection = 28,
	Type_AreaBgm = 29,
	Type_AreaWeather = 30,
	Type_Salvage = 31,
	Type_SalvageLocator = 32,
	Type_MapGimmick = 33,
	Type_Precious = 34,
	Type_Grave = 35,
	Type_KizunaTalk = 36,
	Type_Jump = 37,
	Type_Warp = 38,
	Type_SquadLeader = 39,
	Type_SquadMember = 40,
	Type_Door = 41,
	Type_Elevator = 42,
	Type_ElevatorLocator = 43,
	Type_MapJump = 44,
	Type_FieldVolume = 45,
	Type_Climbing = 46,
	Type_Blade = 47,
	Type_DmgGimmick = 48,
	Type_DmgPhantom = 49,
	Type_DmgEffect = 50,
	Type_DmgSe = 51,
	Type_Trigger = 52,
	Type_TargetPoint = 53,
	Type_RoutedFootPrint = 54,
	Type_RoutedFootPrintPoint = 55,
	Type_AntiBladeArea = 56,
	Type_Tutorial = 57,
	Type_EnemyWave = 58,
	Type_BattleChallenge = 59,
	Type_BattleChallengeReward = 60,
	Type_BattleChallengePortal = 61,
	Type_COUNT,
};

enum ShapeType : uint32
{
	ShapeType_None = 0,
	ShapeType_Point = 1,
	ShapeType_Sphere = 2,
	ShapeType_Box = 3,
	ShapeType_Capsule = 4,
};

struct DistCond
{
	float RadiusSqr = 0.0f;
};

struct DistHeightCond
{
	float RadiusSqr = 0.0f;
	float HeightSqr = 0.0f;
};

struct GameCond
{
	uint16 ConditionId = 0;
};

struct ScenarioCond
{
	uint16 ScenarioMin = 0;
	uint16 ScenarioMax = 0;
};

struct QuestCond
{
	uint16 QuestId = 0;
	uint8 QuestMin = 0;
	uint8 QuestMax = 0;
};

struct TimeCond
{
	uint16 TimeRangeMask = UINT16_MAX;
};

struct WeatherCond
{
	uint32 WeatherPresetMask = UINT32_MAX;
};

struct InOutCond
{
	bool bIn = true;
	bool bOut = true;
};

struct CloudCond
{
	uint32 CloudSeaType = NO_INDEX;
};

struct GimmickCond
{
	uint8 Type = 0;
	uint16 Id = 0;
};

enum InterestPosType : uint32
{
	InterestPosType_Player,
	InterestPosType_Camera,
};

MM_NAMESPACE_END()
