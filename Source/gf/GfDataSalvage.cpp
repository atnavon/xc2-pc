#include "GfDataSalvage.h"

#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfGameParty.h"
#include "GfObjCommon.h"
#include "GfSaveData.h"

bool GfDataSalvage::GetSalvageSkillBlades(GfBladeIdList& OutBladeIds)
{
	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		uint32 DriverId = GfGameParty::GetDriverId(i);
		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

		for (uint32 j = 0; j < BladeSlotCount; ++j)
		{
			uint32 BladeId = GfDataDriver::GetBladeId(DriverId, j);

			if (GetSalvageSkillLevel(BladeId))
			{
				OutBladeIds.Add(BladeId);
			}
		}
	}

	return not OutBladeIds.IsEmpty();
}

uint8 GfDataSalvage::GetSalvageSkillLevel(uint32 InBladeId)
{
	uint8 Level = 0;

	if (InBladeId)
	{
		const GfBladeData& BladeData = GfDataBlade::GetBladeData(InBladeId);

		for (uint32 i = 0; i < GF_BLADE_FIELD_SKILL_MAX; ++i)
		{
			const GfBladeSkillData& FieldSkillData = BladeData.FieldSkills[i];

			if (FieldSkillData.Id == GfFieldSkillId_Salvage)
			{
				Level = mm::Math::Max(Level, FieldSkillData.Level);
			}
		}
	}

	return Level;
}
