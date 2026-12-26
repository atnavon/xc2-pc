#include "ObjBlade.h"

#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfComBehaviorNpc.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupNpc.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjBlade::ObjBlade()
{
}

gmk::ObjBlade::~ObjBlade()
{
	gmk::ObjBlade::Dispose();
}

void gmk::ObjBlade::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	BladeSize = Sheet->GetUInt8Check("BladeSizeCheck", InParams.Id);
	BattleReaction = (GfBattleReaction)Sheet->GetUInt16Check("BattleReaction", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint32 PopTimeMask = Sheet->GetUInt16Check("TimeRange", InParams.Id);
	float PopRadius = Sheet->GetUInt16Check("Visible_XZ", InParams.Id);
	float PopHeight = Sheet->GetUInt16Check("Visible_Y", InParams.Id);
	float DepopRadius = mm::Math::Max(Sheet->GetUInt16Check("Invisible_XZ", InParams.Id), PopRadius + 1.0f);
	float DepopHeight = mm::Math::Max(Sheet->GetUInt16Check("Invisible_Y", InParams.Id), PopHeight + 1.0f);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius, DepopHeight);
}

void gmk::ObjBlade::Dispose()
{
	DisposeGameObj(false);

	gmk::Obj::Dispose();
}

void gmk::ObjBlade::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (not gmk::Util::IsInterestPosExist())
	{
		return;
	}

	if (CanPopGameObj())
	{
		CreateGameObj();
	}
	else if (CanDepopGameObj())
	{
		DisposeGameObj(true);
	}

	bBladeChange = false;
}

void gmk::ObjBlade::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		DisposeGameObj(false);
	}
}

void gmk::ObjBlade::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjBlade::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
}

bool gmk::ObjBlade::IsValidView() const
{
	if (GameObjHandle)
	{
		if (not GfObjUtil::IsSearchEmptyResource(GameObjHandle))
		{
			if (not gmk::Util::IsValidView(GameObjHandle))
			{
				return false;
			}
		}
	}

	return true;
}

uint32 gmk::ObjBlade::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjBlade::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjBlade::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj(false);

	GameObjHandle = GfObjFactory::CreateGmkBlade(GetSheet(), Params.Id, BladeId);

	gmk::Util::BindGameObj(GameObjHandle, this);

	GfObjAcc GameObjAcc(GameObjHandle);

	if (GfObj* GameObj = GameObjAcc.GetObj())
	{
		if (GfComBehaviorNpc* BehaviorComponent = GameObj->GetBehaviorNpcComponent())
		{
			BehaviorComponent->UpdateBoundGmk(false);
		}
	}

	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	GfObjSetupNpc* GameObjSetup = GfObjUtil::GetSetupNpc(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
}

void gmk::ObjBlade::DisposeGameObj(bool bInFadeOut)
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
}

void gmk::ObjBlade::SetBladeId(uint32 InBladeId)
{
	if (BladeId != InBladeId)
	{
		bBladeChange = true;
	}

	BladeId = InBladeId;
}

bool gmk::ObjBlade::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (not BladeId)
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

	if (gmk::Util::IsBattle() and BattleReaction == GfBattleReaction_Flee)
	{
		return false;
	}

	return true;
}

bool gmk::ObjBlade::CanDepopGameObj() const
{
	if (bBladeChange)
	{
		return true;
	}

	if (not GameObjHandle)
	{
		return false;
	}

	if (not BladeId)
	{
		return true;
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

bool gmk::ObjBlade::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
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

	if (gmk::Util::IsBattle() and BattleReaction == GfBattleReaction_Vanish)
	{
		return false;
	}

	return true;
}

uint32 gmk::ObjBlade::GetBladeId() const
{
	return BladeId;
}

uint8 gmk::ObjBlade::GetBladeSize() const
{
	return BladeSize;
}
