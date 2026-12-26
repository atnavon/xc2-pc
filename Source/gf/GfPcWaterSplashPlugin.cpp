#include "GfPcWaterSplashPlugin.h"

#include "GfComBehavior.h"
#include "GfComEffectCaster.h"
#include "GfComEnvSensor.h"
#include "GfComProperty.h"
#include "GfComPropertyPc.h"
#include "GfComSound.h"
#include "GfDataObjAcc.h"
#include "GfMessage.h"
#include "GfObj.h"

#include "fw/PadManager.h"

GfPcWaterSplashPlugin::GfPcWaterSplashPlugin()
{
}

GfPcWaterSplashPlugin::~GfPcWaterSplashPlugin()
{
}

void GfPcWaterSplashPlugin::OnActivate()
{
	bSplash = false;
}

void GfPcWaterSplashPlugin::OnDeactivate()
{
	if (bSplash)
	{
		return;
	}

	GfComPropertyPc* PropertyComponent = BehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (not PropertyComponent)
	{
		return;
	}

	GfComEnvSensor* EnvSensorComponent = BehaviorComponent->GetObj()->GetEnvSensorComponent();

	if (not EnvSensorComponent)
	{
		return;
	}

	const GfEnvSensor& EnvSensor = EnvSensorComponent->GetSensor();

	if (const GfEnvWaterInfo* WaterInfo = EnvSensor.GetWaterInfo())
	{
		if (WaterInfo->Height >= PropertyComponent->GetTransform().Position.Y)
		{
			OnEvent(BehaviorComponent);
		}
	}
}

bool GfPcWaterSplashPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = InBehaviorComponent;

	return true;
}

void GfPcWaterSplashPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
	BehaviorComponent = nullptr;
}

void GfPcWaterSplashPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	if (bSplash)
	{
		return;
	}

	GfComPropertyPc* PropertyComponent = BehaviorComponent->GetObj()->GetPropertyPcComponent();

	if (not PropertyComponent)
	{
		return;
	}

	GfComEnvSensor* EnvSensorComponent = BehaviorComponent->GetObj()->GetEnvSensorComponent();

	if (not EnvSensorComponent)
	{
		return;
	}

	const GfEnvSensor& EnvSensor = EnvSensorComponent->GetSensor();

	if (const GfEnvWaterInfo* WaterInfo = EnvSensor.GetWaterInfo())
	{
		float Height = PropertyComponent->GetTransform().Position.Y;
		float PrevHeight = PropertyComponent->GetPrevTransform().Position.Y;

		if (Height < PrevHeight and PrevHeight > WaterInfo->Height and Height <= WaterInfo->Height)
		{
			OnEvent(BehaviorComponent);
		}
	}
}

