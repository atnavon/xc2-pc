#include "DrEnvTime.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrEnvLightPackBinary.h"
#include "DrFogObj.h"
#include "DrManager.h"
#include "DrPostParams.h"

void ml::DrEnvTime::Initialize(const ml::bin::DrEnvTimeData* InBinData)
{
	BinData = InBinData;
	BinGroups = mm::Mem::Offset<ml::bin::DrEnvTimeGroup>(InBinData, InBinData->GroupsOffset);
	GroupCount = InBinData->GroupCount;
}

void ml::DrEnvTime::Update(ml::DrManager* InDrawManager, uint8 InViewIndex, bool bInZoneChanged)
{
	const ml::DrPostParams& PostParams = InDrawManager->GetPostParams(InViewIndex);

	DayTime = InDrawManager->GetDayTime();

	if (PostParams.bPendingEndWeatherFade_Dbl[ml::DrDblNow]
		or InViewIndex != 0
		or PostParams.bSceneReset
		or InDrawManager->GetCalcManager().GetViewManager().IsCameraPosResetLarge())
	{
		WeatherFadeRemaining = 0.0f;
	}
	else if (bInZoneChanged or Weather != PostParams.Weather)
	{
		WeatherFadeRemaining = PostParams.PendingWeatherFadeDuration_Dbl[ml::DrDblNow];
	}
	else
	{
		WeatherFadeRemaining = mm::Math::Max(WeatherFadeRemaining - InDrawManager->GetSpeed(), 0.0f);
	}

	if (WeatherFadeRemaining == 0.0f)
	{
		WeatherFadeAlpha = 1.0f;
	}
	else
	{
		WeatherFadeAlpha = mm::Math::Sat(InDrawManager->GetSpeed() / WeatherFadeRemaining);
	}

	Weather = PostParams.Weather;
}

void ml::DrEnvTime::UpdateLight(mm::Col3& OutColor, float& OutShadowStrength, int32 InTimeGroupIndex, float InIntensity)
{
	const ml::bin::DrEnvTimeGroup* BinGroup = &BinGroups[InTimeGroupIndex];
	const ml::bin::DrEnvTimeWeather* BinWeathers = mm::Mem::Offset<ml::bin::DrEnvTimeWeather>(BinData, BinGroup->WeathersOffset);
	const ml::bin::DrEnvTimeWeather* BinWeather = &BinWeathers[0];

	if (Weather)
	{
		for (uint32 i = 0; i < BinGroup->WeatherCount; ++i)
		{
			if (mm::Bit::Test(BinWeathers[i].WeatherBitmap, Weather - 1))
			{
				BinWeather = &BinWeathers[i];

				break;
			}
		}
	}

	uint32 IntervalCount = BinWeather->IntervalCount;
	const ml::bin::DrEnvTimeIntervalLight* BinIntervals = mm::Mem::Offset<ml::bin::DrEnvTimeIntervalLight>(BinData, BinWeather->IntervalsOffset);
	const ml::bin::DrEnvTimeIntervalLight* BinInterval = BinIntervals;
	const ml::bin::DrEnvTimeIntervalLight* BinPrevInterval = &BinIntervals[IntervalCount - 1];
	float IntervalTime = DayTime;

	if (IntervalCount > 1)
	{
		if (DayTime < BinIntervals[0].StartTime)
		{
			BinInterval += IntervalCount - 1;
			BinPrevInterval -= 1;
			IntervalTime += 1.0f;
		}
		else if (DayTime >= BinIntervals[IntervalCount - 1].StartTime)
		{
			BinInterval += IntervalCount - 1;
			BinPrevInterval -= 1;
		}
		else
		{
			for (uint32 j = 0; j < IntervalCount - 1; ++j)
			{
				if (IntervalTime < BinIntervals[j + 1].StartTime)
				{
					BinInterval = &BinIntervals[j];

					if (j == 0)
					{
						BinPrevInterval = &BinIntervals[IntervalCount - 1];
					}
					else
					{
						BinPrevInterval = &BinIntervals[j - 1];
					}

					break;
				}
			}
		}
	}

	float ElapsedTime = IntervalTime - BinInterval->StartTime;
	mm::Col3 BlendColor;
	float BlendIntensity;
	float BlendShadowStrength;

	if (BinInterval != BinPrevInterval and ElapsedTime < BinInterval->BlendTime)
	{
		float BlendAlpha = ElapsedTime / BinInterval->BlendTime;

		BlendColor = mm::Col3::Lerp(BinPrevInterval->Color, BinInterval->Color, BlendAlpha);
		BlendIntensity = mm::Math::Lerp(BinPrevInterval->Intensity, BinInterval->Intensity, BlendAlpha);
		BlendShadowStrength = mm::Math::Lerp(BinPrevInterval->ShadowStrength, BinInterval->ShadowStrength, BlendAlpha);
	}
	else
	{
		BlendColor = BinInterval->Color;
		BlendIntensity = BinInterval->Intensity;
		BlendShadowStrength = BinInterval->ShadowStrength;
	}

	OutColor = BlendColor * mm::Col3(BlendIntensity * InIntensity);
	OutShadowStrength = BlendShadowStrength;
}

