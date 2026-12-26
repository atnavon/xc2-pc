#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

enum GfFieldVoiceType : uint32
{
	GfFieldVoiceType_Jump = 0,
	GfFieldVoiceType_FallDead = 1,
	GfFieldVoiceType_HighLanding = 2,
	GfFieldVoiceType_TreasureBox = 3,
	GfFieldVoiceType_Collect = 4,
	GfFieldVoiceType_Landmark = 5,
	GfFieldVoiceType_Unexplored = 6,
	GfFieldVoiceType_LevelUp = 8,
	GfFieldVoiceType_ExitInn = 9,
	GfFieldVoiceType_MercenariesIn = 13,
	GfFieldVoiceType_MercenariesLeader = 14,
	GfFieldVoiceType_MercenariesStart = 15,
	GfFieldVoiceType_MercenariesEnd = 16,
	GfFieldVoiceType_ReleaseBlade = 18,
	GfFieldVoiceType_SkipTravelMap = 19,
	GfFieldVoiceType_SkipTravel = 20,
	GfFieldVoiceType_RestartGameOver = 21,
	GfFieldVoiceType_Restart = 22,
	GfFieldVoiceType_Achievement = 25,
	GfFieldVoiceType_AchievementKey = 26,
	GfFieldVoiceType_AchievementAll = 27,
	GfFieldVoiceType_Favorite = 29,
	GfFieldVoiceType_BadWeather = 30,
	GfFieldVoiceType_Morning = 31,
	GfFieldVoiceType_Evening = 32,
	GfFieldVoiceType_Engage = 36,
};

class GfVoiceUtil
{
public:
	static GfVoiceHandle PlayFieldVoice(const GfObjIdent& InObjIdent, GfFieldVoiceType InType, uint32 InPriority);
	static GfVoiceHandle PlayFieldVoice(const GfObjIdent& InObjIdent, GfFieldVoiceType InType, uint32 InParam1, uint32 InParam2, uint32 InPriority);
	static GfVoiceHandle PlaySalvageVoice(GfObjHandle InObjHandle, uint32 InIndex);
};

MM_NAMESPACE_END()
