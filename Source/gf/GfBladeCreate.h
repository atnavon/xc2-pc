#pragma once

#include "gf.h"

#include "GfSaveData.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfBladeCreate : public mm::NoCopy
{
public:
	explicit GfBladeCreate(uint32 InDriverId, uint32 InCoreCrystalItemId);
	~GfBladeCreate();
	void AddBooster(uint32 InItemId, uint32 InCount);
	void CreateBlade(GfBladeData& OutBladeData);
	void GenCommonBlade(GfBladeData& OutBladeData);
	void GenRareBlade(GfBladeData& OutBladeData, uint32 InBladeId);
	const mm::InlineVector<uint32, 2>& GetMissBladeIds() const;
	bool IsRareBlade() const;

private:
	uint32 DriverId = 0;
	uint32 CoreCrystalItemId = 0;
	uint32 BoosterItemId = 0;
	uint32 BoosterCount = 0;
	GfIdea Idea = GfIdea_Bravery;
	bool bRareBlade = false;
	bool bMissBlade = false;
	mm::InlineVector<uint32, 2> MissBladeIds;
};

MM_NAMESPACE_END()
