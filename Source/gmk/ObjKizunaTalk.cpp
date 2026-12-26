#include "ObjKizunaTalk.h"

#include "Set.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_FLD_wildcardData.h"
#include "gf/GfBdat_MSG_fld_kizunatalktitle.h"
#include "gf/GfDataFlags.h"
#include "gf/GfMenuObjCommonText.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjSetupGimmick.h"
#include "gf/GfObjUtil.h"
#include "gf/GfPlayFactory.h"

gmk::ObjKizunaTalk::ObjKizunaTalk()
{
}

gmk::ObjKizunaTalk::~ObjKizunaTalk()
{
	gmk::ObjKizunaTalk::Dispose();
}

void gmk::ObjKizunaTalk::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	TitleTextId = Sheet->GetUInt16Check("Title", InParams.Id);
	EventId = Sheet->GetUInt16Check("EventID", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("ConditionID", InParams.Id);
	uint16 EventConditionId = Sheet->GetUInt16Check("EVCondition", InParams.Id);
	float PopRadius = FLD_wildcardData_valueF4(GfFieldWildcardId_ActionDistance);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitGameCond(EventCondition, EventConditionId);
	gmk::Util::InitDistCond(PopDistance, PopRadius);
}

void gmk::ObjKizunaTalk::Dispose()
{
	DisposeGameObj();

	gmk::Obj::Dispose();
}

void gmk::ObjKizunaTalk::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (IsPopCondMatchedExceptDist() and gmk::Util::CheckDistCond(PopDistance, GetPosition()))
	{
		if (not GameObjHandle)
		{
			CreateGameObj();
		}
	}
	else
	{
		if (GameObjHandle)
		{
			DisposeGameObj();
		}
	}
}

void gmk::ObjKizunaTalk::OnPlayerAccessed(GfObjHandle InGameObjHandle)
{
	DisposeGameObj();

	if (gmk::Util::IsValidGameCond(EventCondition) and gmk::Util::CheckGameCond(EventCondition))
	{
		GfPlayFactory::CreateOneEvent(EventId);
		GfDataFlags::Set(GfFlag2_Kizuna_Start, Params.Id, 2);
	}
	else
	{
		GfMenuCommonTextKizunaTalkParams MenuParams;

		MenuParams.TitleTextSheet = fld_kizunatalktitle;
		MenuParams.TitleTextId = TitleTextId;
		MenuParams.ConditionId = EventCondition.ConditionId;

		GfPlayFactory::CreateMenuKizunaTalkMessage(MenuParams);
	}
}

void gmk::ObjKizunaTalk::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::ObjKizunaTalk::ApplyDisp()
{
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
}

uint32 gmk::ObjKizunaTalk::GetGameObjCount() const
{
	return 1;
}

GfObjHandle gmk::ObjKizunaTalk::GetGameObjHandle(uint32 InIndex) const
{
	return GameObjHandle;
}

void gmk::ObjKizunaTalk::CreateGameObj()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	DisposeGameObj();

	GameObjHandle = GfObjFactory::CreateGmkCollection(GetSheet(), Params.Id);

	gmk::Util::BindGameObj(GameObjHandle, this);
	gmk::Util::SetGameObjDisp(GameObjHandle, bDisp);
	gmk::Util::SetGameObjAccess(GameObjHandle, true);

	GfObjSetupGimmick* GameObjSetup = GfObjUtil::GetSetupGimmick(GameObjHandle);

	GameObjSetup->Position = GetPosition();
	GameObjSetup->Rotation = GetRotation();

	GfDataFlags::Set(GfFlag2_Kizuna_Start, Params.Id, 1);
}

void gmk::ObjKizunaTalk::DisposeGameObj()
{
	if (GameObjHandle)
	{
		gmk::Util::DestroyGameObj(GameObjHandle);

		GameObjHandle = GfObjHandle();
	}
}

bool gmk::ObjKizunaTalk::IsPopCondMatchedExceptDist() const
{
	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}
