#include "DrEnvVolumeManager.h"

#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrEnvVolumeBinary.h"
#include "DrEnvVolumePack.h"
#include "DrIniManager.h"
#include "DrManager.h"
#include "DrPostParams.h"

#include "cloud/ObjManager.h"

ml::DrEnvVolumeManager::DrEnvVolumeManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;
}

ml::DrEnvVolumeManager::~DrEnvVolumeManager()
{
	PendingAddPacks_Dbl[0].DeleteAll(DrawManager->GetClassMem());
	PendingAddPacks_Dbl[1].DeleteAll(DrawManager->GetClassMem());
	Packs.DeleteAll(DrawManager->GetClassMem());
}

void ml::DrEnvVolumeManager::Update()
{
	ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	bool bResetClouds = false;

	for (auto Iter = PendingAddPacks_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrEnvVolumePack* Pack = *Iter;

		Iter.RemoveCurrent();

		Packs.Add(Pack);

		bResetClouds = true;
	}

	for (auto Iter = Packs.Iter(); Iter; ++Iter)
	{
		ml::DrEnvVolumePack* Pack = *Iter;

		if (Pack->IsRelease())
		{
			Iter.DeleteCurrent(DrawManager->GetClassMem());

			bResetClouds = true;
		}
	}

	PostParams.bSceneReset = PostParams.bPendingSceneReset_Dbl[ml::DrDblNow];
	PostParams.bPendingSceneReset_Dbl[ml::DrDblNow] = false;

	if (Packs.IsEmpty())
	{
		ActivePack = nullptr;
		ActivePostParamId = NO_INDEX;

		return;
	}

	mm::Vec3 CameraPos = DrawManager->GetCalcManager().GetViewManager().GetCameraPos();
	ml::DrEnvVolumeQueryResult QueryResult;
	ml::DrEnvVolumePack* NewActivePack = *Packs.Front();

	for (ml::DrEnvVolumePack* Pack : Packs)
	{
		if (not Pack->IsReleaseAll())
		{
			if (Pack->Query(&QueryResult, CameraPos, 0.0f))
			{
				NewActivePack = Pack;
			}
		}
	}

	if (ActivePack != NewActivePack or ActivePostParamId != QueryResult.PostParamId)
	{
		WeatherFadeRemaining = PostParams.PendingWeatherFadeDuration_Dbl[ml::DrDblNow];
	}

	bool bWeatherChange = Weather != PostParams.Weather;

	Weather = PostParams.Weather;
	ActivePack = NewActivePack;
	ActivePostParamId = QueryResult.PostParamId;

	UpdateWeatherFade(bWeatherChange);
	UpdateCloudFade(bWeatherChange, bResetClouds);
	UpdatePostParams(bWeatherChange);
}

void ml::DrEnvVolumeManager::UpdateWeatherFade(bool bInWeatherChanged)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (PostParams.bPendingEndWeatherFade_Dbl[ml::DrDblNow])
	{
		WeatherFadeRemaining = 0.0f;
	}
	else if (bInWeatherChanged)
	{
		WeatherFadeRemaining = PostParams.PendingWeatherFadeDuration_Dbl[ml::DrDblNow];
	}
	else
	{
		WeatherFadeRemaining = mm::Math::Max(WeatherFadeRemaining - DrawManager->GetSpeed(), 0.0f);
	}

	if (WeatherFadeRemaining == 0.0f)
	{
		WeatherFadeAlpha = 1.0f;
	}
	else
	{
		WeatherFadeAlpha = mm::Math::Min(DrawManager->GetSpeed() / WeatherFadeRemaining, 1.0f);
	}

	DayTime = DrawManager->GetDayTime();
}

void ml::DrEnvVolumeManager::UpdateCloudFade(bool bInWeatherChanged, bool bInReset)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (bInWeatherChanged)
	{
		CloudFadeRemaining = 600.0f;
		CloudFadeAlpha = 0.0f;
	}
	else if (bInReset or PostParams.bSceneReset or DrawManager->GetCalcManager().GetViewManager().IsCameraPosResetLarge())
	{
		CloudFadeRemaining = 0.0f;
		CloudFadeAlpha = 1.0f;
	}
	else
	{
		CloudFadeRemaining = mm::Math::Max(CloudFadeRemaining - DrawManager->GetSpeed(), 0.0f);

		if (CloudFadeRemaining == 0.0f)
		{
			CloudFadeAlpha = 1.0f;
		}
		else
		{
			CloudFadeAlpha = mm::Math::Sat(DrawManager->GetSpeed() / CloudFadeRemaining);
		}
	}
}

void ml::DrEnvVolumeManager::UpdateRainFade(bool bInWeatherChanged)
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (bInWeatherChanged)
	{
		RainFadeRemaining = PostParams.RainFadeDuration;
	}
	else
	{
		RainFadeRemaining = mm::Math::Max(RainFadeRemaining - DrawManager->GetSpeed(), 0.0f);
	}

	if (RainFadeRemaining == 0.0f)
	{
		RainFadeAlpha = 1.0f;
	}
	else
	{
		RainFadeAlpha = mm::Math::Min(DrawManager->GetSpeed() / RainFadeRemaining, 1.0f);
	}
}