void GfPcWaterSplashPlugin::OnEvent(GfComBehavior* InBehaviorComponent)
{
	bSplash = true;

	GfComPropertyPc* PropertyComponent = InBehaviorComponent->GetObj()->GetPropertyPcComponent();
	GfComSound* SoundComponent = InBehaviorComponent->GetObj()->GetSoundComponent();
	int32 WaterThresholdVar;

	SoundComponent->GetVariable(GF_SOUND_VARIABLE_WATER_THRESHOLD, WaterThresholdVar);

	float WaterThreshold = WaterThresholdVar / 100.0f;
	float WaterDepth = PropertyComponent->GetWaterDepth();
	float ChestHeight = PropertyComponent->GetChestHeight();
	bool bBig = PropertyComponent->IsBigSplashFallSpeed();

	if (GfComEffectCaster* EffectCasterComponent = InBehaviorComponent->GetObj()->GetEffectCasterComponent())
	{
		GfMsgFxWaterSplash WaterSplashMsg;

		WaterSplashMsg.bBig = bBig;

		EffectCasterComponent->ReceiveMessage(InBehaviorComponent->GetObj(), WaterSplashMsg);
	}

	if (bBig and WaterDepth > WaterThreshold)
	{
		PropertyComponent->PlayVibration(fw::PadVibration_DAMPED_FM_1);
	}

	static constexpr const char* SoundTable[GfFootstepType_COUNT][6] =
	{
		{ },
		{ "fld_splashwater_s_NORMAL", "fld_splashwater_m_NORMAL", "fld_splashwater_l_NORMAL", "fld_splashcloud_s_NORMAL", "fld_splashcloud_m_NORMAL", "fld_splashcloud_l_NORMAL" },
		{ "fld_splashwater_s_NOPON", "fld_splashwater_m_NOPON", "fld_splashwater_l_NOPON", "fld_splashcloud_s_NOPON", "fld_splashcloud_m_NOPON", "fld_splashcloud_l_NOPON" },
		{ "fld_splashwater_s_HUGE", "fld_splashwater_m_HUGE", "fld_splashwater_l_HUGE", "fld_splashcloud_s_HUGE", "fld_splashcloud_m_HUGE", "fld_splashcloud_l_HUGE" },
		{ "fld_splashwater_s_HANA", "fld_splashwater_m_HANA", "fld_splashwater_l_HANA", "fld_splashcloud_s_HANA", "fld_splashcloud_m_HANA", "fld_splashcloud_l_HANA" },
		{ "fld_splashwater_s_BENKEI", "fld_splashwater_m_BENKEI", "fld_splashwater_l_BENKEI", "fld_splashcloud_s_BENKEI", "fld_splashcloud_m_BENKEI", "fld_splashcloud_l_BENKEI" },
		{ "fld_splashwater_s_ANIMAL", "fld_splashwater_m_ANIMAL", "fld_splashwater_l_ANIMAL", "fld_splashcloud_s_ANIMAL", "fld_splashcloud_m_ANIMAL", "fld_splashcloud_l_ANIMAL" },
		{ "fld_splashwater_s_FLY", "fld_splashwater_m_FLY", "fld_splashwater_l_FLY", "fld_splashcloud_s_FLY", "fld_splashcloud_m_FLY", "fld_splashcloud_l_FLY" },
		{ },
		{ },
		{ },
		{ },
		{ },
		{ },
		{ },
		{ },
		{ },
		{ "fld_splashwater_s_HUGE", "fld_splashwater_m_HUGE", "fld_splashwater_l_HUGE", "fld_splashcloud_s_HUGE", "fld_splashcloud_m_HUGE", "fld_splashcloud_l_HUGE" },
		{ "fld_splashwater_s_HIGHHEELS", "fld_splashwater_m_HIGHHEELS", "fld_splashwater_l_HIGHHEELS", "fld_splashcloud_s_HIGHHEELS", "fld_splashcloud_m_HIGHHEELS", "fld_splashcloud_l_HIGHHEELS" },
		{ "fld_splashwater_s_NORMAL", "fld_splashwater_m_NORMAL", "fld_splashwater_l_NORMAL", "fld_splashcloud_s_NORMAL", "fld_splashcloud_m_NORMAL", "fld_splashcloud_l_NORMAL" },
		{ "fld_splashwater_s_NORMAL", "fld_splashwater_m_NORMAL", "fld_splashwater_l_NORMAL", "fld_splashcloud_s_NORMAL", "fld_splashcloud_m_NORMAL", "fld_splashcloud_l_NORMAL" },
	};

	bool bCloud = PropertyComponent->IsCloud();
	uint32 SurfaceType = 0;

	if (WaterDepth <= WaterThreshold)
	{
		SurfaceType = bCloud ? 3 : 0;
	}
	else if (WaterDepth > ChestHeight and bBig)
	{
		SurfaceType = bCloud ? 5 : 2;
	}
	else
	{
		SurfaceType = bCloud ? 4 : 1;
	}

	GfDataObjAcc DataAcc(InBehaviorComponent->GetObjHandle());
	GfFootstepType FootstepType = DataAcc.GetFootstepType();

	if (const char* SoundName = SoundTable[FootstepType][SurfaceType])
	{
		SoundComponent->Play(SoundName, 1.0f, mm::Vec3::Zero, false);
	}
}
