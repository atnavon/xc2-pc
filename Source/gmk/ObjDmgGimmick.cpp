#include "ObjDmgGimmick.h"

#include "Binary.h"
#include "IObjList.h"
#include "ObjDmgEffect.h"
#include "ObjDmgPhantom.h"
#include "ObjDmgSe.h"
#include "Set.h"
#include "Util.h"

#include "fw/EffectManager.h"
#include "fw/EffectPack.h"

#include "gf/GfBdat_FLD_DMGGimmick.h"
#include "gf/GfFieldManager.h"
#include "gf/GfFieldSound.h"

gmk::ObjDmgGimmick::ObjDmgGimmick()
{
}

gmk::ObjDmgGimmick::~ObjDmgGimmick()
{
	gmk::ObjDmgGimmick::Dispose();
}

void gmk::ObjDmgGimmick::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	SoundId = FLD_DMGGimmick_SE_name(InParams.Id);

	DamageInterval = FLD_DMGGimmick_DMG_interval(InParams.Id);
	PlayerDamageRate = FLD_DMGGimmick_Pc_dmg(InParams.Id);
	EnemyDamageRate = FLD_DMGGimmick_EN_dmg(InParams.Id);

	uint16 PopConditionId = FLD_DMGGimmick_Condition(InParams.Id);
	uint16 DepopConditionId = FLD_DMGGimmick_DEPOP_Condition(InParams.Id);
	uint8 DepopGimmickType = FLD_DMGGimmick_DEPOP_gimmickType(InParams.Id);
	uint16 DepopGimmickId = FLD_DMGGimmick_DEPOP_gimmickID(InParams.Id);
	const char* EffectName = FLD_DMGGimmick_effect_name(InParams.Id);
	float EffectPopRadius = FLD_DMGGimmick_effect_disp_r(InParams.Id);
	float EffectDepopRadius = FLD_DMGGimmick_effect_release_r(InParams.Id);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitGameCond(DepopCondition, DepopConditionId);
	gmk::Util::InitGimmickCond(DepopGimmick, DepopGimmickType, DepopGimmickId);
	gmk::Util::InitDistCond(EffectPopDistance, EffectPopRadius);
	gmk::Util::InitDistCond(EffectDepopDistance, EffectPopRadius + EffectDepopRadius);

	if (fw::EffectPack* EffectPack = GfFieldManager::GetEffectPack())
	{
		if (not mm::String::IsNullOrEmpty(EffectName))
		{
			EffectBinData = fw::EffectManager::Get().SearchBinData(EffectName, EffectPack);
		}
	}

	SoundPack = GfFieldSound::GetMapPack();

	UpdateFunc = &gmk::ObjDmgGimmick::SeqWaitCreateChildren;
}

void gmk::ObjDmgGimmick::Dispose()
{
	EffectBinData = nullptr;
	UpdateFunc = nullptr;

	gmk::Obj::Dispose();
}

void gmk::ObjDmgGimmick::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjDmgGimmick::SeqWaitCreateChildren(float InDeltaTime)
{
	UpdateFunc = &gmk::ObjDmgGimmick::SeqUpdatePopDepop;
}

void gmk::ObjDmgGimmick::SeqUpdatePopDepop(float InDeltaTime)
{
	bool bPrevPop = bPop;
	bool bNewPop = IsPopCondMatched();

	bPop = bNewPop;

	uint32 PhantomCount = GetBinData().PhantomIndexEnd - GetBinData().PhantomIndexStart;

	for (uint32 i = 0; i < PhantomCount; ++i)
	{
		if (gmk::ObjDmgPhantom* PhantomObj = GetPhantomObj(i))
		{
			if (bNewPop != bPrevPop)
			{
				if (bNewPop)
				{
					PhantomObj->CreatePhantom(this);
				}
				else
				{
					PhantomObj->DisposePhantom();
				}
			}
		}
	}

	uint32 EffectCount = GetBinData().EffectIndexEnd - GetBinData().EffectIndexStart;

	for (uint32 i = 0; i < EffectCount; ++i)
	{
		if (gmk::ObjDmgEffect* EffectObj = GetEffectObj(i))
		{
			if (EffectObj->IsEffectCreated())
			{
				if (not bNewPop or not gmk::Util::CheckDistCond(EffectDepopDistance, GetPosition()))
				{
					EffectObj->DisposeEffect(true);
				}
			}
			else if (EffectBinData)
			{
				if (bNewPop and gmk::Util::CheckDistCond(EffectPopDistance, GetPosition()))
				{
					EffectObj->CreateEffect(EffectBinData);
				}
			}
		}
	}

	uint32 SeCount = GetBinData().SeIndexEnd - GetBinData().SeIndexStart;

	for (uint32 i = 0; i < SeCount; ++i)
	{
		if (gmk::ObjDmgSe* SeObj = GetSeObj(i))
		{
			if (bNewPop != bPrevPop)
			{
				if (bNewPop)
				{
					SeObj->CreatePhantom();
				}
				else
				{
					SeObj->DisposePhantom();
				}
			}

			if (SeObj->IsCreated())
			{
				if (not bNewPop or not SeObj->IsPopCondMatched())
				{
					SeObj->DisposeSe(true);
				}
			}
			else
			{
				if (bNewPop and SeObj->IsPopCondMatched())
				{
					SeObj->CreateSe(SoundPack, SoundId);
				}
			}
		}
	}
}

gmk::ObjDmgPhantom* gmk::ObjDmgGimmick::GetPhantomObj(uint32 InIndex) const
{
	if (gmk::IObjList* List = GetSet()->GetList(gmk::Type_DmgPhantom))
	{
		uint32 ObjIndex = GetBinData().PhantomIndexStart + InIndex;

		if (ObjIndex < List->GetObjCount())
		{
			return List->GetObj(ObjIndex)->As<gmk::ObjDmgPhantom>();
		}
	}

	return nullptr;
}

gmk::ObjDmgEffect* gmk::ObjDmgGimmick::GetEffectObj(uint32 InIndex) const
{
	if (gmk::IObjList* List = GetSet()->GetList(gmk::Type_DmgEffect))
	{
		uint32 ObjIndex = GetBinData().EffectIndexStart + InIndex;

		if (ObjIndex < List->GetObjCount())
		{
			return List->GetObj(ObjIndex)->As<gmk::ObjDmgEffect>();
		}
	}

	return nullptr;
}

gmk::ObjDmgSe* gmk::ObjDmgGimmick::GetSeObj(uint32 InIndex) const
{
	if (gmk::IObjList* List = GetSet()->GetList(gmk::Type_DmgSe))
	{
		uint32 ObjIndex = GetBinData().SeIndexStart + InIndex;

		if (ObjIndex < List->GetObjCount())
		{
			return List->GetObj(ObjIndex)->As<gmk::ObjDmgSe>();
		}
	}

	return nullptr;
}

bool gmk::ObjDmgGimmick::IsPopCondMatched() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidGimmickCond(DepopGimmick) and gmk::Util::CheckGimmickCond(DepopGimmick))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(DepopCondition) and gmk::Util::CheckGameCond(DepopCondition))
	{
		return false;
	}

	return true;
}

float gmk::ObjDmgGimmick::GetDamageInterval() const
{
	return DamageInterval;
}

uint8 gmk::ObjDmgGimmick::GetPlayerDamageRate() const
{
	return PlayerDamageRate;
}

uint8 gmk::ObjDmgGimmick::GetEnemyDamageRate() const
{
	return EnemyDamageRate;
}