void ml::DrEnvVolumeManager::UpdatePostParams(bool bInWeatherChanged)
{
	const ml::bin::DrEnvPostParamData* BinPostParamData = ActivePack->GetBinPostParamData();
	const ml::bin::DrEnvPostParamGroup* BinGroup = mm::Mem::Offset<ml::bin::DrEnvPostParamGroup>(BinPostParamData, BinPostParamData->GroupsOffset, ActivePostParamId);
	float DayTimeMinutes = DayTime * 1440.0f;
	const ml::bin::DrEnvPostParamTimeInterval* BinCurInterval = nullptr;
	const ml::bin::DrEnvPostParamTimeInterval* BinPrevInterval = nullptr;
	const ml::bin::DrEnvPostParamTimeInterval* BinLastInterval = nullptr;

	if (not BinGroup->TimeIntervalCount)
	{
		return;
	}

	for (uint32 k = 0; k < BinGroup->TimeIntervalCount; ++k)
	{
		const ml::bin::DrEnvPostParamTimeInterval* BinInterval = mm::Mem::Offset<ml::bin::DrEnvPostParamTimeInterval>(BinPostParamData, BinPostParamData->TimeIntervalsOffset, BinGroup->FirstTimeIntervalIndex + k);

		if (not mm::Bit::Test(BinInterval->WeatherBitmap, Weather))
		{
			continue;
		}

		if (not BinLastInterval or BinInterval->DayTimeStartMinutes >= BinLastInterval->DayTimeStartMinutes)
		{
			BinLastInterval = BinInterval;
		}

		if (BinInterval->DayTimeStartMinutes < DayTimeMinutes)
		{
			BinCurInterval = BinInterval;
		}
	}

	if (not BinCurInterval)
	{
		BinCurInterval = BinLastInterval;
	}

	for (uint32 k = 0; k < BinGroup->TimeIntervalCount; ++k)
	{
		const ml::bin::DrEnvPostParamTimeInterval* BinInterval = mm::Mem::Offset<ml::bin::DrEnvPostParamTimeInterval>(BinPostParamData, BinPostParamData->TimeIntervalsOffset, BinGroup->FirstTimeIntervalIndex + k);

		if (not mm::Bit::Test(BinInterval->WeatherBitmap, Weather))
		{
			continue;
		}

		if (BinInterval->DayTimeStartMinutes < BinCurInterval->DayTimeStartMinutes)
		{
			BinPrevInterval = BinInterval;
		}
	}

	if (not BinPrevInterval)
	{
		BinPrevInterval = BinLastInterval;
	}

	ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
	ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrPostParamsOverride& PostParamsOverride = PostParams.Override_Dbl[ml::DrDblNow];
	float IntervalBlendAlpha = 1.0f;

	if (BinCurInterval != BinPrevInterval and BinCurInterval->BlendDayTimeMinutes)
	{
		float BlendStart = BinCurInterval->DayTimeStartMinutes / 1440.0f;
		float BlendDuration = BinCurInterval->BlendDayTimeMinutes / 1440.0f;
		float BlendCurrent = DayTime;

		if (BlendCurrent < BlendStart)
		{
			BlendCurrent += 1.0f;
		}

		float BlendElapsed = BlendCurrent - BlendStart;

		if (BlendElapsed < BlendDuration)
		{
			IntervalBlendAlpha = mm::Math::Sat(BlendElapsed / BlendDuration);
		}
		else
		{
			IntervalBlendAlpha = 1.0f;
		}
	}

	PostParams.LightZoneId = BinCurInterval->LightZoneId;
	PostParams.bIndoor = (BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_Indoor);

	cloud::Manager& CloudManager = DrawManager->GetCloudManager();
	cloud::ObjParams& CloudParams = CloudManager.GetObjManager().GetParams();

	if (BinCurInterval->Flags & (ml::bin::DrEnvPostParamTimeIntervalFlag_CloudPlane | ml::bin::DrEnvPostParamTimeIntervalFlag_CloudSky | ml::bin::DrEnvPostParamTimeIntervalFlag_CloudModel))
	{
		if (BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudPlane)
		{
			CloudParams.bPlaneEnable = true;
			CloudParams.bPlaneSideEnable = BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudPlaneSide;
		}
		else
		{
			CloudParams.bPlaneEnable = false;
			CloudParams.bPlaneSideEnable = false;
		}

		CloudParams.bSkyEnable = BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudSky;
		CloudParams.bModelEnable = BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudModel;

		if (BinPostParamData->CloudPlanesOffset or BinPostParamData->CloudSkiesOffset or BinPostParamData->CloudModelsOffset)
		{
			UpdateCloudParams(IntervalBlendAlpha, BinCurInterval, BinPrevInterval);
		}
	}
	else
	{
		CloudParams.bPlaneEnable = false;
		CloudParams.bPlaneSideEnable = false;
		CloudParams.bSkyEnable = false;
		CloudParams.bModelEnable = false;
	}

	ViewManager.SetIsCloudPlane(CloudParams.bPlaneEnable);
	ViewManager.SetIsCloudHole(CloudParams.bHole);
	ViewManager.SetCloudPlaneHeight(CloudParams.PlaneHeight);

	if (not PostParamsOverride.bOverrideColorFilter or PostParamsOverride.ColorFilterIdNear == NO_INDEX)
	{
		PostParams.ColorFilterIdNear = BinCurInterval->ColorFilterIdNear;

		if (BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_ColorFilterDepthBlend)
		{
			PostParams.ColorFilterIdFar = BinCurInterval->ColorFilterIdFar;
			PostParams.bColorFilterDepthBlend = true;
		}
		else
		{
			PostParams.ColorFilterIdFar = BinCurInterval->ColorFilterIdNear;
		}

		PostParams.ColorFilterPrevIdNear = BinPrevInterval->ColorFilterIdNear;

		if (BinPrevInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_ColorFilterDepthBlend)
		{
			PostParams.ColorFilterPrevIdFar = BinPrevInterval->ColorFilterIdFar;
			PostParams.bColorFilterDepthBlend = true;
		}
		else
		{
			PostParams.ColorFilterPrevIdFar = BinPrevInterval->ColorFilterIdNear;
		}

		PostParams.ColorFilterBlendAlpha = IntervalBlendAlpha;
		PostParams.ColorFilterFadeAlpha = WeatherFadeAlpha;
		PostParams.ColorFilterFadeRemaining = 0.0f;
	}

	float FrameTime = DrawManager->GetSpeed() / ml::FRAME_RATE;

	bool bWeatherWet;
	int32 WeatherWetnessFadeTime;
	int32 WeatherWetnessPuddlesFadeTime;
	float WeatherWetnessShininessScale;

	DrawManager->GetIniManager().GetWetnessParams(Weather, bWeatherWet, WeatherWetnessFadeTime, WeatherWetnessPuddlesFadeTime, WeatherWetnessShininessScale);

	float WetnessFadeSpeed = 1.0f;
	float WetnessPuddlesFadeSpeed = 1.0f;

	if (WeatherWetnessFadeTime)
	{
		WetnessFadeSpeed = FrameTime * (1.0f / WeatherWetnessFadeTime);
	}

	if (WeatherWetnessPuddlesFadeTime)
	{
		WetnessPuddlesFadeSpeed = FrameTime * (1.0f / WeatherWetnessPuddlesFadeTime);
	}

	if (not bWeatherWet)
	{
		WetnessFadeSpeed = -WetnessFadeSpeed;
		WetnessPuddlesFadeSpeed = -WetnessPuddlesFadeSpeed;
	}

	float WetnessOutdoorFadeSpeed;

	if (BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_Indoor)
	{
		WetnessOutdoorFadeSpeed = -1.0f / (PostParams.WetnessIndoorFadeTime / 30.0f);
	}
	else
	{
		WetnessOutdoorFadeSpeed = 1.0f / (PostParams.WetnessOutdoorFadeTime / 30.0f);
	}

	PostParams.WetnessOutdoorFadeAlpha = mm::Math::Sat(PostParams.WetnessOutdoorFadeAlpha + FrameTime * WetnessOutdoorFadeSpeed);
	PostParams.WetnessStrength = mm::Math::Sat(PostParams.WetnessStrength + WetnessFadeSpeed);

	if ((WetnessFadeSpeed > 0.0f and PostParams.WetnessStrength >= 0.999f) or (WetnessFadeSpeed < 0.0f and PostParams.WetnessStrength <= 0.001f))
	{
		PostParams.WetnessPuddlesStrength = mm::Math::Sat(PostParams.WetnessPuddlesStrength + WetnessPuddlesFadeSpeed);
	}

	PostParams.WetnessOutdoorStrength = PostParams.WetnessStrength * PostParams.WetnessOutdoorFadeAlpha;

	if (WeatherWetnessShininessScale != PostParams.WetnessShininessScale)
	{
		if (WeatherWetnessShininessScale < PostParams.WetnessShininessScale)
		{
			PostParams.WetnessShininessScale = mm::Math::Max(PostParams.WetnessShininessScale - mm::Math::Abs(WetnessFadeSpeed), WeatherWetnessShininessScale);
		}
		else if (WeatherWetnessShininessScale > PostParams.WetnessShininessScale)
		{
			PostParams.WetnessShininessScale = mm::Math::Min(PostParams.WetnessShininessScale + mm::Math::Abs(WetnessFadeSpeed), WeatherWetnessShininessScale);
		}
	}

	float RainSign = (BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_Indoor) ? -1.0f : 1.0f;

	PostParams.RainStrength = mm::Math::Clamp(PostParams.RainStrength + ((FrameTime * 0.5f) * RainSign), 0.0f, PostParams.RainStrengthMax);

	if (BinCurInterval->RainFadeDuration)
	{
		PostParams.RainFadeDuration = BinCurInterval->RainFadeDuration;
	}
	else
	{
		PostParams.RainFadeDuration = PostParams.PendingWeatherFadeDuration_Dbl[ml::DrDblNow];
	}

	UpdateRainFade(bInWeatherChanged);

	if (PostParams.bToonDirIndoor)
	{
		float ToonSign = (BinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_Indoor) ? 1.0f : -1.0f;

		PostParams.ToonDirIndoor += (FrameTime / 3.0f) * ToonSign;
	}

	PostParams.ToonDirIndoor = mm::Math::Clamp(PostParams.ToonDirIndoor, PostParams.ToonDirIndoorMin, 1.0f);

	const ml::bin::DrEnvPostParamBlock* BinCurParamBlock = mm::Mem::Offset<ml::bin::DrEnvPostParamBlock>(BinPostParamData, BinPostParamData->ParamBlocksOffset, BinCurInterval->ParamBlockIndex);
	const ml::bin::DrEnvPostParamBlock* BinPrevParamBlock = mm::Mem::Offset<ml::bin::DrEnvPostParamBlock>(BinPostParamData, BinPostParamData->ParamBlocksOffset, BinPrevInterval->ParamBlockIndex);

	float NewTonemapStrengthMax = mm::Math::Lerp(BinPrevParamBlock->TonemapStrengthMax, BinCurParamBlock->TonemapStrengthMax, IntervalBlendAlpha);

	PostParams.bTonemapReset = false;

	if ((ViewManager.IsSceneAutoReset() and PostParams.TonemapStrengthMax != NewTonemapStrengthMax) or PostParams.bSceneReset)
	{
		PostParams.bTonemapReset = true;
	}

	if (IntervalBlendAlpha == 1.0f)
	{
		ParamLerp(PostParams.TonemapStrengthMin, BinCurParamBlock->TonemapStrengthMin, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapStrengthMax, BinCurParamBlock->TonemapStrengthMax, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapScale, BinCurParamBlock->TonemapScale, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapBloomStrengthMin, BinCurParamBlock->TonemapBloomStrengthMin, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapBloomStrengthMax, BinCurParamBlock->TonemapBloomStrengthMax, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapBloomScale, BinCurParamBlock->TonemapBloomScale, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapHistogramLow, BinCurParamBlock->TonemapHistogramLow, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapHistogramHigh, BinCurParamBlock->TonemapHistogramHigh, WeatherFadeAlpha);
		ParamLerp(PostParams.GodRayWeight, BinCurParamBlock->GodRayWeight, WeatherFadeAlpha);
		ParamLerp(PostParams.GodRayDecay, BinCurParamBlock->GodRayDecay, WeatherFadeAlpha);
		ParamLerp(PostParams.GodRayStrength, BinCurParamBlock->GodRayStrength, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAORadius, BinCurParamBlock->TSSAORadius, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOIntensityMul, BinCurParamBlock->TSSAOIntensityMul, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOIntensityPow, BinCurParamBlock->TSSAOIntensityPow, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOOutputStrength, BinCurParamBlock->TSSAOOutputStrength, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOPostBlurStrength, BinCurParamBlock->TSSAOPostBlurStrength, WeatherFadeAlpha);
		PostParams.bDepthOfField = BinCurParamBlock->Flags & ml::bin::DrEnvPostParamBlockFlag_DepthOfField;
		PostParams.bDepthOfFieldHighQuality = BinCurParamBlock->Flags & ml::bin::DrEnvPostParamBlockFlag_DepthOfFieldHighQuality;
		PostParams.bDepthOfFieldAutoFocus = BinCurParamBlock->Flags & ml::bin::DrEnvPostParamBlockFlag_DepthOfFieldAutoFocus;
		ParamLerp(PostParams.DepthOfFieldPixelRatio, BinCurParamBlock->DepthOfFieldPixelRatio, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldDistance, BinCurParamBlock->DepthOfFieldDistance, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldRange, BinCurParamBlock->DepthOfFieldRange, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldStrength, BinCurParamBlock->DepthOfFieldStrength, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldAperture, BinCurParamBlock->DepthOfFieldAperture, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldBlend, BinCurParamBlock->DepthOfFieldBlend, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldScaleLevel, BinCurParamBlock->DepthOfFieldScaleLevel, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldFocusIndex, BinCurParamBlock->DepthOfFieldFocusIndex, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldFocusRatio, BinCurParamBlock->DepthOfFieldFocusRatio, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldFocusMin, BinCurParamBlock->DepthOfFieldFocusMin, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendNear, BinCurParamBlock->ColorFilterDepthBlendNear, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendFar, BinCurParamBlock->ColorFilterDepthBlendFar, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendFalloff, BinCurParamBlock->ColorFilterDepthBlendFalloff, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendStrength, BinCurParamBlock->ColorFilterDepthBlendStrength, WeatherFadeAlpha);
		ParamLerp(PostParams.ShadowMapAngle, BinCurParamBlock->ShadowMapAngle, WeatherFadeAlpha);

		for (uint32 i = 0; i < 3; ++i)
		{
			ParamLerp(PostParams.ShadowMapTileSize[i], BinCurParamBlock->ShadowMapTileSize[i], WeatherFadeAlpha);
			ParamLerp(PostParams.ShadowMapDepthBias[i], BinCurParamBlock->ShadowMapDepthBias[i], WeatherFadeAlpha);
		}

		ParamLerp(PostParams.RainStrengthMax, BinCurParamBlock->RainStrengthMax, RainFadeAlpha);
		ParamLerp(PostParams.RainDarkness, BinCurParamBlock->RainDarkness, RainFadeAlpha);
		ParamLerp(PostParams.RainSpeed, BinCurParamBlock->RainSpeed, RainFadeAlpha);
		ParamLerp(PostParams.RainPitch, BinCurParamBlock->RainPitch, RainFadeAlpha);
		ParamLerp(PostParams.RainYaw, BinCurParamBlock->RainYaw, RainFadeAlpha);

		for (uint32 i = 0; i < 3; ++i)
		{
			ParamLerp(PostParams.RainLayerColor[i].R, BinCurParamBlock->RainLayerColor[i].x, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerColor[i].G, BinCurParamBlock->RainLayerColor[i].y, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerColor[i].B, BinCurParamBlock->RainLayerColor[i].z, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerColor[i].A, BinCurParamBlock->RainLayerColor[i].w, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerRange[i], BinCurParamBlock->RainLayerRange[i], RainFadeAlpha);
			ParamLerp(PostParams.RainLayerFrequencyHor[i], BinCurParamBlock->RainLayerFrequencyHor[i], RainFadeAlpha);
			ParamLerp(PostParams.RainLayerFrequencyVert[i], BinCurParamBlock->RainLayerFrequencyVert[i], RainFadeAlpha);
			ParamLerp(PostParams.RainLayerRotation[i], BinCurParamBlock->RainLayerRotation[i], RainFadeAlpha);
			ParamLerp(PostParams.RainLayerSpeed[i], BinCurParamBlock->RainLayerSpeed[i], RainFadeAlpha);
		}

		ParamLerp(PostParams.RainWindStrength, BinCurParamBlock->RainWindStrength, RainFadeAlpha);
	}
	else
	{
		ParamLerp(PostParams.TonemapStrengthMin, BinPrevParamBlock->TonemapStrengthMin, BinCurParamBlock->TonemapStrengthMin, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapStrengthMax, BinPrevParamBlock->TonemapStrengthMax, BinCurParamBlock->TonemapStrengthMax, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapScale, BinPrevParamBlock->TonemapScale, BinCurParamBlock->TonemapScale, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapBloomStrengthMin, BinPrevParamBlock->TonemapBloomStrengthMin, BinCurParamBlock->TonemapBloomStrengthMin, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapBloomStrengthMax, BinPrevParamBlock->TonemapBloomStrengthMax, BinCurParamBlock->TonemapBloomStrengthMax, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapBloomScale, BinPrevParamBlock->TonemapBloomScale, BinCurParamBlock->TonemapBloomScale, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapHistogramLow, BinPrevParamBlock->TonemapHistogramLow, BinCurParamBlock->TonemapHistogramLow, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TonemapHistogramHigh, BinPrevParamBlock->TonemapHistogramHigh, BinCurParamBlock->TonemapHistogramHigh, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.GodRayWeight, BinPrevParamBlock->GodRayWeight, BinCurParamBlock->GodRayWeight, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.GodRayDecay, BinPrevParamBlock->GodRayDecay, BinCurParamBlock->GodRayDecay, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.GodRayStrength, BinPrevParamBlock->GodRayStrength, BinCurParamBlock->GodRayStrength, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAORadius, BinPrevParamBlock->TSSAORadius, BinCurParamBlock->TSSAORadius, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOIntensityMul, BinPrevParamBlock->TSSAOIntensityMul, BinCurParamBlock->TSSAOIntensityMul, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOIntensityPow, BinPrevParamBlock->TSSAOIntensityPow, BinCurParamBlock->TSSAOIntensityPow, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOOutputStrength, BinPrevParamBlock->TSSAOOutputStrength, BinCurParamBlock->TSSAOOutputStrength, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.TSSAOPostBlurStrength, BinPrevParamBlock->TSSAOPostBlurStrength, BinCurParamBlock->TSSAOPostBlurStrength, IntervalBlendAlpha, WeatherFadeAlpha);
		PostParams.bDepthOfField = BinCurParamBlock->Flags & ml::bin::DrEnvPostParamBlockFlag_DepthOfField;
		PostParams.bDepthOfFieldHighQuality = BinCurParamBlock->Flags & ml::bin::DrEnvPostParamBlockFlag_DepthOfFieldHighQuality;
		PostParams.bDepthOfFieldAutoFocus = BinCurParamBlock->Flags & ml::bin::DrEnvPostParamBlockFlag_DepthOfFieldAutoFocus;
		ParamLerp(PostParams.DepthOfFieldPixelRatio, BinPrevParamBlock->DepthOfFieldPixelRatio, BinCurParamBlock->DepthOfFieldPixelRatio, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldDistance, BinPrevParamBlock->DepthOfFieldDistance, BinCurParamBlock->DepthOfFieldDistance, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldRange, BinPrevParamBlock->DepthOfFieldRange, BinCurParamBlock->DepthOfFieldRange, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldStrength, BinPrevParamBlock->DepthOfFieldStrength, BinCurParamBlock->DepthOfFieldStrength, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldAperture, BinPrevParamBlock->DepthOfFieldAperture, BinCurParamBlock->DepthOfFieldAperture, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldBlend, BinPrevParamBlock->DepthOfFieldBlend, BinCurParamBlock->DepthOfFieldBlend, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldScaleLevel, BinPrevParamBlock->DepthOfFieldScaleLevel, BinCurParamBlock->DepthOfFieldScaleLevel, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldFocusIndex, BinPrevParamBlock->DepthOfFieldFocusIndex, BinCurParamBlock->DepthOfFieldFocusIndex, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldFocusRatio, BinPrevParamBlock->DepthOfFieldFocusRatio, BinCurParamBlock->DepthOfFieldFocusRatio, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.DepthOfFieldFocusMin, BinPrevParamBlock->DepthOfFieldFocusMin, BinCurParamBlock->DepthOfFieldFocusMin, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendNear, BinPrevParamBlock->ColorFilterDepthBlendNear, BinCurParamBlock->ColorFilterDepthBlendNear, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendFar, BinPrevParamBlock->ColorFilterDepthBlendFar, BinCurParamBlock->ColorFilterDepthBlendFar, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendFalloff, BinPrevParamBlock->ColorFilterDepthBlendFalloff, BinCurParamBlock->ColorFilterDepthBlendFalloff, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.ColorFilterDepthBlendStrength, BinPrevParamBlock->ColorFilterDepthBlendStrength, BinCurParamBlock->ColorFilterDepthBlendStrength, IntervalBlendAlpha, WeatherFadeAlpha);
		ParamLerp(PostParams.ShadowMapAngle, BinPrevParamBlock->ShadowMapAngle, BinCurParamBlock->ShadowMapAngle, IntervalBlendAlpha, WeatherFadeAlpha);

		for (uint32 i = 0; i < 3; ++i)
		{
			ParamLerp(PostParams.ShadowMapTileSize[i], BinPrevParamBlock->ShadowMapTileSize[i], BinCurParamBlock->ShadowMapTileSize[i], IntervalBlendAlpha, WeatherFadeAlpha);
			ParamLerp(PostParams.ShadowMapDepthBias[i], BinPrevParamBlock->ShadowMapDepthBias[i], BinCurParamBlock->ShadowMapDepthBias[i], IntervalBlendAlpha, WeatherFadeAlpha);
		}

		ParamLerp(PostParams.RainStrengthMax, BinPrevParamBlock->RainStrengthMax, BinCurParamBlock->RainStrengthMax, IntervalBlendAlpha, RainFadeAlpha);
		ParamLerp(PostParams.RainDarkness, BinPrevParamBlock->RainDarkness, BinCurParamBlock->RainDarkness, IntervalBlendAlpha, RainFadeAlpha);
		ParamLerp(PostParams.RainSpeed, BinPrevParamBlock->RainSpeed, BinCurParamBlock->RainSpeed, IntervalBlendAlpha, RainFadeAlpha);
		ParamLerp(PostParams.RainPitch, BinPrevParamBlock->RainPitch, BinCurParamBlock->RainPitch, IntervalBlendAlpha, RainFadeAlpha);
		ParamLerp(PostParams.RainYaw, BinPrevParamBlock->RainYaw, BinCurParamBlock->RainYaw, IntervalBlendAlpha, RainFadeAlpha);

		for (uint32 i = 0; i < 3; ++i)
		{
			ParamLerp(PostParams.RainLayerColor[i].R, BinPrevParamBlock->RainLayerColor[i].x, BinCurParamBlock->RainLayerColor[i].x, IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerColor[i].G, BinPrevParamBlock->RainLayerColor[i].y, BinCurParamBlock->RainLayerColor[i].y, IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerColor[i].B, BinPrevParamBlock->RainLayerColor[i].z, BinCurParamBlock->RainLayerColor[i].z, IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerColor[i].A, BinPrevParamBlock->RainLayerColor[i].w, BinCurParamBlock->RainLayerColor[i].w, IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerRange[i], BinPrevParamBlock->RainLayerRange[i], BinCurParamBlock->RainLayerRange[i], IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerFrequencyHor[i], BinPrevParamBlock->RainLayerFrequencyHor[i], BinCurParamBlock->RainLayerFrequencyHor[i], IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerFrequencyVert[i], BinPrevParamBlock->RainLayerFrequencyVert[i], BinCurParamBlock->RainLayerFrequencyVert[i], IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerRotation[i], BinPrevParamBlock->RainLayerRotation[i], BinCurParamBlock->RainLayerRotation[i], IntervalBlendAlpha, RainFadeAlpha);
			ParamLerp(PostParams.RainLayerSpeed[i], BinPrevParamBlock->RainLayerSpeed[i], BinCurParamBlock->RainLayerSpeed[i], IntervalBlendAlpha, RainFadeAlpha);
		}

		ParamLerp(PostParams.RainWindStrength, BinPrevParamBlock->RainWindStrength, BinCurParamBlock->RainWindStrength, IntervalBlendAlpha, RainFadeAlpha);
	}

	if (PostParamsOverride.bOverrideTonemapStrength)
	{
		PostParamsOverride.bOverrideTonemapStrength = false;

		PostParams.bFixedTonemapStrength = true;
		PostParams.FixedTonemapStrength = PostParamsOverride.TonemapStrength;
	}
	else
	{
		PostParams.bFixedTonemapStrength = false;
		PostParams.FixedTonemapStrength = 1.0f;
	}

	if (PostParamsOverride.bOverrideTonemap)
	{
		PostParamsOverride.bOverrideTonemap = false;

		PostParams.TonemapScale = PostParamsOverride.TonemapScale;
		PostParams.TonemapStrengthMin = PostParamsOverride.TonemapStrengthMin;
		PostParams.TonemapStrengthMax = PostParamsOverride.TonemapStrengthMax;
		PostParams.TonemapFallSpeed = PostParamsOverride.TonemapFallSpeed;
		PostParams.TonemapRiseSpeed = PostParamsOverride.TonemapRiseSpeed;
		PostParams.TonemapBloomScale = PostParamsOverride.TonemapBloomScale;
		PostParams.TonemapBloomStrengthMin = PostParamsOverride.TonemapBloomStrengthMin;
		PostParams.TonemapBloomStrengthMax = PostParamsOverride.TonemapBloomStrengthMax;
		PostParams.TonemapHistogramLow = PostParamsOverride.TonemapHistogramLow;
		PostParams.TonemapHistogramHigh = PostParamsOverride.TonemapHistogramHigh;
	}
	else
	{
		PostParamsOverride.TonemapScale = PostParams.TonemapScale;
		PostParamsOverride.TonemapStrengthMin = PostParams.TonemapStrengthMin;
		PostParamsOverride.TonemapStrengthMax = PostParams.TonemapStrengthMax;
		PostParamsOverride.TonemapFallSpeed = PostParams.TonemapFallSpeed;
		PostParamsOverride.TonemapRiseSpeed = PostParams.TonemapRiseSpeed;
		PostParamsOverride.TonemapBloomScale = PostParams.TonemapBloomScale;
		PostParamsOverride.TonemapBloomStrengthMin = PostParams.TonemapBloomStrengthMin;
		PostParamsOverride.TonemapBloomStrengthMax = PostParams.TonemapBloomStrengthMax;
		PostParamsOverride.TonemapHistogramLow = PostParams.TonemapHistogramLow;
		PostParamsOverride.TonemapHistogramHigh = PostParams.TonemapHistogramHigh;
	}

	if (PostParamsOverride.bOverrideGodRay)
	{
		PostParamsOverride.bOverrideGodRay = false;

		PostParams.GodRayWeight = PostParamsOverride.GodRayWeight;
		PostParams.GodRayDecay = PostParamsOverride.GodRayDecay;
		PostParams.GodRayStrength = PostParamsOverride.GodRayStrength;
	}
	else
	{
		PostParamsOverride.GodRayWeight = PostParams.GodRayWeight;
		PostParamsOverride.GodRayDecay = PostParams.GodRayDecay;
		PostParamsOverride.GodRayStrength = PostParams.GodRayStrength;
	}

	if (PostParamsOverride.bOverrideTSSAO)
	{
		PostParamsOverride.bOverrideTSSAO = false;

		PostParams.TSSAORadius = PostParamsOverride.TSSAORadius;
		PostParams.TSSAOPostBlurStrength = PostParamsOverride.TSSAOPostBlurStrength;
		PostParams.TSSAOIntensityMul = PostParamsOverride.TSSAOIntensityMul;
		PostParams.TSSAOIntensityPow = PostParamsOverride.TSSAOIntensityPow;
		PostParams.TSSAOOutputStrength = PostParamsOverride.TSSAOOutputStrength;
	}
	else
	{
		PostParamsOverride.TSSAORadius = PostParams.TSSAORadius;
		PostParamsOverride.TSSAOPostBlurStrength = PostParams.TSSAOPostBlurStrength;
		PostParamsOverride.TSSAOIntensityMul = PostParams.TSSAOIntensityMul;
		PostParamsOverride.TSSAOIntensityPow = PostParams.TSSAOIntensityPow;
		PostParamsOverride.TSSAOOutputStrength = PostParams.TSSAOOutputStrength;
	}

	if (PostParamsOverride.bOverrideDepthOfField)
	{
		PostParamsOverride.bOverrideDepthOfField = false;

		PostParams.bDepthOfField = PostParamsOverride.bDepthOfField;
		PostParams.bDepthOfFieldHighQuality = PostParamsOverride.bDepthOfFieldHighQuality;
		PostParams.bDepthOfFieldAutoFocus = PostParamsOverride.bDepthOfFieldAutoFocus;
		PostParams.DepthOfFieldScaleLevel = PostParamsOverride.DepthOfFieldScaleLevel;
		PostParams.DepthOfFieldStrength = PostParamsOverride.DepthOfFieldStrength;
		PostParams.DepthOfFieldBlend = PostParamsOverride.DepthOfFieldBlend;
		PostParams.DepthOfFieldDistance = PostParamsOverride.DepthOfFieldDistance;
		PostParams.DepthOfFieldRange = PostParamsOverride.DepthOfFieldRange;
		PostParams.DepthOfFieldPixelRatio = PostParamsOverride.DepthOfFieldPixelRatio;
		PostParams.DepthOfFieldAperture = PostParamsOverride.DepthOfFieldAperture;
		PostParams.DepthOfFieldFocusIndex = PostParamsOverride.DepthOfFieldFocusIndex;
		PostParams.DepthOfFieldFocusRatio = PostParamsOverride.DepthOfFieldFocusRatio;
		PostParams.DepthOfFieldFocusMin = PostParamsOverride.DepthOfFieldFocusMin;
	}
	else
	{
		PostParamsOverride.bDepthOfField = PostParams.bDepthOfField;
		PostParamsOverride.bDepthOfFieldHighQuality = PostParams.bDepthOfFieldHighQuality;
		PostParamsOverride.bDepthOfFieldAutoFocus = PostParams.bDepthOfFieldAutoFocus;
		PostParamsOverride.DepthOfFieldScaleLevel = PostParams.DepthOfFieldScaleLevel;
		PostParamsOverride.DepthOfFieldStrength = PostParams.DepthOfFieldStrength;
		PostParamsOverride.DepthOfFieldBlend = PostParams.DepthOfFieldBlend;
		PostParamsOverride.DepthOfFieldDistance = PostParams.DepthOfFieldDistance;
		PostParamsOverride.DepthOfFieldRange = PostParams.DepthOfFieldRange;
		PostParamsOverride.DepthOfFieldPixelRatio = PostParams.DepthOfFieldPixelRatio;
		PostParamsOverride.DepthOfFieldAperture = PostParams.DepthOfFieldAperture;
		PostParamsOverride.DepthOfFieldFocusIndex = PostParams.DepthOfFieldFocusIndex;
		PostParamsOverride.DepthOfFieldFocusRatio = PostParams.DepthOfFieldFocusRatio;
		PostParamsOverride.DepthOfFieldFocusMin = PostParams.DepthOfFieldFocusMin;
	}

	if (PostParamsOverride.bOverrideColorFilter)
	{
		PostParamsOverride.bOverrideColorFilter = false;

		bool bChanged = (PostParams.ColorFilterIdNear != PostParamsOverride.ColorFilterIdNear)
			or (PostParams.ColorFilterIdFar != PostParamsOverride.ColorFilterIdFar)
			or DrawManager->GetActiveViewIndex() != 0;

		if (PostParamsOverride.ColorFilterIdNear != NO_INDEX)
		{
			PostParams.ColorFilterIdNear = PostParamsOverride.ColorFilterIdNear;
			PostParams.ColorFilterPrevIdNear = PostParamsOverride.ColorFilterIdNear;
			PostParams.ColorFilterIdFar = PostParamsOverride.ColorFilterIdFar;
			PostParams.ColorFilterPrevIdFar = PostParamsOverride.ColorFilterIdFar;
			PostParams.bColorFilterDepthBlend = PostParamsOverride.ColorFilterIdNear != PostParamsOverride.ColorFilterIdFar;
			PostParams.ColorFilterBlendAlpha = 1.0f;
		}

		if (bChanged)
		{
			PostParams.ColorFilterFadeAlpha = 0.0f;
			PostParams.ColorFilterFadeRemaining = PostParamsOverride.ColorFilterFadeDuration;
		}

		if (PostParams.ColorFilterFadeRemaining == 0.0f)
		{
			PostParams.ColorFilterFadeAlpha = 1.0f;
		}
		else
		{
			PostParams.ColorFilterFadeAlpha = mm::Math::Min(DrawManager->GetSpeed() / PostParams.ColorFilterFadeRemaining, 1.0f);
			PostParams.ColorFilterFadeRemaining = mm::Math::Max(PostParams.ColorFilterFadeRemaining - DrawManager->GetSpeed(), 0.0f);
		}

		PostParams.ColorFilterDepthBlendNear = PostParamsOverride.ColorFilterDepthBlendNear;
		PostParams.ColorFilterDepthBlendFar = PostParamsOverride.ColorFilterDepthBlendFar;
		PostParams.ColorFilterDepthBlendFalloff = PostParamsOverride.ColorFilterDepthBlendFalloff;
		PostParams.ColorFilterDepthBlendStrength = PostParamsOverride.ColorFilterDepthBlendStrength;
	}
	else
	{
		PostParamsOverride.ColorFilterDepthBlendNear = PostParams.ColorFilterDepthBlendNear;
		PostParamsOverride.ColorFilterDepthBlendFar = PostParams.ColorFilterDepthBlendFar;
		PostParamsOverride.ColorFilterDepthBlendFalloff = PostParams.ColorFilterDepthBlendFalloff;
		PostParamsOverride.ColorFilterDepthBlendStrength = PostParams.ColorFilterDepthBlendStrength;
	}

	if (PostParamsOverride.bOverrideShadowMap)
	{
		PostParamsOverride.bOverrideShadowMap = false;

		PostParams.ShadowMapAngle = PostParamsOverride.ShadowMapAngle;

		for (uint32 i = 0; i < 3; ++i)
		{
			PostParams.ShadowMapTileSize[i] = PostParamsOverride.ShadowMapTileSize[i];
			PostParams.ShadowMapDepthBias[i] = PostParamsOverride.ShadowMapDepthBias[i];
		}
	}
	else
	{
		PostParamsOverride.ShadowMapAngle = PostParams.ShadowMapAngle;

		for (uint32 i = 0; i < 3; ++i)
		{
			PostParamsOverride.ShadowMapTileSize[i] = PostParams.ShadowMapTileSize[i];
			PostParamsOverride.ShadowMapDepthBias[i] = PostParams.ShadowMapDepthBias[i];
		}
	}

	if (PostParamsOverride.bOverrideRain)
	{
		PostParamsOverride.bOverrideRain = false;

		PostParams.RainStrengthMax = PostParamsOverride.RainStrengthMax;
		PostParams.RainDarkness = PostParamsOverride.RainDarkness;
		PostParams.RainSpeed = PostParamsOverride.RainSpeed;
		PostParams.RainPitch = PostParamsOverride.RainPitch;
		PostParams.RainYaw = PostParamsOverride.RainYaw;

		for (uint32 i = 0; i < 3; ++i)
		{
			PostParams.RainLayerColor[i] = PostParamsOverride.RainLayerColor[i];
			PostParams.RainLayerRange[i] = PostParamsOverride.RainLayerRange[i];
			PostParams.RainLayerFrequencyHor[i] = PostParamsOverride.RainLayerFrequencyHor[i];
			PostParams.RainLayerFrequencyVert[i] = PostParamsOverride.RainLayerFrequencyVert[i];
			PostParams.RainLayerRotation[i] = PostParamsOverride.RainLayerRotation[i];
			PostParams.RainLayerSpeed[i] = PostParamsOverride.RainLayerSpeed[i];
		}

		PostParams.RainWindStrength = PostParamsOverride.RainWindStrength;
	}
	else
	{
		PostParamsOverride.RainStrengthMax = PostParams.RainStrengthMax;
		PostParamsOverride.RainDarkness = PostParams.RainDarkness;
		PostParamsOverride.RainSpeed = PostParams.RainSpeed;
		PostParamsOverride.RainPitch = PostParams.RainPitch;
		PostParamsOverride.RainYaw = PostParams.RainYaw;

		for (uint32 i = 0; i < 3; ++i)
		{
			PostParamsOverride.RainLayerColor[i] = PostParams.RainLayerColor[i];
			PostParamsOverride.RainLayerRange[i] = PostParams.RainLayerRange[i];
			PostParamsOverride.RainLayerFrequencyHor[i] = PostParams.RainLayerFrequencyHor[i];
			PostParamsOverride.RainLayerFrequencyVert[i] = PostParams.RainLayerFrequencyVert[i];
			PostParamsOverride.RainLayerRotation[i] = PostParams.RainLayerRotation[i];
			PostParamsOverride.RainLayerSpeed[i] = PostParams.RainLayerSpeed[i];
		}

		PostParamsOverride.RainWindStrength = PostParams.RainWindStrength;
	}

	if (PostParamsOverride.bOverrideMotionBlur)
	{
		PostParamsOverride.bOverrideMotionBlur = false;

		PostParams.bMotionBlur = PostParamsOverride.bMotionBlur;
	}
	else
	{
		PostParams.bMotionBlur = DrawManager->GetIniManager().GetDefaultPostParams().bMotionBlur;
	}

	if (DrawManager->GetActiveViewIndex() != 0)
	{
		PostParams.ColorFilterFadeAlpha = 1.0f;
		PostParams.ColorFilterPrevIdNear = PostParams.ColorFilterIdNear;
		PostParams.ColorFilterPrevIdFar = PostParams.ColorFilterIdFar;
	}

	if (PostParams.bTonemapReset)
	{
		if (IntervalBlendAlpha == 1.0f)
		{
			PostParams.TonemapStrengthMin = BinCurParamBlock->TonemapStrengthMin;
			PostParams.TonemapStrengthMax = BinCurParamBlock->TonemapStrengthMax;
			PostParams.TonemapScale = BinCurParamBlock->TonemapScale;
			PostParams.TonemapBloomStrengthMin = BinCurParamBlock->TonemapBloomStrengthMin;
			PostParams.TonemapBloomStrengthMax = BinCurParamBlock->TonemapBloomStrengthMax;
			PostParams.TonemapBloomScale = BinCurParamBlock->TonemapBloomScale;
			PostParams.TonemapHistogramLow = BinCurParamBlock->TonemapHistogramLow;
			PostParams.TonemapHistogramHigh = BinCurParamBlock->TonemapHistogramHigh;
		}
		else
		{
			PostParams.TonemapStrengthMin = mm::Math::Lerp(BinPrevParamBlock->TonemapStrengthMin, BinCurParamBlock->TonemapStrengthMin, IntervalBlendAlpha);
			PostParams.TonemapStrengthMax = mm::Math::Lerp(BinPrevParamBlock->TonemapStrengthMax, BinCurParamBlock->TonemapStrengthMax, IntervalBlendAlpha);
			PostParams.TonemapScale = mm::Math::Lerp(BinPrevParamBlock->TonemapScale, BinCurParamBlock->TonemapScale, IntervalBlendAlpha);
			PostParams.TonemapBloomStrengthMin = mm::Math::Lerp(BinPrevParamBlock->TonemapBloomStrengthMin, BinCurParamBlock->TonemapBloomStrengthMin, IntervalBlendAlpha);
			PostParams.TonemapBloomStrengthMax = mm::Math::Lerp(BinPrevParamBlock->TonemapBloomStrengthMax, BinCurParamBlock->TonemapBloomStrengthMax, IntervalBlendAlpha);
			PostParams.TonemapBloomScale = mm::Math::Lerp(BinPrevParamBlock->TonemapBloomScale, BinCurParamBlock->TonemapBloomScale, IntervalBlendAlpha);
			PostParams.TonemapHistogramLow = mm::Math::Lerp(BinPrevParamBlock->TonemapHistogramLow, BinCurParamBlock->TonemapHistogramLow, IntervalBlendAlpha);
			PostParams.TonemapHistogramHigh = mm::Math::Lerp(BinPrevParamBlock->TonemapHistogramHigh, BinCurParamBlock->TonemapHistogramHigh, IntervalBlendAlpha);
		}
	}
}

