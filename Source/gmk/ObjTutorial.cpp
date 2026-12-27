#include "ObjTutorial.h"

#include "ActiveList.h"
#include "Binary.h"
#include "ListTutorial.h"
#include "Util.h"

#include "gf/GfBdat_FLD_Tutorial.h"
#include "gf/GfDataFlags.h"
#include "gf/GfFieldGimmickTutorial.h"
#include "gf/GfFlags.h"
#include "gf/GfGameManager.h"
#include "gf/GfPlayFactory.h"

gmk::ObjTutorial::ObjTutorial()
{
}

gmk::ObjTutorial::~ObjTutorial()
{
	gmk::ObjTutorial::Dispose();
}

void gmk::ObjTutorial::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	uint16 ScenarioMin = FLD_Tutorial_ScenarioFlagMin(InParams.Id);
	uint16 QuestId = FLD_Tutorial_QuestFlag(InParams.Id);
	uint8 QuestMin = FLD_Tutorial_QuestFlagMin(InParams.Id);
	uint8 QuestMax = FLD_Tutorial_QuestFlagMax(InParams.Id);

	if (ScenarioMin != 0)
	{
		gmk::Util::InitScenarioCond(Scenario, ScenarioMin, UINT16_MAX);
	}

	gmk::Util::InitQuestCond(Quest, QuestId, QuestMin, QuestMax);

	SystemFlagIndex = FLD_Tutorial_SysMultiFlag(InParams.Id);
}

void gmk::ObjTutorial::Dispose()
{
	bPlay = false;

	DisposePhantom();

	gmk::Obj::Dispose();
}

void gmk::ObjTutorial::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	bool bCondMatched = IsCondMatched();

	if (Phantom.IsValid())
	{
		if (not bCondMatched or IsStarted())
		{
			DisposePhantom();
		}
	}
	else if (bCondMatched and not IsStarted())
	{
		CreatePhantom();
	}

	if (bPlay and GfFieldGimmickTutorial::IsEnd())
	{
		bPlay = false;
	}
}

void gmk::ObjTutorial::UpdateInActiveList(float InDeltaTime)
{
	if (Phantom.IsEnter() and not IsStarted() and GfGameManager::IsGmkTutorialOk())
	{
		BeginTutorial();
	}
}

void gmk::ObjTutorial::BeginTutorial()
{
	if (bPlay)
	{
		return;
	}

	mm::BaseCast<gmk::ListTutorial>(GetList())->SetStartedOthers(this);

	SetStarted();

	bPlay = true;

	const gmk::bin::ObjTutorial& BinData = GetBinData();

	GfPlayFactory::CreateGimmickTutorial(BinData.ScriptName, BinData.TutorialId);
}

void gmk::ObjTutorial::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Phantom.Create(this, nullptr, false);

	GmkActiveList<gmk::ObjTutorial>::Get().AddObj(this);
}

void gmk::ObjTutorial::DisposePhantom()
{
	GmkActiveList<gmk::ObjTutorial>::Get().RemoveObj(this);

	Phantom.Dispose();
}

void gmk::ObjTutorial::SetStarted()
{
	GfDataFlags::Set(GfFlag1_GmkTutorialStarted_Start, Params.Id, true);
}

bool gmk::ObjTutorial::IsStarted() const
{
	return GfDataFlags::Get(GfFlag1_GmkTutorialStarted_Start, Params.Id);
}

bool gmk::ObjTutorial::IsCondMatched() const
{
	if (gmk::Util::IsValidScenarioCond(Scenario) and not gmk::Util::CheckScenarioCond(Scenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(Quest) and not gmk::Util::CheckQuestCond(Quest))
	{
		return false;
	}

	if (SystemFlagIndex and not GfDataFlags::Get(GfFlag1_Sys_Start, SystemFlagIndex))
	{
		return false;
	}

	return true;
}

uint32 gmk::ObjTutorial::GetTutorialId() const
{
	return GetBinData().TutorialId;
}

const char* gmk::ObjTutorial::GetScriptName() const
{
	return GetBinData().ScriptName;
}
