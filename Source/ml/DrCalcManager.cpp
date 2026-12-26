#include "DrCalcManager.h"

#include "DrCalcClipManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"

ml::DrCalcManager::DrCalcManager(ml::DrManager* InDrawManager, uint8 InViewIndex)
{
	DrawManager = InDrawManager;
	ViewIndex = InViewIndex;
	ViewManager = mm::New<ml::DrCalcViewManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), InDrawManager, ViewIndex);
	ClipManager = mm::New<ml::DrCalcClipManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), InDrawManager, ViewManager);
}

ml::DrCalcManager::~DrCalcManager()
{
	mm::Delete(DrawManager->GetSysMem(), ClipManager);
	mm::Delete(DrawManager->GetSysMem(), ViewManager);
}

void ml::DrCalcManager::BeginUpdateView()
{
	ViewManager->BeginUpdateView();
	ClipManager->BeginUpdateView();
}

void ml::DrCalcManager::EndUpdateView()
{
	ViewManager->EndUpdateView();
}

void ml::DrCalcManager::EndRenderView()
{
	ViewManager->EndRenderView();
}

ml::DrCalcViewManager& ml::DrCalcManager::GetViewManager()
{
	return *ViewManager;
}

ml::DrCalcClipManager& ml::DrCalcManager::GetClipManager()
{
	return *ClipManager;
}
