#include "GfFieldGimmickTutorial.h"

#include "GfScriptManager.h"
#include "IGfEvent.h"

#include "fw/ScriptManager.h"

void GfFieldGimmickTutorial::Event_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpStart)
	{
		Dispose();
	}
}

void GfFieldGimmickTutorial::Create(const char* InScriptName, uint32 InId)
{
	This->ScriptName = InScriptName;
	This->Id = InId;

	fw::ScriptManager::Get().LoadScript(GfScriptSlot_GimmickTutorial, InScriptName);

	GfScriptManager::StartScript(GfScriptSlot_GimmickTutorial);
}

void GfFieldGimmickTutorial::Dispose()
{
	This->ScriptName.Clear();
	This->Id = 0;
}

void GfFieldGimmickTutorial::SetTimedOut(bool bInTimedOut)
{
	This->bTimeOut = bInTimedOut;
}

bool GfFieldGimmickTutorial::IsTimeOut()
{
	return This->bTimeOut;
}

bool GfFieldGimmickTutorial::IsEnd()
{
	if (This->bTimeOut)
	{
		return true;
	}

	return GfScriptManager::IsScriptFinish(GfScriptSlot_GimmickTutorial);
}

uint32 GfFieldGimmickTutorial::GetId()
{
	return This->Id;
}

GfFieldGimmickTutorial::GfFieldGimmickTutorial()
{
}

GfFieldGimmickTutorial::~GfFieldGimmickTutorial()
{
	Dispose();
}
