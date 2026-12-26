#include "GfPlayComStartTutorial.h"

#include "GfBdat_MNU_Tutorial.h"
#include "GfMenuManager.h"
#include "GfScriptManager.h"

GfPlayComStartTutorial* GfPlayComStartTutorial::Create(uint32 InTutorialId)
{
	return mm::New<GfPlayComStartTutorial>(MM_TAG_ALLOC(GfMem_Program), InTutorialId);
}

bool GfPlayComStartTutorial::IsDisp()
{
	return DispCount > 0;
}

GfPlayComStartTutorial::GfPlayComStartTutorial(uint32 InTutorialId)
	: GfPlayCom(GfPlayComType_StartTutorial, false)
{
	TutorialId = InTutorialId;
}

GfPlayComStartTutorial::~GfPlayComStartTutorial()
{
}

void GfPlayComStartTutorial::Start()
{
	const char* ScriptName = MNU_Tutorial_script_file(TutorialId);

	GfScriptManager::LoadScript(GfScriptSlot_Menu_First, ScriptName);
	GfScriptManager::StartScript(GfScriptSlot_Menu_First);

	DispCount++;
}

void GfPlayComStartTutorial::End()
{
	--DispCount;
}

bool GfPlayComStartTutorial::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	return GfScriptManager::IsScriptFinish(GfScriptSlot_Menu_First);
}
