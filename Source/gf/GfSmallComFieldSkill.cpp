#include "GfSmallComFieldSkill.h"

#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfQuestUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComFieldSkill::Create(uint32 InFieldSkillId)
{
	if (not InFieldSkillId)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComFieldSkill>(MM_TAG_ALLOC(GfMem_Program), InFieldSkillId, 0));
}

GfSmallComHandle GfSmallComFieldSkill::CreateWithBlade(uint32 InFieldSkillId, uint32 InBladeId)
{
	if (not InFieldSkillId)
	{
		return GfSmallComHandle();
	}

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComFieldSkill>(MM_TAG_ALLOC(GfMem_Program), InFieldSkillId, InBladeId));
}

GfSmallComFieldSkill::GfSmallComFieldSkill(uint32 InFieldSkillId, uint32 InBladeId)
	: GfSmallCom(GfSmallComType_FieldSkill)
{
	FieldSkillId = InFieldSkillId;
	BladeId = InBladeId;
}

bool GfSmallComFieldSkill::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (BladeId)
	{
		GfQuestUtil::IncreaseFieldSkillTask(BladeId, FieldSkillId);
	}
	else
	{
		if (not GfGameManager::IsControlFree())
		{
			return false;
		}

		for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
		{
			GfDataObjAcc DriverAcc(GfObjType_Driver, GfGameParty::GetDriverId(i));

			if (DriverAcc.IsValid())
			{
				for (uint32 j = 0; j < GfDataDriver::GetBladeSlotCount(DriverAcc.GetId()); ++j)
				{
					if (uint32 PartyBladeId = DriverAcc.GetBladeId(j))
					{
						GfQuestUtil::IncreaseFieldSkillTask(PartyBladeId, FieldSkillId);
					}
				}
			}
		}
	}

	return true;
}
