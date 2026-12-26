#include "ObjFieldLock.h"

#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfGameManager.h"

gmk::ObjFieldLock::ObjFieldLock()
{
}

gmk::ObjFieldLock::~ObjFieldLock()
{
	gmk::ObjFieldLock::Dispose();
}

void gmk::ObjFieldLock::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	LockType = Sheet->GetUInt8Check("rockTYPE", InParams.Id);
	TextId = Sheet->GetUInt16Check("txtID", InParams.Id);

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

void gmk::ObjFieldLock::Dispose()
{
	DisposeCollision();

	gmk::Obj::Dispose();
}

void gmk::ObjFieldLock::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	if (Collision.IsEnter() and Elapsed > 2.0f and GfGameManager::IsFieldLockMessageOk())
	{
		gmk::Util::ReqDrawHelpMessage(TextId);
	}

	Collision.Update();

	if (Collision.IsInside())
	{
		Elapsed = 0.0f;
	}
	else
	{
		Elapsed += InDeltaTime;
	}

	if (IsPopCondMatched())
	{
		if (not Collision.IsValid())
		{
			CreateCollision();
		}
	}
	else
	{
		DisposeCollision();
	}
}

void gmk::ObjFieldLock::CreateCollision()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Collision.Create(this, LockType == 0);
}

void gmk::ObjFieldLock::DisposeCollision()
{
	Collision.Dispose();
}

bool gmk::ObjFieldLock::IsPopCondMatched() const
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
