#include "ObjRoutedMapObj.h"

#include "IObjList.h"
#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/IGfObjListener.h"

gmk::ObjRoutedMapObj::ObjRoutedMapObj()
{
}

gmk::ObjRoutedMapObj::~ObjRoutedMapObj()
{
	gmk::ObjRoutedMapObj::Dispose();
}

void gmk::ObjRoutedMapObj::Create(const gmk::ObjParams& InParams)
{
	gmk::ObjRoute::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	float PopRadius = Sheet->GetUInt16Check("Visible_XZ", InParams.Id);
	float PopHeight = Sheet->GetUInt16Check("Visible_Y", InParams.Id);
	float DepopRadius = mm::Math::Max(Sheet->GetUInt16Check("Invisible_XZ", InParams.Id), PopRadius + 1.0f);
	float DepopHeight = mm::Math::Max(Sheet->GetUInt16Check("Invisible_Y", InParams.Id), PopHeight + 1.0f);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius, DepopHeight);
}

void gmk::ObjRoutedMapObj::Dispose()
{
	DisposeGameObj();

	gmk::ObjRoute::Dispose();
}

void gmk::ObjRoutedMapObj::Update(float InDeltaTime)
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
		DisposeGameObj();
	}
}

void gmk::ObjRoutedMapObj::OnGameObjEvent(GfObjEventType InType, GfObjHandle InGameObjHandle)
{
	gmk::Obj::OnGameObjEvent(InType, InGameObjHandle);

	if (InType == GfObjEventType_DestroyBegin)
	{
		GameObjHandle = GfObjHandle();
	}
}

void gmk::ObjRoutedMapObj::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjRoutedMapObj::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
}

uint32 gmk::ObjRoutedMapObj::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjRoutedMapObj::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

gmk::IObjList* gmk::ObjRoutedMapObj::GetPointList() const
{
	return GetSet()->GetList(gmk::Type_RoutedMapObjPoint);
}

void gmk::ObjRoutedMapObj::SetGimmickPopControl(bool bInPop)
{
	bGimmickPopControl = true;
	bGimmickPop = bInPop;
}

void gmk::ObjRoutedMapObj::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj();

	GameObjHandle = GfObjFactory::CreateGmkMapObj(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();
}

void gmk::ObjRoutedMapObj::DisposeGameObj()
{
	if (GameObjHandle)
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

bool gmk::ObjRoutedMapObj::CanPopGameObj() const
{
	if (GameObjHandle)
	{
		return false;
	}

	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	mm::Vec3 NearestPos;

	if (not GetNearestPos(NearestPos, gmk::Util::GetPlayerPos()))
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(PopDistance, NearestPos))
	{
		return false;
	}

	if (bGimmickPopControl and not bGimmickPop)
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

bool gmk::ObjRoutedMapObj::CanDepopGameObj() const
{
	if (not GameObjHandle)
	{
		return false;
	}

	if (not gmk::Util::IsPlayerExist())
	{
		return false;
	}

	mm::Vec3 NearestPos;

	if (not GetNearestPos(NearestPos, gmk::Util::GetPlayerPos()))
	{
		return false;
	}

	if (not gmk::Util::CheckDistCond(DepopDistance, NearestPos))
	{
		return true;
	}

	if (bGimmickPopControl and not bGimmickPop)
	{
		return true;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return true;
	}

	return false;
}
