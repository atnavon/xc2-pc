#include "GfPlayComScriptTutorial.h"

#include "GfGameEvent.h"
#include "GfGameScene.h"
#include "GfReqSmallComManager.h"
#include "GfScriptManager.h"
#include "GfSmallComScript.h"

GfPlayComScriptTutorial* GfPlayComScriptTutorial::Create(const char* InScriptName, uint32 InStartId)
{
	return mm::New<GfPlayComScriptTutorial>(MM_TAG_ALLOC(GfMem_Program), InScriptName, InStartId);
}

bool GfPlayComScriptTutorial::IsActive()
{
	return ActiveCount > 0;
}

GfPlayComScriptTutorial::GfPlayComScriptTutorial(const char* InScriptName, uint32 InStartId)
	: GfPlayCom(GfPlayComType_ScriptTutorial, false)
{
	ScriptName = InScriptName;
	StartId = InStartId;

	ActiveCount++;
}

GfPlayComScriptTutorial::~GfPlayComScriptTutorial()
{
	ActiveCount--;
}

void GfPlayComScriptTutorial::Start()
{
	if (not ScriptName.IsEmpty())
	{
		GfGameScene::SetEventPlayerStop(true);
		GfGameEvent::SetAfterEventStartId(StartId);

		CommandHandle = GfSmallComScript::Create(GfScriptSlot_EventAfter, ScriptName, true);
	}
}

void GfPlayComScriptTutorial::End()
{
	GfGameScene::SetEventPlayerStop(false);
}

bool GfPlayComScriptTutorial::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		GfSmallComScript::Create(GfScriptSlot_EventAfter, nullptr, false);

		return true;
	}

	return not GfReqSmallComManager::IsExistCommand(CommandHandle);
}
