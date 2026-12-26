#pragma once

#include "gf.h"

#include "GfQuestCommon.h"
#include "GfSingleton.h"

#include "mm/InlineVector.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

enum GfMenuLocationType : uint8
{
	GfMenuLocationType_Scenario,
	GfMenuLocationType_Objective,
	GfMenuLocationType_Quest,
	GfMenuLocationType_COUNT,
};

struct GfMenuLocationSortedPoint
{
	uint32 LocatorIndex = 0;
	uint32 InstanceIndex = 0;
	float Distance = 0.0f;
};

struct GfMenuLocationGroup
{
	mm::Vector<GfFieldLocator*> Locators;
	uint32 CompassPointCount = 0;
	mm::InlineVector<GfMenuLocationSortedPoint, 128> SortedPoints;
};

struct GfMenuLocationData
{
	mm::Vec3 Position = mm::Vec3::Zero;
	uint32 MapId = 0;
	uint32 IconId = 0;
	uint32 Distance = 0;
	GfQuestHandle QuestHandle;
};

class GfMenuLocation : public GfSingleton<GfMenuLocation>
{
public:
	static void PostUpdate(const fw::UpdateInfo& InUpdateInfo);
	static void Reset();
	static void UpdateGroups();
	static void UpdatePoints(GfMenuLocationType InType);
	static void ClearLocators(GfMenuLocationType InType);
	static void RefreshLocators(GfMenuLocationType InType);
	static void RefreshObjectiveLocators(GfMenuLocationType InType);
	static void RefreshQuestLocators(GfMenuLocationType InType);
	static GfFieldLocator* CreateLocatorFromQuest(GfQuestHandle InQuestHandle, GfQuestTaskType InTaskType, uint32 InTaskId);
	static uint32 GetLocationCount(GfMenuLocationType InType);
	static bool GetLocationData(GfMenuLocationData& OutData, GfMenuLocationType InType, uint32 InIndex, bool bInCurrentZoneOnly);

	GfMenuLocation();
	virtual ~GfMenuLocation() override;

private:
	GfMenuLocationGroup Groups[GfMenuLocationType_COUNT];
};

MM_NAMESPACE_END()
