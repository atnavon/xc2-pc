#include "GfDataBladeCreate.h"

#include "GfDataManager.h"
#include "GfSaveData.h"

void GfDataBladeCreate::SetAppearType(uint8 InType)
{
	GfDataManager::GetGameData().BladeCreateRareAppearType = InType;
}

uint32 GfDataBladeCreate::GetAppearType()
{
	return GfDataManager::GetGameData().BladeCreateRareAppearType;
}

uint32 GfDataBladeCreate::GetAssureCount()
{
	return GfDataManager::GetGameData().BladeCreateAssureCount;
}

uint32 GfDataBladeCreate::GetAssurePoint()
{
	return GfDataManager::GetGameData().BladeCreateAssurePoint;
}

void GfDataBladeCreate::AddAssureCount()
{
	GfDataManager::GetGameData().BladeCreateAssureCount++;
}

void GfDataBladeCreate::ResetAssureCount()
{
	GfDataManager::GetGameData().BladeCreateAssureCount = 0;
}

void GfDataBladeCreate::AddAssurePoint(uint32 InPoint)
{
	GfGameData& GameData = GfDataManager::GetGameData();

	if ((UINT32_MAX - GameData.BladeCreateAssurePoint) < InPoint)
	{
		GameData.BladeCreateAssurePoint = UINT32_MAX;
	}
	else
	{
		GameData.BladeCreateAssurePoint += InPoint;
	}
}

void GfDataBladeCreate::ResetAssurePoint()
{
	GfDataManager::GetGameData().BladeCreateAssurePoint = 0;
}
