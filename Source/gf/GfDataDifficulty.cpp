#include "GfDataDifficulty.h"

#include "GfBdat_BTL_DifSetting.h"
#include "GfSaveData.h"

static uint32 GetDifficultyValue(uint32 InSettingId, GfGameDifficulty InDifficulty)
{
	switch (InDifficulty)
	{
		case GfGameDifficulty_Normal:
			return BTL_DifSetting_Normal(InSettingId);
		case GfGameDifficulty_Easy:
			return BTL_DifSetting_Easy(InSettingId);
		case GfGameDifficulty_Hard:
			return BTL_DifSetting_Hard(InSettingId);
		case GfGameDifficulty_Ultimate_DEPRECATED:
			return BTL_DifSetting_Ult(InSettingId);
	}

	return 0;
}

static uint8 GetDifficultyStep(uint32 InSettingId, GfGameDifficulty InDifficulty)
{
	uint32 Interval = BTL_DifSetting_Interval(InSettingId);

	if (Interval == 0)
	{
		return 0;
	}

	return (GetDifficultyValue(InSettingId, InDifficulty) - BTL_DifSetting_ParamMin(InSettingId)) / Interval;
}

void GfDataDifficulty::SetDifficulty(GfOptionsData& InOutOptionsData, GfGameDifficulty InDifficulty)
{
	if (InDifficulty == GfGameDifficulty_Custom)
	{
		InOutOptionsData.DifficultySettings[GfDifficultySettingId_EnemyFightComboSpeed - 1] = GetDifficultyStep(GfDifficultySettingId_EnemyFightComboSpeed, GfGameDifficulty_Normal);
		InOutOptionsData.DifficultySettings[GfDifficultySettingId_AngryBuff - 1] = GetDifficultyStep(GfDifficultySettingId_AngryBuff, GfGameDifficulty_Normal);
	}
	else
	{
		for (uint32 i = 0; i < mm::CountOf(InOutOptionsData.DifficultySettings); ++i)
		{
			InOutOptionsData.DifficultySettings[i] = GetDifficultyStep(i + 1, InDifficulty);
		}
	}

	InOutOptionsData.Difficulty = InDifficulty;
}

void GfDataDifficulty::SetCustomDifficultyParam(GfOptionsData& InOutOptionsData, uint32 InSettingId, uint8 InStep)
{
	InOutOptionsData.DifficultySettings[InSettingId - 1] = InStep;

	SetDifficulty(InOutOptionsData, GfGameDifficulty_Custom);
}

uint32 GfDataDifficulty::GetBattleDifficultyParam(const GfOptionsData& InOptionsData, uint32 InSettingId)
{
	uint8 Step;

	if (InOptionsData.Difficulty == GfGameDifficulty_Custom)
	{
		Step = InOptionsData.DifficultySettings[InSettingId - 1];
	}
	else
	{
		Step = GetDifficultyStep(InSettingId, (GfGameDifficulty)InOptionsData.Difficulty);
	}

	return BTL_DifSetting_ParamMin(InSettingId) + BTL_DifSetting_Interval(InSettingId) * Step;
}

uint8 GfDataDifficulty::GetBattleDifficultyStep(const GfOptionsData& InOptionsData, uint32 InSettingId)
{
	return InOptionsData.DifficultySettings[InSettingId - 1];
}
