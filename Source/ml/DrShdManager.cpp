#include "DrShdManager.h"

#include "DrManager.h"
#include "DrShdDataManager.h"
#include "DrShdLightManager.h"
#include "DrShdModelManager.h"
#include "DrShdVertexFetchManager.h"

ml::DrShdManager::DrShdManager(ml::DrManager* InDrawManager)
{
	DrawManager = InDrawManager;
	DataManager = mm::New<ml::DrShdDataManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), InDrawManager);
	ModelManager = mm::New<ml::DrShdModelManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()));
	VertexFetchManager = mm::New<ml::DrShdVertexFetchManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), InDrawManager);
	LightManager = mm::New<ml::DrShdLightManager>(MM_TAG_ALLOC(DrawManager->GetSysMem()), InDrawManager);
}

ml::DrShdManager::~DrShdManager()
{
	mm::Delete(DrawManager->GetSysMem(), DataManager);
	mm::Delete(DrawManager->GetSysMem(), ModelManager);
	mm::Delete(DrawManager->GetSysMem(), VertexFetchManager);
	mm::Delete(DrawManager->GetSysMem(), LightManager);
}

void ml::DrShdManager::SetActiveView(uint8 InViewIndex)
{
	LightManager->SetActiveView(InViewIndex);
}

void ml::DrShdManager::UpdateView()
{
	LightManager->UpdateGlobalIBL();
}

void ml::DrShdManager::AddView(uint8 InViewIndex)
{
	LightManager->AddView(InViewIndex);
}

void ml::DrShdManager::RemoveView(uint8 InViewIndex)
{
	LightManager->RemoveView(InViewIndex);
}

ml::DrShdDataManager& ml::DrShdManager::GetDataManager()
{
	return *DataManager;
}

ml::DrShdModelManager& ml::DrShdManager::GetModelManager()
{
	return *ModelManager;
}

ml::DrShdVertexFetchManager& ml::DrShdManager::GetVertexFetchManager()
{
	return *VertexFetchManager;
}

ml::DrShdLightManager& ml::DrShdManager::GetLightManager()
{
	return *LightManager;
}
