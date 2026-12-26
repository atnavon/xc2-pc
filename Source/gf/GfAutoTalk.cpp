#include "GfAutoTalk.h"

#include "GfAutoTalkManager.h"
#include "GfDataMenu.h"
#include "GfDataMob.h"
#include "GfGameManager.h"
#include "GfMenuObjBalloon.h"
#include "GfObjAcc.h"
#include "GfObjSetupMob.h"
#include "GfObjUtil.h"

#include "bdat/Sheet.h"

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

	MobId = Params.Sheet->GetUInt16Check("MOBID", Params.Id);

	if (not MobId)
	{
		Dispose();

		return;
	}

	TextId = Params.Sheet->GetUInt16Check("Text", Params.Id);
	OnTime = Params.Sheet->GetUInt16Check("Ontime", Params.Id);
	BeforeId = Params.Sheet->GetUInt16Check("BeforeID", Params.Id);

	uint16 Range = Params.Sheet->GetUInt16Check("Range", Params.Id);
	uint16 ConditionId = Params.Sheet->GetUInt16Check("Condition", Params.Id);

	if (BeforeId)
	{
		uint32 RootId = BeforeId;

		while (true)
		{
			uint32 IterBeforeId = Params.Sheet->GetUInt16Check("BeforeID", RootId);

			if (not IterBeforeId)
			{
				break;
			}

			RootId = IterBeforeId;
		}

		Range = Params.Sheet->GetUInt16Check("Range", RootId);
		ConditionId = Params.Sheet->GetUInt16Check("Condition", RootId);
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
