#include "GfDataStore.h"

#include "GfBdat_FLD_maplist.h"
#include "GfDataBlade.h"
#include "GfDataDevelop.h"
#include "GfDataDriver.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataMercenaries.h"
#include "GfDataUtil.h"
#include "GfSaveData.h"
#include "GfSaveDataUtil.h"

#include "bdat/Sheet.h"

void GfDataStore::Clear()
{
	InitSystemData();
	InitGameData();
	InitOptionsData();
}

void GfDataStore::InitSystemData()
{
	This->SystemData.SaveTime.Value = 0;
}

void GfDataStore::InitGameData()
{
	mm::Construct(&This->GameData);

	for (uint32 i = GfZoneId_Avaritia; i <= GfZoneId_ElpisSpiritCave; ++i)
	{
		GfDataDevelop::SetLevel(i, 0);
	}

	GfDataMercenaries::SetLevel(0);

	GfDataUtil::InitializeSaveDataDriverAndBlade();

	for (uint32 IterMapId : FLD_maplist)
	{
		if (IterMapId == GfMapId_Superbia)
		{
			GfDataMap::SetCloudSeaType(IterMapId, GfCloudSeaType_High);
		}
		else
		{
			GfDataMap::SetCloudSeaType(IterMapId, GfCloudSeaType_Low);
		}
	}
}

void GfDataStore::InitOptionsData()
{
	GfSaveDataUtil::InitOptionsData(This->OptionsData);
}

void GfDataStore::SetData(const GfSystemData* InSystemData, const GfGameData* InGameData, const GfOptionsData* InOptionsData)
{
	if (InGameData)
	{
		This->GameData = *InGameData;

		if (GfDataBlade::IsHikariCurrent())
		{
			if (GfDataDriver::GetBladeId(GfDriverId_Rex, NO_INDEX) == GfBladeId_Homura
				and GfDataBlade::IsActivateParty(GfBladeId_Hikari))
			{
				GfDataBlade::SetHikariCurrent(false);
			}
		}
		else
		{
			if (GfDataDriver::GetBladeId(GfDriverId_Rex, NO_INDEX) == GfBladeId_Hikari
				and GfDataBlade::IsActivateParty(GfBladeId_Homura))
			{
				GfDataBlade::SetHikariCurrent(true);
			}
		}

		This->GameData.bEndGameSave = false;
	}

	if (InSystemData)
	{
		This->SystemData = *InSystemData;
	}

	if (InOptionsData)
	{
		This->OptionsData = *InOptionsData;
	}
	else
	{
		GfSaveDataUtil::InitOptionsData(This->OptionsData);
	}
}

void GfDataStore::SetOptionsData(const GfOptionsData& InOptionsData)
{
	This->OptionsData = InOptionsData;
}

GfSystemData& GfDataStore::GetSystemData()
{
	return This->SystemData;
}

GfGameData& GfDataStore::GetGameData()
{
	return This->GameData;
}

GfOptionsData& GfDataStore::GetOptionsData()
{
	return This->OptionsData;
}

GfDataStore::GfDataStore()
{
	Clear();
}

GfDataStore::~GfDataStore()
{
}
