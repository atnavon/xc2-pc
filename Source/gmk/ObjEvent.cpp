#include "ObjEvent.h"

#include "ActiveList.h"
#include "Util.h"

#include "gf/GfBdat_FLD_EventPop.h"
#include "gf/GfGameManager.h"
#include "gf/GfManager.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfSmallComQuestReach.h"

gmk::ObjEvent::ObjEvent()
{
}

gmk::ObjEvent::~ObjEvent()
{
	gmk::ObjEvent::Dispose();
}

void gmk::ObjEvent::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	EventId = FLD_EventPop_EventID(InParams.Id, Sheet);
	IconId = FLD_EventPop_Icon(InParams.Id, Sheet);

	uint16 PopConditionId = FLD_EventPop_Condition(InParams.Id, Sheet);
	uint16 PopScenarioMin = FLD_EventPop_ScenarioFlagMin(InParams.Id, Sheet);
	uint16 PopScenarioMax = FLD_EventPop_ScenarioFlagMax(InParams.Id, Sheet);
	uint16 PopQuestId = FLD_EventPop_QuestFlag(InParams.Id, Sheet);
	uint8 PopQuestMin = FLD_EventPop_QuestFlagMin(InParams.Id, Sheet);
	uint8 PopQuestMax = FLD_EventPop_QuestFlagMax(InParams.Id, Sheet);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
}

void gmk::ObjEvent::Dispose()
{
	bPop = false;
	bPlay = false;

	DisposePhantom();

	gmk::Obj::Dispose();
}

void gmk::ObjEvent::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bool bNewPop = IsPopCondMatched();

	if (bPop != bNewPop)
	{
		if (bNewPop)
		{
			CreatePhantom();
		}
		else
		{
			DisposePhantom();
		}

		bPop = bNewPop;
	}

	if (bPlay and GfGameManager::IsControlFree())
	{
		bPlay = false;
	}
}

void gmk::ObjEvent::UpdateInActiveList(float InDeltaTime)
{
	if (Phantom.IsEnter() and IsPopCondMatched() and GfGameManager::IsPlayEventOk())
	{
		BeginEvent();
	}
}

void gmk::ObjEvent::BeginEvent()
{
	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	if (not bPlay)
	{
		if (GfPlayFactory::CreateOneEventForGimmick(EventId))
		{
			bPlay = true;

			GfSmallComQuestReach::CreateArrivePlace(Params.Id);
		}
	}
}

void gmk::ObjEvent::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Phantom.Create(this, nullptr, false);

	GmkActiveList<gmk::ObjEvent>::Get().AddObj(this);
}

void gmk::ObjEvent::DisposePhantom()
{
	GmkActiveList<gmk::ObjEvent>::Get().RemoveObj(this);

	Phantom.Dispose();
}

uint32 gmk::ObjEvent::GetIconId() const
{
	return IconId;
}

bool gmk::ObjEvent::IsPopCondMatched() const
{
	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	return true;
}

bool gmk::ObjEvent::IsPop() const
{
	return bPop;
}
