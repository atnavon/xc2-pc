#include "GfSmallComScript.h"

#include "GfReqSmallComManager.h"
#include "GfScriptManager.h"
#include "GfUtil.h"

#include "mm/Path.h"

GfSmallComHandle GfSmallComScript::Create(GfScriptSlot InSlot, const char* InName, bool bInWaitComplete)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComScript>(MM_TAG_ALLOC(GfMem_Program), InSlot, InName, bInWaitComplete));
}

GfSmallComScript::GfSmallComScript(GfScriptSlot InSlot, const char* InName, bool bInWaitComplete)
	: GfSmallCom(GfSmallComType_Script)
{
	Slot = InSlot;

	if (InName)
	{
		ScriptName = mm::Path::GetFileNameWithoutExtension(InName);
	}

	bWaitComplete = bInWaitComplete;
}

bool GfSmallComScript::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (ScriptName.IsEmpty())
	{
		GfScriptManager::DestroyScript(Slot);

		return true;
	}

	if (State == GfSmallComScriptState_None)
	{
		GfScriptManager::LoadScript(Slot, ScriptName);

		State = GfSmallComScriptState_Loading;
	}

	if (State == GfSmallComScriptState_Loading)
	{
		if (GfScriptManager::IsScriptLoadError(Slot))
		{
			return true;
		}

		if (not GfScriptManager::IsScriptLoaded(Slot))
		{
			return false;
		}

		if (not GfScriptManager::IsScriptActive(Slot))
		{
			GfScriptManager::StartScript(Slot);
		}

		if (bWaitComplete)
		{
			State = GfSmallComScriptState_Wait;
		}
	}

	if (State == GfSmallComScriptState_Wait)
	{
		return not GfScriptManager::IsScriptActive(Slot);
	}

	return true;
}
