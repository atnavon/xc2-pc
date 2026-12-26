#include "ObjMapJump.h"

#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfGameManager.h"
#include "gf/GfPlayFactory.h"

gmk::ObjMapJump::ObjMapJump()
{
}

gmk::ObjMapJump::~ObjMapJump()
{
	gmk::ObjMapJump::Dispose();
}

void gmk::ObjMapJump::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	MapJumpId = Sheet->GetUInt16Check("MapJumpId", InParams.Id);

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

void gmk::ObjMapJump::Dispose()
{
	DisposePhantom();

	gmk::Obj::Dispose();
}

void gmk::ObjMapJump::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bool bPopCondMatched = IsPopCondMatched();

	if (bActive != bPopCondMatched)
	{
		if (bPopCondMatched)
		{
			CreatePhantom();
		}
		else
		{
			DisposePhantom();
		}

		bActive = bPopCondMatched;
	}

	if (Phantom.IsEnter())
	{
		BeginEvent();
	}
	else
	{
		bEventStarted = false;
	}
}

void gmk::ObjMapJump::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Phantom.Create(this, nullptr, false);
}

void gmk::ObjMapJump::DisposePhantom()
{
	Phantom.Dispose();
}

void gmk::ObjMapJump::BeginEvent()
{
	if (bEventStarted)
	{
		return;
	}

	if (not GfGameManager::IsMapJumpOk())
	{
		return;
	}

	bEventStarted = true;

	GfMapJumpParams MapJumpParams;

	MapJumpParams.MapJumpId = MapJumpId;

	GfPlayFactory::CreateMapJump(MapJumpParams);
}

bool gmk::ObjMapJump::IsPopCondMatched() const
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

bool gmk::ObjMapJump::IsActive() const
{
	return bActive;
}
