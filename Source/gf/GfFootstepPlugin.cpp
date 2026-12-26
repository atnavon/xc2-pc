#include "GfFootstepPlugin.h"

#include "GfComBehavior.h"
#include "GfComEffectCaster.h"
#include "GfComSound.h"
#include "GfDataObjAcc.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfSoundManager.h"

#include "fw/ParamList.h"

GfFootstepPlugin::GfFootstepPlugin()
{
}

GfFootstepPlugin::~GfFootstepPlugin()
{
}

void GfFootstepPlugin::OnActivate()
{
	bRapidMove = false;
}

bool GfFootstepPlugin::OnSetup(GfComBehavior* InBehaviorComponent)
{
	Params = GfManager::GetParamList(GfParamList_Footstep)->GetParam<GfFootstepParams>(0);

	if (GfComEffectCaster* EffectCasterComponent = InBehaviorComponent->GetObj()->GetEffectCasterComponent())
	{
		EffectCasterComponent->SetAnkleHeight(Params->AnkleHeight / 100.0f);
	}

	if (GfComSound* SoundComponent = InBehaviorComponent->GetObj()->GetSoundComponent())
	{
		SoundComponent->SetVariable(GF_SOUND_VARIABLE_WATER_THRESHOLD, Params->AnkleHeight);
	}

	return true;
}

void GfFootstepPlugin::OnCleanup(GfComBehavior* InBehaviorComponent)
{
}

void GfFootstepPlugin::OnUpdate(GfComBehavior* InBehaviorComponent, const fw::UpdateInfo& InUpdateInfo)
{
	GfMsgObjGetVelocity GetVelocityMsg;

	InBehaviorComponent->GetObj()->ReceiveMessage(GetVelocityMsg);

	bRapidMove = mm::Vec3::LengthXZ(GetVelocityMsg.Velocity) >= (Params->RapidSpeed / 3.6f);

	if (GfComSound* SoundComponent = InBehaviorComponent->GetObj()->GetSoundComponent())
	{
		SoundComponent->SetVariable(GF_SOUND_VARIABLE_MOVE_STATUS, bRapidMove ? 1 : 0);
	}

	if (GfComEffectCaster* EffectCasterComponent = InBehaviorComponent->GetObj()->GetEffectCasterComponent())
	{
		EffectCasterComponent->SetRapidMove(bRapidMove);
	}
}

void GfFootstepPlugin::NotifyStep(GfComBehavior* InBehaviorComponent, const char* InFootName)
{
	if (not bActive)
	{
		return;
	}

	int32 GroundIndex = 0;

	if (mm::String::Equals(InFootName, "left") or mm::String::Equals(InFootName, "left00"))
	{
		GroundIndex = 1;
	}
	else if (mm::String::Equals(InFootName, "right") or mm::String::Equals(InFootName, "right00"))
	{
		GroundIndex = 2;
	}
	else if (mm::String::Equals(InFootName, "left01"))
	{
		GroundIndex = 3;
	}
	else if (mm::String::Equals(InFootName, "right01"))
	{
		GroundIndex = 4;
	}
	else if (mm::String::Equals(InFootName, "left02"))
	{
		GroundIndex = 5;
	}
	else if (mm::String::Equals(InFootName, "right02"))
	{
		GroundIndex = 6;
	}

	PlayEffect(InBehaviorComponent, GroundIndex);
	PlaySound(InBehaviorComponent, GroundIndex);
}

void GfFootstepPlugin::PlayEffect(GfComBehavior* InBehaviorComponent, uint32 InGroundIndex)
{
	if (InBehaviorComponent->GetObj()->GetEffectCasterComponent())
	{
		GfMsgFxFootprint FootprintMsg;

		FootprintMsg.GroundIndex = InGroundIndex;
		FootprintMsg.bRapidMove = bRapidMove;

		InBehaviorComponent->GetObj()->ReceiveMessage(FootprintMsg);
	}
}

void GfFootstepPlugin::PlaySound(GfComBehavior* InBehaviorComponent, uint32 InGroundIndex)
{
	static constexpr const char* SoundTableLeft[] =
	{
		nullptr,
		"fld_footstep_l_NORMAL",
		"fld_footstep_l_NOPON",
		"fld_footstep_l_HUGE",
		"fld_footstep_l_HANA",
		"fld_footstep_l_BENKEI",
		"fld_footstep_l_ANIMAL",
		nullptr,
		nullptr,
		"fld_footstep_l_EN_M",
		"fld_footstep_l_EN_L",
		"fld_footstep_l_EN_MECHA_L",
		"fld_footstep_l_EN_KUGUTSU",
		"fld_footstep_l_EN_YOSHITSUNE",
		"fld_footstep_l_EN_SAKURA",
		"fld_footstep_l_EN_SATAHIKO",
		"fld_footstep_l_EN_DANI",
		"dlc_fld_hanabuster_01_wl",
		"dlc_fld_footstep_l_HIGHHEELS",
		"fld_footstep_l_BL400301",
		"fld_footstep_l_NORMAL",
	};

	static constexpr const char* SoundTableRight[] =
	{
		nullptr,
		"fld_footstep_r_NORMAL",
		"fld_footstep_r_NOPON",
		"fld_footstep_r_HUGE",
		"fld_footstep_r_HANA",
		"fld_footstep_r_BENKEI",
		"fld_footstep_r_ANIMAL",
		nullptr,
		nullptr,
		"fld_footstep_r_EN_M",
		"fld_footstep_r_EN_L",
		"fld_footstep_r_EN_MECHA_L",
		"fld_footstep_r_EN_KUGUTSU",
		"fld_footstep_r_EN_YOSHITSUNE",
		"fld_footstep_r_EN_SAKURA",
		"fld_footstep_r_EN_SATAHIKO",
		"fld_footstep_r_EN_DANI",
		"dlc_fld_hanabuster_01_wr",
		"dlc_fld_footstep_r_HIGHHEELS",
		"fld_footstep_r_BL400301",
		"fld_footstep_l_NORMAL",
	};

	GfDataObjAcc DataAcc(InBehaviorComponent->GetObjHandle());
	GfFootstepType FootstepType = DataAcc.GetFootstepType();

	if (FootstepType == GfFootstepType_Hanabuster)
	{
		if (not GfObjUtil::IsGhost(InBehaviorComponent->GetObjHandle()))
		{
			const char* SoundName = mm::Math::Odd(InGroundIndex) ? SoundTableLeft[FootstepType] : SoundTableRight[FootstepType];

			GfSoundManager::PlaySe(SoundName, GfObjUtil::GetSoundCategory(InBehaviorComponent->GetObjHandle()));
		}
	}
	else
	{
		if (GfComSound* SoundComponent = InBehaviorComponent->GetObj()->GetSoundComponent())
		{
			const char* SoundName = mm::Math::Odd(InGroundIndex) ? SoundTableLeft[FootstepType] : SoundTableRight[FootstepType];

			if (SoundName)
			{
				SoundComponent->Play(SoundName, 1.0f, mm::Vec3::Zero, false);
			}
		}
	}
}
