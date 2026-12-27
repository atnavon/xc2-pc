#include "GfAutoTalk.h"

#include "GfAutoTalkManager.h"
#include "GfBdat_FLD_AutoTalk.h"
#include "GfDataMenu.h"
#include "GfDataMob.h"
#include "GfGameManager.h"
#include "GfMenuObjBalloon.h"
#include "GfObjAcc.h"
#include "GfObjSetupMob.h"
#include "GfObjUtil.h"

#include "gmk/Obj.h"
#include "gmk/Util.h"

GfAutoTalk::GfAutoTalk()
{
}

GfAutoTalk::~GfAutoTalk()
{
	Dispose();
}

void GfAutoTalk::Create(const GfAutoTalkParams& InParams)
{
	Dispose();

	Params = InParams;

	MobId = FLD_AutoTalk_MOBID(Params.Id, Params.Sheet);

	if (not MobId)
	{
		Dispose();

		return;
	}

	TextId = FLD_AutoTalk_Text(Params.Id, Params.Sheet);
	OnTime = FLD_AutoTalk_Ontime(Params.Id, Params.Sheet);
	BeforeId = FLD_AutoTalk_BeforeID(Params.Id, Params.Sheet);

	uint16 Range = FLD_AutoTalk_Range(Params.Id, Params.Sheet);
	uint16 ConditionId = FLD_AutoTalk_Condition(Params.Id, Params.Sheet);

	if (BeforeId)
	{
		uint32 RootId = BeforeId;

		while (true)
		{
			uint32 IterBeforeId = FLD_AutoTalk_BeforeID(RootId, Params.Sheet);

			if (not IterBeforeId)
			{
				break;
			}

			RootId = IterBeforeId;
		}

		Range = FLD_AutoTalk_Range(RootId, Params.Sheet);
		ConditionId = FLD_AutoTalk_Condition(RootId, Params.Sheet);
	}

	gmk::Util::InitDistCond(DistCond, Range, Range);
	gmk::Util::InitGameCond(GameCond, ConditionId);

	gmk::AccParams AccParams;

	AccParams.Type = gmk::Type_Mob;
	AccParams.ObjId = MobId;

	Acc.Create(AccParams);
}

void GfAutoTalk::Dispose()
{
	DisposeMenuObj();

	DispTime = 0.0f;
	bDisp = false;

	Acc.Dispose();

	MobId = 0;
	Params = GfAutoTalkParams();
}

void GfAutoTalk::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdateMenuObj();

	if (bDisp and DispTime > 0.0f)
	{
		DispTime -= InDeltaTime;

		if (DispTime <= 0.0f)
		{
			DisposeMenuObj();
		}
	}

	if (Acc.GetObj()->GetGameObjCount() != 0)
	{
		bool bCanDisp = CanDispText();

		if (bDisp != bCanDisp)
		{
			bDisp = bCanDisp;

			if (bCanDisp)
			{
				DispTime = OnTime;

				CreateMenuObj();
			}
			else
			{
				DispTime = 0.0f;

				DisposeMenuObj();
			}
		}
	}
}

bool GfAutoTalk::IsValid() const
{
	return Params.Sheet and Params.TextSheet and Params.Id and Acc.IsValid();
}

bool GfAutoTalk::IsDispEnd() const
{
	return bDisp and DispTime <= 0.0f;
}

void GfAutoTalk::CreateMenuObj()
{
	DisposeMenuObj();

	MenuCallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuBalloonAutoTalkParams OpenParams;

	OpenParams.TextSheet = Params.TextSheet;
	OpenParams.TextId = TextId;
	OpenParams.TalkerObjHandle = Acc.GetObj()->GetGameObjHandle(0);

	if (uint32 MobId = GfObjUtil::GetSetupMob(OpenParams.TalkerObjHandle)->Id)
	{
		OpenParams.TalkerOffset = GfDataMenu::GetMenuOffset(GfDataMob::GetMenuOffsetId(MobId));
	}

	GfMenuObjBalloon::OpenAutoTalk(MenuCallContext, OpenParams);
}

void GfAutoTalk::UpdateMenuObj()
{
	if (MenuCallContext and (MenuCallContext->IsTerm() or not GfGameManager::IsAutoTalkOk()))
	{
		DisposeMenuObj();
	}
}

void GfAutoTalk::DisposeMenuObj()
{
	if (MenuCallContext)
	{
		GfMenuObjBalloon::Close(MenuCallContext, true);

		mm::SafeRelease(MenuCallContext);
	}
}

bool GfAutoTalk::CanDispText() const
{
	if (not GfGameManager::IsAutoTalkOk())
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(GameCond) and not gmk::Util::CheckGameCond(GameCond))
	{
		return false;
	}

	if (not Acc.IsValid())
	{
		return false;
	}

	if (BeforeId)
	{
		if (const GfAutoTalk* BeforeAutoTalk = GfAutoTalkManager::FindAutoTalk(Params.Sheet, BeforeId))
		{
			if (not BeforeAutoTalk->IsDispEnd())
			{
				return false;
			}
		}
	}

	gmk::Obj* GmkObj = Acc.GetObj();

	if (not gmk::Util::CheckDistCond(DistCond, GmkObj->GetPosition()))
	{
		return false;
	}

	if (GmkObj->GetGameObjCount() == 0)
	{
		return false;
	}

	GfObjAcc ObjAcc(GmkObj->GetGameObjHandle(0));

	if (not ObjAcc)
	{
		return false;
	}

	if (not ObjAcc.IsDispAny())
	{
		return false;
	}

	if (ObjAcc.IsMultiBindWaiting())
	{
		return false;
	}

	return true;
}