void ml::DrEnvVolumeManager::UpdateCloudParams(float InIntervalBlendAlpha, const ml::bin::DrEnvPostParamTimeInterval* InBinCurInterval, const ml::bin::DrEnvPostParamTimeInterval* InBinPrevInterval)
{
	ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	const ml::bin::DrEnvPostParamData* BinPostParamData = ActivePack->GetBinPostParamData();
	bool bDataV2 = BinPostParamData->CloudDataVersion == 0x1001;
	uint32 GroupDataSize = bDataV2 ? sizeof(ml::bin::DrEnvCloudGroup_V2) : sizeof(ml::bin::DrEnvCloudGroup_V1);
	uint32 SkyDataSize = bDataV2 ? sizeof(ml::bin::DrEnvCloudSky_V2) : sizeof(ml::bin::DrEnvCloudSky_V1);
	uint32 PlaneDataSize = bDataV2 ? sizeof(ml::bin::DrEnvCloudPlane_V2) : sizeof(ml::bin::DrEnvCloudPlane_V1);

	const ml::bin::DrEnvCloudGroup_V2* BinCurGroup = mm::Mem::OffsetStride<ml::bin::DrEnvCloudGroup_V2>(BinPostParamData, BinPostParamData->CloudGroupsOffset, GroupDataSize, InBinCurInterval->CloudId);
	const ml::bin::DrEnvCloudGroup_V2* BinPrevGroup = mm::Mem::OffsetStride<ml::bin::DrEnvCloudGroup_V2>(BinPostParamData, BinPostParamData->CloudGroupsOffset, GroupDataSize, InBinPrevInterval->CloudId);

	cloud::Manager& CloudManager = DrawManager->GetCloudManager();
	cloud::ObjParams& CloudParams = CloudManager.GetObjManager().GetParams();

	CloudParams.PlaneHeight = BinCurGroup->Height[PostParams.CloudPreset];

	if (InBinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudPlane)
	{
		const ml::bin::DrEnvCloudPlane_V2* BinCurPlane = mm::Mem::OffsetStride<ml::bin::DrEnvCloudPlane_V2>(BinPostParamData, BinPostParamData->CloudPlanesOffset, PlaneDataSize, BinCurGroup->PlaneIndex[PostParams.CloudPreset]);
		const ml::bin::DrEnvCloudPlane_V2* BinPrevPlane = mm::Mem::OffsetStride<ml::bin::DrEnvCloudPlane_V2>(BinPostParamData, BinPostParamData->CloudPlanesOffset, PlaneDataSize, BinPrevGroup->PlaneIndex[PostParams.CloudPreset]);

		if (InIntervalBlendAlpha == 1.0f)
		{
			ParamLerp(CloudParams.Plane.Color1.R, BinCurPlane->Color1.x, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color1.G, BinCurPlane->Color1.y, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color1.B, BinCurPlane->Color1.z, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color2.R, BinCurPlane->Color2.x, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color2.G, BinCurPlane->Color2.y, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color2.B, BinCurPlane->Color2.z, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.SideScrollSpeed, BinCurPlane->SideScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.UpScrollSpeed, BinCurPlane->UpScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Scale, BinCurPlane->Scale, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Roundness, BinCurPlane->Roundness, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Frequency, BinCurPlane->Frequency, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.NoiseFactor, BinCurPlane->NoiseFactor, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.NoiseThreshold, BinCurPlane->NoiseThreshold, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Flatness, BinCurPlane->Flatness, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Roughness, BinCurPlane->Roughness, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Brightness, BinCurPlane->Brightness, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Specular, BinCurPlane->Specular, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.InnerRange, BinCurPlane->InnerRange, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.InnerFrequency, BinCurPlane->InnerFrequency, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerStart, BinCurPlane->LayerStart, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerEnd, BinCurPlane->LayerEnd, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerFrequency, BinCurPlane->LayerFrequency, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerRoundness, BinCurPlane->LayerRoundness, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerRoughness, BinCurPlane->LayerRoughness, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerSideScrollSpeed, BinCurPlane->LayerSideScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerUpScrollSpeed, BinCurPlane->LayerUpScrollSpeed, CloudFadeAlpha);
		}
		else
		{
			ParamLerp(CloudParams.Plane.Color1.R, BinPrevPlane->Color1.x, BinCurPlane->Color1.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color1.G, BinPrevPlane->Color1.y, BinCurPlane->Color1.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color1.B, BinPrevPlane->Color1.z, BinCurPlane->Color1.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color2.R, BinPrevPlane->Color2.x, BinCurPlane->Color2.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color2.G, BinPrevPlane->Color2.y, BinCurPlane->Color2.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Color2.B, BinPrevPlane->Color2.z, BinCurPlane->Color2.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.SideScrollSpeed, BinPrevPlane->SideScrollSpeed, BinCurPlane->SideScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.UpScrollSpeed, BinPrevPlane->UpScrollSpeed, BinCurPlane->UpScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Scale, BinPrevPlane->Scale, BinCurPlane->Scale, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Roundness, BinPrevPlane->Roundness, BinCurPlane->Roundness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Frequency, BinPrevPlane->Frequency, BinCurPlane->Frequency, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.NoiseFactor, BinPrevPlane->NoiseFactor, BinCurPlane->NoiseFactor, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.NoiseThreshold, BinPrevPlane->NoiseThreshold, BinCurPlane->NoiseThreshold, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Flatness, BinPrevPlane->Flatness, BinCurPlane->Flatness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Roughness, BinPrevPlane->Roughness, BinCurPlane->Roughness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Brightness, BinPrevPlane->Brightness, BinCurPlane->Brightness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.Specular, BinPrevPlane->Specular, BinCurPlane->Specular, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.InnerRange, BinPrevPlane->InnerRange, BinCurPlane->InnerRange, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.InnerFrequency, BinPrevPlane->InnerFrequency, BinCurPlane->InnerFrequency, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerStart, BinPrevPlane->LayerStart, BinCurPlane->LayerStart, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerEnd, BinPrevPlane->LayerEnd, BinCurPlane->LayerEnd, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerFrequency, BinPrevPlane->LayerFrequency, BinCurPlane->LayerFrequency, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerRoundness, BinPrevPlane->LayerRoundness, BinCurPlane->LayerRoundness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerRoughness, BinPrevPlane->LayerRoughness, BinCurPlane->LayerRoughness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerSideScrollSpeed, BinPrevPlane->LayerSideScrollSpeed, BinCurPlane->LayerSideScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Plane.LayerUpScrollSpeed, BinPrevPlane->LayerUpScrollSpeed, BinCurPlane->LayerUpScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
		}

		if (bDataV2)
		{
			CloudParams.Plane.ScrollRotation = BinCurPlane->ScrollRotation;
			CloudParams.Plane.HoleRadius = BinCurPlane->HoleRadius;
			CloudParams.Plane.HolePos.X = BinCurPlane->HolePos.x;
			CloudParams.Plane.HolePos.Y = BinCurPlane->HolePos.y;
			CloudParams.Plane.HoleFogColor = BinCurPlane->HoleFogColor;
			CloudParams.Plane.HoleFogDensity = BinCurPlane->HoleFogDensity;
			CloudParams.Plane.HoleFogRange = BinCurPlane->HoleFogRange;
		}
	}

	if (InBinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudPlaneSide)
	{
		const ml::bin::DrEnvCloudPlaneSide* BinCurPlane = mm::Mem::Offset<ml::bin::DrEnvCloudPlaneSide>(BinPostParamData, BinPostParamData->CloudPlanesSideOffset, BinCurGroup->SidePlaneIndex[PostParams.CloudPreset]);
		const ml::bin::DrEnvCloudPlaneSide* BinPrevPlane = mm::Mem::Offset<ml::bin::DrEnvCloudPlaneSide>(BinPostParamData, BinPostParamData->CloudPlanesSideOffset, BinPrevGroup->SidePlaneIndex[PostParams.CloudPreset]);

		if (InIntervalBlendAlpha == 1.0f)
		{
			ParamLerp(CloudParams.PlaneSide.Color1.R, BinCurPlane->Color1.x, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color1.G, BinCurPlane->Color1.y, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color1.B, BinCurPlane->Color1.z, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color2.R, BinCurPlane->Color2.x, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color2.G, BinCurPlane->Color2.y, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color2.B, BinCurPlane->Color2.z, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.SideScrollSpeed, BinCurPlane->SideScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.UpScrollSpeed, BinCurPlane->UpScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Scale, BinCurPlane->Scale, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Roundness, BinCurPlane->Roundness, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Frequency, BinCurPlane->Frequency, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.NoiseFactor, BinCurPlane->NoiseFactor, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.NoiseThreshold, BinCurPlane->NoiseThreshold, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Flatness, BinCurPlane->Flatness, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Roughness, BinCurPlane->Roughness, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Brightness, BinCurPlane->Brightness, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Specular, BinCurPlane->Specular, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.InnerRange, BinCurPlane->InnerRange, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.InnerFrequency, BinCurPlane->InnerFrequency, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerStart, BinCurPlane->LayerStart, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerEnd, BinCurPlane->LayerEnd, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerFrequency, BinCurPlane->LayerFrequency, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerRoundness, BinCurPlane->LayerRoundness, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerRoughness, BinCurPlane->LayerRoughness, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerSideScrollSpeed, BinCurPlane->LayerSideScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerUpScrollSpeed, BinCurPlane->LayerUpScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSideMax, BinCurPlane->Max, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSideMin, BinCurPlane->Min, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSideFadeDistance, BinCurPlane->FadeDistance, CloudFadeAlpha);
		}
		else
		{
			ParamLerp(CloudParams.PlaneSide.Color1.R, BinPrevPlane->Color1.x, BinCurPlane->Color1.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color1.G, BinPrevPlane->Color1.y, BinCurPlane->Color1.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color1.B, BinPrevPlane->Color1.z, BinCurPlane->Color1.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color2.R, BinPrevPlane->Color2.x, BinCurPlane->Color2.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color2.G, BinPrevPlane->Color2.y, BinCurPlane->Color2.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Color2.B, BinPrevPlane->Color2.z, BinCurPlane->Color2.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.SideScrollSpeed, BinPrevPlane->SideScrollSpeed, BinCurPlane->SideScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.UpScrollSpeed, BinPrevPlane->UpScrollSpeed, BinCurPlane->UpScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Scale, BinPrevPlane->Scale, BinCurPlane->Scale, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Roundness, BinPrevPlane->Roundness, BinCurPlane->Roundness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Frequency, BinPrevPlane->Frequency, BinCurPlane->Frequency, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.NoiseFactor, BinPrevPlane->NoiseFactor, BinCurPlane->NoiseFactor, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.NoiseThreshold, BinPrevPlane->NoiseThreshold, BinCurPlane->NoiseThreshold, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Flatness, BinPrevPlane->Flatness, BinCurPlane->Flatness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Roughness, BinPrevPlane->Roughness, BinCurPlane->Roughness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Brightness, BinPrevPlane->Brightness, BinCurPlane->Brightness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.Specular, BinPrevPlane->Specular, BinCurPlane->Specular, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.InnerRange, BinPrevPlane->InnerRange, BinCurPlane->InnerRange, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.InnerFrequency, BinPrevPlane->InnerFrequency, BinCurPlane->InnerFrequency, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerStart, BinPrevPlane->LayerStart, BinCurPlane->LayerStart, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerEnd, BinPrevPlane->LayerEnd, BinCurPlane->LayerEnd, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerFrequency, BinPrevPlane->LayerFrequency, BinCurPlane->LayerFrequency, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerRoundness, BinPrevPlane->LayerRoundness, BinCurPlane->LayerRoundness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerRoughness, BinPrevPlane->LayerRoughness, BinCurPlane->LayerRoughness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerSideScrollSpeed, BinPrevPlane->LayerSideScrollSpeed, BinCurPlane->LayerSideScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSide.LayerUpScrollSpeed, BinPrevPlane->LayerUpScrollSpeed, BinCurPlane->LayerUpScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSideMax, BinPrevPlane->Max, BinCurPlane->Max, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSideMin, BinPrevPlane->Min, BinCurPlane->Min, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.PlaneSideFadeDistance, BinPrevPlane->FadeDistance, BinCurPlane->FadeDistance, InIntervalBlendAlpha, CloudFadeAlpha);
		}

		CloudParams.PlaneSide.ScrollRotation = BinCurPlane->ScrollRotation;
	}

	if (InBinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudSky)
	{
		const ml::bin::DrEnvCloudSky_V2* BinCurSky = mm::Mem::OffsetStride<ml::bin::DrEnvCloudSky_V2>(BinPostParamData, BinPostParamData->CloudSkiesOffset, SkyDataSize, BinCurGroup->SkyIndex[PostParams.CloudPreset]);
		const ml::bin::DrEnvCloudSky_V2* BinPrevSky = mm::Mem::OffsetStride<ml::bin::DrEnvCloudSky_V2>(BinPostParamData, BinPostParamData->CloudSkiesOffset, SkyDataSize, BinPrevGroup->SkyIndex[PostParams.CloudPreset]);

		if (InIntervalBlendAlpha == 1.0f)
		{
			ParamLerp(CloudParams.Sky.Color1.R, BinCurSky->Color1.x, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color1.G, BinCurSky->Color1.y, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color1.B, BinCurSky->Color1.z, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color2.R, BinCurSky->Color2.x, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color2.G, BinCurSky->Color2.y, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color2.B, BinCurSky->Color2.z, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Height, BinCurSky->Height, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Curvature, BinCurSky->Curvature, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailScrollSpeed.X, BinCurSky->DetailScrollSpeed.x, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailScrollSpeed.Y, BinCurSky->DetailScrollSpeed.y, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailScrollSpeed.Z, BinCurSky->DetailScrollSpeed.z, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailNoiseFactor, BinCurSky->DetailNoiseFactor, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailNoiseThreshold, BinCurSky->DetailNoiseThreshold, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailFrequency, BinCurSky->DetailFrequency, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.SideScrollSpeed, BinCurSky->SideScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.UpScrollSpeed, BinCurSky->UpScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Roundness, BinCurSky->Roundness, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Roughness, BinCurSky->Roughness, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.NoiseFactor, BinCurSky->NoiseFactor, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.NoiseThreshold, BinCurSky->NoiseThreshold, CloudFadeAlpha);
		}
		else
		{
			ParamLerp(CloudParams.Sky.Color1.R, BinPrevSky->Color1.x, BinCurSky->Color1.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color1.G, BinPrevSky->Color1.y, BinCurSky->Color1.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color1.B, BinPrevSky->Color1.z, BinCurSky->Color1.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color2.R, BinPrevSky->Color2.x, BinCurSky->Color2.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color2.G, BinPrevSky->Color2.y, BinCurSky->Color2.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Color2.B, BinPrevSky->Color2.z, BinCurSky->Color2.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Height, BinPrevSky->Height, BinCurSky->Height, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Curvature, BinPrevSky->Curvature, BinCurSky->Curvature, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailScrollSpeed.X, BinPrevSky->DetailScrollSpeed.x, BinCurSky->DetailScrollSpeed.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailScrollSpeed.Y, BinPrevSky->DetailScrollSpeed.y, BinCurSky->DetailScrollSpeed.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailScrollSpeed.Z, BinPrevSky->DetailScrollSpeed.z, BinCurSky->DetailScrollSpeed.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailNoiseFactor, BinPrevSky->DetailNoiseFactor, BinCurSky->DetailNoiseFactor, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailNoiseThreshold, BinPrevSky->DetailNoiseThreshold, BinCurSky->DetailNoiseThreshold, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.DetailFrequency, BinPrevSky->DetailFrequency, BinCurSky->DetailFrequency, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.SideScrollSpeed, BinPrevSky->SideScrollSpeed, BinCurSky->SideScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.UpScrollSpeed, BinPrevSky->UpScrollSpeed, BinCurSky->UpScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Roundness, BinPrevSky->Roundness, BinCurSky->Roundness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.Roughness, BinPrevSky->Roughness, BinCurSky->Roughness, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.NoiseFactor, BinPrevSky->NoiseFactor, BinCurSky->NoiseFactor, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Sky.NoiseThreshold, BinPrevSky->NoiseThreshold, BinCurSky->NoiseThreshold, InIntervalBlendAlpha, CloudFadeAlpha);
		}

		if (bDataV2)
		{
			CloudParams.Sky.ScrollRotation = BinCurSky->ScrollRotation;
		}
	}

	if (InBinCurInterval->Flags & ml::bin::DrEnvPostParamTimeIntervalFlag_CloudModel)
	{
		const ml::bin::DrEnvCloudModel* BinCurModel = mm::Mem::Offset<ml::bin::DrEnvCloudModel>(BinPostParamData, BinPostParamData->CloudModelsOffset, BinCurGroup->ModelIndex[PostParams.CloudPreset]);
		const ml::bin::DrEnvCloudModel* BinPrevModel = mm::Mem::Offset<ml::bin::DrEnvCloudModel>(BinPostParamData, BinPostParamData->CloudModelsOffset, BinPrevGroup->ModelIndex[PostParams.CloudPreset]);

		if (InIntervalBlendAlpha == 1.0f)
		{
			ParamLerp(CloudParams.Model.Color1.R, BinCurModel->Color1.x, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color1.G, BinCurModel->Color1.y, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color1.B, BinCurModel->Color1.z, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color2.R, BinCurModel->Color2.x, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color2.G, BinCurModel->Color2.y, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color2.B, BinCurModel->Color2.z, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.SideScrollSpeed, BinCurModel->SideScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.UpScrollSpeed, BinCurModel->UpScrollSpeed, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.HeightFogRange, BinCurModel->HeightFogRange, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.HeightFogDensity, BinCurModel->HeightFogDensity, CloudFadeAlpha);
		}
		else
		{
			ParamLerp(CloudParams.Model.Color1.R, BinPrevModel->Color1.x, BinCurModel->Color1.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color1.G, BinPrevModel->Color1.y, BinCurModel->Color1.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color1.B, BinPrevModel->Color1.z, BinCurModel->Color1.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color2.R, BinPrevModel->Color2.x, BinCurModel->Color2.x, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color2.G, BinPrevModel->Color2.y, BinCurModel->Color2.y, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.Color2.B, BinPrevModel->Color2.z, BinCurModel->Color2.z, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.SideScrollSpeed, BinPrevModel->SideScrollSpeed, BinCurModel->SideScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.UpScrollSpeed, BinPrevModel->UpScrollSpeed, BinCurModel->UpScrollSpeed, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.HeightFogRange, BinPrevModel->HeightFogRange, BinCurModel->HeightFogRange, InIntervalBlendAlpha, CloudFadeAlpha);
			ParamLerp(CloudParams.Model.HeightFogDensity, BinPrevModel->HeightFogDensity, BinCurModel->HeightFogDensity, InIntervalBlendAlpha, CloudFadeAlpha);
		}
	}
}

ml::DrEnvVolumePack* ml::DrEnvVolumeManager::CreateVolumePack(const void* InBinData)
{
	const ml::bin::DrEnvVolumePackData* BinPackData = mm::Cast<ml::bin::DrEnvVolumePackData>(InBinData);

	ml::DrEnvVolumePack* Pack = mm::New<ml::DrEnvVolumePack>(MM_TAG_ALLOC(DrawManager->GetClassMem()), DrawManager, this);

	Pack->Initialize(BinPackData);

	PendingAddPacks_Dbl[ml::DrDblNext].Add(Pack);

	return Pack;
}

float ml::DrEnvVolumeManager::GetDayTime() const
{
	return DayTime;
}

uint32 ml::DrEnvVolumeManager::GetWeather() const
{
	return Weather;
}

void ml::DrEnvVolumeManager::ParamLerp(float& InOutValue, float InIntervalValue, float InFadeAlpha)
{
	InOutValue = mm::Math::Lerp(InOutValue, InIntervalValue, InFadeAlpha);
}

void ml::DrEnvVolumeManager::ParamLerp(float& InOutValue, float InPrevIntervalValue, float InIntervalValue, float InIntervalAlpha, float InFadeAlpha)
{
	InOutValue = mm::Math::Lerp(InOutValue, mm::Math::Lerp(InPrevIntervalValue, InIntervalValue, InIntervalAlpha), InFadeAlpha);
}

void ml::DrEnvVolumeManager::ParamLerp(uint32& InOutValue, uint32 InIntervalValue, float InFadeAlpha)
{
	InOutValue = mm::Math::Lerp(InOutValue, InIntervalValue, InFadeAlpha);
}

void ml::DrEnvVolumeManager::ParamLerp(uint32& InOutValue, uint32 InPrevIntervalValue, uint32 InIntervalValue, float InIntervalAlpha, float InFadeAlpha)
{
	InOutValue = mm::Math::Lerp(InOutValue, mm::Math::Lerp(InPrevIntervalValue, InIntervalValue, InIntervalAlpha), InFadeAlpha);
}

bool ml::DrEnvVolumeManager::Query(ml::DrEnvVolumeQueryResult* OutResult, const mm::Vec3& InPosition, float InRange)
{
	if (not OutResult)
	{
		LastQueryResult = ml::DrEnvVolumeQueryResult();

		OutResult = &LastQueryResult;
	}

	bool bResult = false;

	for (ml::DrEnvVolumePack* Pack : Packs)
	{
		if (not Pack->IsReleaseAll())
		{
			bResult |= Pack->Query(OutResult, InPosition, InRange);
		}
	}

	return bResult;
}

const ml::DrEnvVolumeQueryResult& ml::DrEnvVolumeManager::GetLastQueryResult() const
{
	return LastQueryResult;
}
