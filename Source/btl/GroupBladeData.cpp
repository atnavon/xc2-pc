#include "GroupBladeData.h"

#include "BattleGlobal.h"
#include "Character.h"
#include "CharacterManager.h"
#include "CharacterParameter.h"
#include "Utility.h"

#include "gf/GfBdat_BTL_Bl_Personality.h"
#include "gf/GfDataObjAcc.h"
#include "gf/GfObjCommon.h"
#include "gf/GfSaveData.h"

btl::GroupBladeData::GroupBladeData()
{
}

btl::GroupBladeData::~GroupBladeData()
{
}

void btl::GroupBladeData::Initialize(uint32 InId, uint32 InDriverId, uint32 InGroupIndex)
{
	bool bPlayer = InGroupIndex < btl::PLAYER_GROUP_MAX;

	Flags.Set(btl::GroupBladeFlag_Player, bPlayer);

	if (bPlayer)
	{
		BladeId = InId;
	}
	else
	{
		GfDataObjAcc EnemyDataAcc(GfObjType_Enemy, InId);

		BladeId = EnemyDataAcc.GetEnemyData()->BladeId;
	}

	GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeId);
	uint32 PersonalityId = BladeDataAcc.GetPersonality();

	if (not PersonalityId)
	{
		PersonalityId = 1;
	}

	KizunaGauge.Initialize(BTL_Bl_Personality_KizunaBase(PersonalityId));

	InitializeCoolTime(0.0f);

	bool bApplyMapRev = true;

	if (btl::Character* Character = btl::CharacterManager::GetCharacter(GfObjHandle(), bPlayer ? btl::CharacterListMode_Player : btl::CharacterListMode_Enemy, btl::CharacterListSkipFlag_None, InId))
	{
		bApplyMapRev = Character->GetParameter()->IsApplyMapRev();
	}

	uint32 KizunaMax = btl::KIZUNA_GAUGE_MAX;

	if (bApplyMapRev)
	{
		if (const btl::MapDriverRevData* MapRevData = btl::BattleGlobal::GetMapDriverRevData(InDriverId))
		{
			KizunaMax = MapRevData->KizunaMax;
		}
	}

	KizunaGauge.SetKizunaMax(KizunaMax);
	KizunaGauge.ResetGauge(InGroupIndex, true);

	Flags.Set(btl::GroupBladeFlag_Active);
}

void btl::GroupBladeData::Finalize()
{
	Flags.Clear(btl::GroupBladeFlag_Active);
}

void btl::GroupBladeData::ResetElapsed()
{
	if (Flags.Test(btl::GroupBladeFlag_Active))
	{
		CoolElapsed = 0.0f;
		KizunaGauge.ResetElapsed();
	}
}

void btl::GroupBladeData::InitializeCoolTime(float InStartRatio)
{
	if (IsPlayer())
	{
		CoolTime = btl::Utility::GetBladeCoolTime(BladeId);
		CoolElapsed = CoolTime * InStartRatio;
	}
	else
	{
		CoolTime = 0.0f;
		CoolElapsed = 0.0f;
	}
}

void btl::GroupBladeData::ProgressCoolTime(float InDeltaTime)
{
	if (CoolElapsed < CoolTime)
	{
		CoolElapsed = mm::Math::Min(CoolElapsed + InDeltaTime, CoolTime);
	}
}

void btl::GroupBladeData::FinishCoolTime()
{
	if (IsActive())
	{
		CoolElapsed = CoolTime;
	}
}

void btl::GroupBladeData::SyncHomuraData(const btl::GroupBladeData& InSource)
{
	KizunaGauge = InSource.KizunaGauge;
	CoolTime = InSource.CoolTime;
	CoolElapsed = InSource.CoolElapsed;
}

void btl::GroupBladeData::SetFightComboOpportunity(bool bInEnable)
{
	Flags.Set(btl::GroupBladeFlag_FightComboOpportunity, bInEnable);
}

void btl::GroupBladeData::SetElementalComboOpportunity(bool bInEnable)
{
	Flags.Set(btl::GroupBladeFlag_ElementalComboOpportunity, bInEnable);
}

btl::KizunaGaugeData& btl::GroupBladeData::GetKizunaGauge()
{
	return KizunaGauge;
}

uint32 btl::GroupBladeData::GetBladeId() const
{
	return BladeId;
}

uint32 btl::GroupBladeData::GetTrustRank() const
{
	return btl::Utility::GetTrustRank(BladeId);
}

bool btl::GroupBladeData::IsActive() const
{
	return Flags.Test(btl::GroupBladeFlag_Active);
}

bool btl::GroupBladeData::IsPlayer() const
{
	return Flags.Test(btl::GroupBladeFlag_Player);
}

bool btl::GroupBladeData::IsCoolTimeEnd() const
{
	return CoolElapsed >= CoolTime;
}

bool btl::GroupBladeData::IsFightComboOpportunity() const
{
	return Flags.Test(btl::GroupBladeFlag_FightComboOpportunity);
}

bool btl::GroupBladeData::IsElementalComboOpportunity() const
{
	return Flags.Test(btl::GroupBladeFlag_ElementalComboOpportunity);
}

float btl::GroupBladeData::GetCoolTimeRatio() const
{
	if (CoolTime <= 0.0f)
	{
		return 1.0f;
	}

	return mm::Math::Sat(CoolElapsed / CoolTime);
}
