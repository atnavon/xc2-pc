#pragma once

#include "gf.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfArenaChallengeType : uint8
{
	GfArenaChallengeType_Normal,
	GfArenaChallengeType_ScoreAttack,
	GfArenaChallengeType_LevelUp,
	GfArenaChallengeType_ThirdParty,
	GfArenaChallengeType_COUNT,
};

enum GfArenaChallengeState : uint8
{
	GfArenaChallengeState_None,
	GfArenaChallengeState_Ready,
	GfArenaChallengeState_Done,
};

struct GfArenaDriverLimitInfo
{
	uint16 DriverId = 0;
	uint16 PrevLevel = 0;
	uint16 NewLevel = 0;
};

struct GfArenaBladeLimitInfo
{
	uint16 BladeId = 0;
	uint16 PrevWeaponDamage = 0;
	uint16 NewWeaponDamage = 0;
};

struct GfArenaLimitInfo
{
	mm::InlineVector<GfArenaDriverLimitInfo, GF_DRIVER_MAX> Drivers;
	mm::InlineVector<GfArenaBladeLimitInfo, GF_BLADE_MAX> Blades;
};

struct GfArenaMenuInfo
{
	uint16 ChallengeId = 0;
	uint16 LevelMax = 0;
	GfArenaChallengeType Type = GfArenaChallengeType_Normal;
	uint16 Difficulty = 0;
	uint16 JoinNumber = 0;
	uint16 TimeLimit = 0;
	uint16 NeedDefeat = 0;
	uint16 DriverIds[GF_PARTY_ACTIVE_MAX] = {};
	bool bHide = false;
	bool bHideCondition = false;
	bool bCondition = false;
	bool bCondition2 = false;
	float BoxRates[3] = {};
	uint32 ClearTime = 0;
	uint32 RecordClearTime = 0;
	uint32 Score = 0;
	uint32 EtherCube = 0;
	GfArenaLimitInfo LimitInfo;
	GfArenaChallengeState State = GfArenaChallengeState_None;
};

struct GfArenaStartInfo
{
	uint16 ChallengeId = 0;
	GfGameDifficulty Difficulty = GfGameDifficulty_Normal;
};

MM_NAMESPACE_END()
