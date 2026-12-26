#include "GfPlayComAfterEventScript.h"

#include "GfDataEvent.h"
#include "GfGameEvent.h"
#include "GfGameScene.h"
#include "GfReqSmallComManager.h"
#include "GfScriptManager.h"
#include "GfSmallComScript.h"

GfPlayComAfterEventScript* GfPlayComAfterEventScript::Create(uint32 InEventId)
{
	return mm::New<GfPlayComAfterEventScript>(MM_TAG_ALLOC(GfMem_Program), InEventId);
}

GfPlayComAfterEventScript::GfPlayComAfterEventScript(uint32 InEventId)
	: GfPlayCom(GfPlayComType_AfterEventScript, false)
{
	EventId = InEventId;
}

void GfPlayComAfterEventScript::Start()
{
	uint32 StartId = GfDataEvent::GetEventAfterScriptStartId(EventId);

	if (const char* ScriptName = mm::String::NullIfEmpty(GfDataEvent::GetEventAfterScriptName(EventId)))
	{
		GfGameEvent::SetAfterEventStartId(StartId);

		ScriptCommandHandle = GfSmallComScript::Create(GfScriptSlot_EventAfter, ScriptName, true);
	}
}

void GfPlayComAfterEventScript::End()
{
	GfGameEvent::SetAfterEventStartId(0);
}

bool GfPlayComAfterEventScript::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		GfSmallComScript::Create(GfScriptSlot_EventAfter, nullptr, false);

		return true;
	}

	return not GfReqSmallComManager::IsExistCommand(ScriptCommandHandle);
}
