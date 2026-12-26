#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataDifficulty : public mm::NoInstance
{
public:
	static void SetDifficulty(GfOptionsData& InOutOptionsData, GfGameDifficulty InDifficulty);
	static void SetCustomDifficultyParam(GfOptionsData& InOutOptionsData, uint32 InSettingId, uint8 InStep);
	static uint32 GetBattleDifficultyParam(const GfOptionsData& InOptionsData, uint32 InSettingId);
	static uint8 GetBattleDifficultyStep(const GfOptionsData& InOptionsData, uint32 InSettingId);
};

MM_NAMESPACE_END()
