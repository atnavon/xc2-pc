#include "ObjEvent.h"

#include "ActiveList.h"
#include "Util.h"

#include "bdat/Sheet.h"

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

	EventId = Sheet->GetUInt16Check("EventID", InParams.Id);
	IconId = Sheet->GetUInt16Check("Icon", InParams.Id);

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", InParams.Id);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", InParams.Id);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", InParams.Id);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", InParams.Id);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", InParams.Id);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", InParams.Id);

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
