#pragma once

#include "gf.h"

#include "gmk/Set.h"

#include "mm/Function.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfGmkLocatorLevelInfo
{
	const char* Name = nullptr;
	uint16 Priority = 0;
};

struct GfGmkLocatorList
{
	mm::Vector<GfGmkLocator> Locators;
	gmk::Type Type;
};

struct GfGmkLocatorAtlasParams
{
	uint32 MapId = 0;
	uint32 MapAreaId = 0;
	mm::Vec3 BoundsMin = mm::Vec3(MM_LARGE_FLOAT);
	mm::Vec3 BoundsMax = mm::Vec3(-MM_LARGE_FLOAT);
};

class GfGmkLocatorAtlas : public mm::NoCopy
{
public:
	GfGmkLocatorAtlas();
	~GfGmkLocatorAtlas();
	void Create(const GfGmkLocatorAtlasParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void CreateLevelInfos();
	void DisposeLevelInfos();
	void SeqWaitCreateSet(float InDeltaTime);
	void SeqWaitCreateCurMapSet(float InDeltaTime);
	const GfGmkLocatorAtlasParams& GetParams() const;
	bool IsInCurrentZone(const mm::Vec3& InPosition) const;
	bool IsValid() const;
	bool IsValidView() const;
	const mm::Vector<GfGmkLocatorList>& GetLocatorList() const;
	gmk::Set* GetGmkSet() const;
	uint32 GetMapId() const;

private:
	GfGmkLocatorAtlasParams Params;
	mm::Vector<GfGmkLocatorLevelInfo> LevelInfos;
	mm::Vector<GfGmkLocatorList> LocatorLists;
	gmk::Set* ActiveSet = nullptr;
	gmk::Set RemoteSet;
	mm::MemberFunction<void(GfGmkLocatorAtlas::*)(float)> UpdateFunc;
};

MM_NAMESPACE_END()
