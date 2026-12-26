#include "ObjBattleChallengePortal.h"

#include "Manager.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/EffectManager.h"
#include "fw/EffectPack.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfFieldManager.h"
#include "gf/GfFieldSound.h"
#include "gf/GfGameManager.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupNpc.h"
#include "gf/GfObjUtil.h"

bool gmk::ObjBattleChallengePortal::OpenPortal()
{
	gmk::Manager& GmkManager = gmk::Manager::Get();

	for (uint32 i = 0; i < GmkManager.GetSetCount(); ++i)
	{
		if (gmk::IObjList* PortalList = GmkManager.GetSet(i)->GetList(gmk::Type_BattleChallengePortal))
		{
			for (uint32 j = 0; j < PortalList->GetObjCount(); ++j)
			{
				if (gmk::ObjBattleChallengePortal* PortalObj = PortalList->GetObj(j)->As<gmk::ObjBattleChallengePortal>())
				{
					if (PortalObj->GameObjHandle)
					{
						return PortalObj->Open();
					}
				}
			}
		}
	}

	return true;
}

gmk::ObjBattleChallengePortal::ObjBattleChallengePortal()
{
}

gmk::ObjBattleChallengePortal::~ObjBattleChallengePortal()
{
	gmk::ObjBattleChallengePortal::Dispose();
}

void gmk::ObjBattleChallengePortal::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);
	uint32 PopTimeMask = Sheet->GetUInt16Check("TimeRange", InParams.Id);
	float PopRadius = Sheet->GetUInt16Check("Visible_XZ", InParams.Id);
	float PopHeight = Sheet->GetUInt16Check("Visible_Y", InParams.Id);
	float DepopRadius = mm::Math::Max(Sheet->GetUInt16Check("Invisible_XZ", InParams.Id), PopRadius + 1.0f);
	float DepopHeight = mm::Math::Max(Sheet->GetUInt16Check("Invisible_Y", InParams.Id), PopHeight + 1.0f);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius, DepopHeight);

	UpdateFunc = &gmk::ObjBattleChallengePortal::SeqValidateEffect;
}

void gmk::ObjBattleChallengePortal::Dispose()
{
	UpdateFunc = nullptr;

	DisposeGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjBattleChallengePortal::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::ObjBattleChallengePortal::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj(false);
	}
}

void gmk::ObjBattleChallengePortal::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkNpc(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);

	GfObjSetupNpc* GameObjSetup = GfObjUtil::GetSetupNpc(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();

	CreateEffect(0);
}

void gmk::ObjBattleChallengePortal::DisposeGameObj(bool bInFadeOut)
{
	if (not GameObjHandle)
	{
		return;
	}

	if (bInFadeOut)
	{
		gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
	}
	else
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}

	for (uint32 i = 0; i < 2; ++i)
	{
		DisposeEffect(i, bInFadeOut);
	}
}

void gmk::ObjBattleChallengePortal::CreateEffect(uint32 InIndex)
{
	fw::EffectParams EffectParams;

	EffectParams.Matrix = GetMatrix(false);
	EffectParams.Category = fw::EffectCategory_Field;

	EffectHandles[InIndex] = fw::EffectManager::Get().CreateEfb(BinEffects[InIndex], EffectParams);
}

void gmk::ObjBattleChallengePortal::DisposeEffect(uint32 InIndex, bool bInFadeOut)
{
	if (EffectHandles[InIndex])
	{
		if (bInFadeOut)
		{
			fw::EffectManager::Get().FadeOut(EffectHandles[InIndex], 1);
		}
		else
		{
			fw::EffectManager::Get().Kill(EffectHandles[InIndex]);
		}

		EffectHandles[InIndex] = fw::EffectHandle();
	}
}

bool gmk::ObjBattleChallengePortal::Open()
{
	if (UpdateFunc == &gmk::ObjBattleChallengePortal::SeqFinish)
	{
		return true;
	}

	if (UpdateFunc == &gmk::ObjBattleChallengePortal::SeqUpdate)
	{
		UpdateFunc = &gmk::ObjBattleChallengePortal::SeqOpen;
	}

	return false;
}

void gmk::ObjBattleChallengePortal::SeqValidateEffect(float InDeltaTime)
{
	fw::EffectPack* EffectPack = GfFieldManager::GetEffectPack();

	if (not EffectPack)
	{
		return;
	}

	BinEffects[0] = fw::EffectManager::Get().SearchBinData("ex_portal_01", EffectPack);

	if (not BinEffects[0])
	{
		return;
	}

	BinEffects[1] = fw::EffectManager::Get().SearchBinData("ex_portal_02", EffectPack);

	if (not BinEffects[1])
	{
		return;
	}

	UpdateFunc = &gmk::ObjBattleChallengePortal::SeqUpdate;
}

void gmk::ObjBattleChallengePortal::SeqUpdate(float InDeltaTime)
{
	if (CanPopGameObj())
	{
		CreateGameObj();
	}
	else if (CanDepopGameObj())
	{
		DisposeGameObj(true);
	}
}

void gmk::ObjBattleChallengePortal::SeqOpen(float InDeltaTime)
{
	CreateEffect(1);

	uint32 SoundId = 0;

	switch (GfGameManager::GetMapId())
	{
		case GfMapId_Avaritia:
			SoundId = 13;
			break;
		case GfMapId_Invidia:
			SoundId = 16;
			break;
		case GfMapId_LandOfChallenge:
			SoundId = 2;
			break;
	}

	if (SoundId)
	{
		fw::SoundManager::Get().PlaySe(SoundId, GfFieldSound::GetMapPack(), 1.0f, fw::SoundCategory_None);
	}

	WaitRemaining = FLD_wildcardData_valueF4(GfFieldWildcardId_BattleChallengePortalWait);
	UpdateFunc = &gmk::ObjBattleChallengePortal::SeqWait;
}

void gmk::ObjBattleChallengePortal::SeqWait(float InDeltaTime)
{
	WaitRemaining -= InDeltaTime;

	if (WaitRemaining <= 0.0f)
	{
		UpdateFunc = &gmk::ObjBattleChallengePortal::SeqFinish;
	}
}

void gmk::ObjBattleChallengePortal::SeqFinish(float InDeltaTime)
{
}

bool gmk::ObjBattleChallengePortal::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		return false;
	}

	return true;
}

bool gmk::ObjBattleChallengePortal::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (not IsPopCondMatchedExceptDist())
	{
		return true;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, GetPosition()))
	{
		return true;
	}

	return false;
}

bool gmk::ObjBattleChallengePortal::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidTimeCond(PopTime) and not gmk::Util::CheckTimeCond(PopTime))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}