void ml::DrEnvTime::UpdateFog(ml::DrFogObj* InFogObj, const ml::bin::DrEnvFog* InBinFog)
{
	const ml::bin::DrEnvTimeGroup* BinGroup = &BinGroups[InBinFog->TimeGroupIndex];
	const ml::bin::DrEnvTimeWeather* BinWeathers = mm::Mem::Offset<ml::bin::DrEnvTimeWeather>(BinData, BinGroup->WeathersOffset);
	const ml::bin::DrEnvTimeWeather* BinWeather = &BinWeathers[0];

	if (Weather)
	{
		for (uint32 i = 0; i < BinGroup->WeatherCount; ++i)
		{
			if (mm::Bit::Test(BinWeathers[i].WeatherBitmap, Weather - 1))
			{
				BinWeather = &BinWeathers[i];

				break;
			}
		}
	}

	uint32 IntervalCount = BinWeather->IntervalCount;
	const ml::bin::DrEnvTimeIntervalFog* BinIntervals = mm::Mem::Offset<ml::bin::DrEnvTimeIntervalFog>(BinData, BinWeather->IntervalsOffset);
	const ml::bin::DrEnvTimeIntervalFog* BinInterval = BinIntervals;
	const ml::bin::DrEnvTimeIntervalFog* BinPrevInterval = &BinIntervals[IntervalCount - 1];
	float IntervalTime = DayTime;

	if (IntervalCount > 1)
	{
		if (DayTime < BinIntervals[0].StartTime)
		{
			BinInterval += IntervalCount - 1;
			BinPrevInterval -= 1;
			IntervalTime += 1.0f;
		}
		else if (DayTime >= BinIntervals[IntervalCount - 1].StartTime)
		{
			BinInterval += IntervalCount - 1;
			BinPrevInterval -= 1;
		}
		else
		{
			for (uint32 j = 0; j < IntervalCount - 1; ++j)
			{
				if (IntervalTime < BinIntervals[j + 1].StartTime)
				{
					BinInterval = &BinIntervals[j];

					if (j == 0)
					{
						BinPrevInterval = &BinIntervals[IntervalCount - 1];
					}
					else
					{
						BinPrevInterval = &BinIntervals[j - 1];
					}

					break;
				}
			}
		}
	}

	float ElapsedTime = IntervalTime - BinInterval->StartTime;
	mm::Col3 IntervalColor;
	mm::Col3 IntervalHorizonColor;
	mm::Col3 IntervalSunColor;
	float IntervalSkyIntensity;
	float IntervalHorizonFalloff;
	float IntervalSunFalloff;
	float IntervalNear;
	float IntervalFar;
	float IntervalDensity;
	float IntervalFalloff;
	float IntervalGodRayStrength;
	float IntervalGodRayFalloff;

	if (BinInterval != BinPrevInterval and ElapsedTime < BinInterval->BlendTime)
	{
		float BlendAlpha = ElapsedTime / BinInterval->BlendTime;

		IntervalColor = mm::Col3::Lerp(BinPrevInterval->Color, BinInterval->Color, BlendAlpha);
		IntervalHorizonColor = mm::Col3::Lerp(BinPrevInterval->HorizonColor, BinInterval->HorizonColor, BlendAlpha);
		IntervalSunColor = mm::Col3::Lerp(BinPrevInterval->SunColor, BinInterval->SunColor, BlendAlpha);
		IntervalSkyIntensity = mm::Math::Lerp(BinPrevInterval->SkyIntensity, BinInterval->SkyIntensity, BlendAlpha);
		IntervalHorizonFalloff = mm::Math::Lerp(BinPrevInterval->HorizonFalloff, BinInterval->HorizonFalloff, BlendAlpha);
		IntervalSunFalloff = mm::Math::Lerp(BinPrevInterval->SunFalloff, BinInterval->SunFalloff, BlendAlpha);
		IntervalNear = mm::Math::Lerp(BinPrevInterval->Near, BinInterval->Near, BlendAlpha);
		IntervalFar = mm::Math::Lerp(BinPrevInterval->Far, BinInterval->Far, BlendAlpha);
		IntervalFalloff = InBinFog->Falloff;
		IntervalDensity = mm::Math::Lerp(BinPrevInterval->Density, BinInterval->Density, BlendAlpha);
		IntervalGodRayFalloff = mm::Math::Lerp(BinPrevInterval->GodRayFalloff, BinInterval->GodRayFalloff, BlendAlpha);
		IntervalGodRayStrength = mm::Math::Lerp(BinPrevInterval->GodRayStrength, BinInterval->GodRayStrength, BlendAlpha);
	}
	else
	{
		IntervalColor = BinInterval->Color;
		IntervalHorizonColor = BinInterval->HorizonColor;
		IntervalSunColor = BinInterval->SunColor;
		IntervalSkyIntensity = BinInterval->SkyIntensity;
		IntervalHorizonFalloff = BinInterval->HorizonFalloff;
		IntervalSunFalloff = BinInterval->SunFalloff;
		IntervalNear = BinInterval->Near;
		IntervalFar = BinInterval->Far;
		IntervalFalloff = InBinFog->Falloff;
		IntervalDensity = BinInterval->Density;
		IntervalGodRayFalloff = BinInterval->GodRayFalloff;
		IntervalGodRayStrength = BinInterval->GodRayStrength;
	}

	if (IsWeatherFade())
	{
		IntervalColor = mm::Col3::Lerp(InFogObj->GetColor(), IntervalColor, WeatherFadeAlpha);
		IntervalHorizonColor = mm::Col3::Lerp(InFogObj->GetHorizonColor(), IntervalHorizonColor, WeatherFadeAlpha);
		IntervalSunColor = mm::Col3::Lerp(InFogObj->GetSunColor(), IntervalSunColor, WeatherFadeAlpha);
		IntervalSkyIntensity = mm::Math::Lerp(InFogObj->GetSkyIntensity(), IntervalSkyIntensity, WeatherFadeAlpha);
		IntervalHorizonFalloff = mm::Math::Lerp(InFogObj->GetHorizonFalloff(), IntervalHorizonFalloff, WeatherFadeAlpha);
		IntervalSunFalloff = mm::Math::Lerp(InFogObj->GetSunFalloff(), IntervalSunFalloff, WeatherFadeAlpha);
		IntervalNear = mm::Math::Lerp(InFogObj->GetNear(), IntervalNear, WeatherFadeAlpha);
		IntervalFar = mm::Math::Lerp(InFogObj->GetFar(), IntervalFar, WeatherFadeAlpha);
		IntervalFalloff = mm::Math::Lerp(InFogObj->GetFalloff(), IntervalFalloff, WeatherFadeAlpha);
		IntervalDensity = mm::Math::Lerp(InFogObj->GetDensity(), IntervalDensity, WeatherFadeAlpha);
		IntervalGodRayFalloff = mm::Math::Lerp(InFogObj->GetGodRayFalloff(), IntervalGodRayFalloff, WeatherFadeAlpha);
		IntervalGodRayStrength = mm::Math::Lerp(InFogObj->GetGodRayStrength(), IntervalGodRayStrength, WeatherFadeAlpha);
	}

	InFogObj->SetColor(IntervalColor);
	InFogObj->SetHorizonColor(IntervalHorizonColor);
	InFogObj->SetSunColor(IntervalSunColor);
	InFogObj->SetSkyIntensity(IntervalSkyIntensity);
	InFogObj->SetHorizonFalloff(IntervalHorizonFalloff);
	InFogObj->SetSunFalloff(IntervalSunFalloff);
	InFogObj->SetNear(IntervalNear);
	InFogObj->SetFar(IntervalFar);
	InFogObj->SetFalloff(IntervalFalloff);
	InFogObj->SetDensity(IntervalDensity);
	InFogObj->SetGodRayFalloff(IntervalGodRayFalloff);
	InFogObj->SetGodRayStrength(IntervalGodRayStrength);
}

bool ml::DrEnvTime::IsWeatherFade()
{
	return WeatherFadeRemaining != 0.0f;
}

float ml::DrEnvTime::GetWeatherFadeAlpha()
{
	return WeatherFadeAlpha;
}

float ml::DrEnvTime::GetWeatherFadeRemaining()
{
	return WeatherFadeRemaining;
}
