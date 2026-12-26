#include "GfDataManager.h"

#include "GfDataAoc.h"
#include "GfDataFlags.h"
#include "GfDataStore.h"
#include "GfEventManager.h"
#include "GfFlags.h"
#include "GfQuestListAcc.h"

void GfDataManager::Clear()
{
	uint32 PrevScenarioFlag = GfDataFlags::Get(GfFlag16_Scenario);

	GfDataStore::Clear();
	GfDataFlags::Clear();

	GfEventManager::CallScenarioFlagChange(GfDataFlags::Get(GfFlag16_Scenario), PrevScenarioFlag);
}

void GfDataManager::SetupGame(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData)
{
	GfDataStore::SetData(InSystemData, InGameData, InOptionsData);
}

void GfDataManager::SetupOptions(const GfOptionsData& InOptionsData)
{
	GfDataStore::SetOptionsData(InOptionsData);
}

GfSystemData& GfDataManager::GetSystemData()
{
	return GfDataStore::GetSystemData();
}

GfGameData& GfDataManager::GetGameData()
{
	return GfDataStore::GetGameData();
}

GfOptionsData& GfDataManager::GetOptionsData()
{
	return GfDataStore::GetOptionsData();
}

GfDataManager::GfDataManager()
{
	GfDataFlags::Build();
	GfQuestListAcc::Build();
	GfDataStore::Build();
	GfDataAoc::Build();

	GfEventManager::AddListener(this);
}

GfDataManager::~GfDataManager()
{
	GfEventManager::RemoveListener(this);

	GfDataStore::Destroy();
	GfQuestListAcc::Destroy();
	GfDataFlags::Destroy();
	GfDataAoc::Destroy();
}
