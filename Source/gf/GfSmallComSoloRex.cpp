#include "GfSmallComSoloRex.h"

#include "GfDataBlade.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComSoloRex::Create(bool bInEnable)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComSoloRex>(MM_TAG_ALLOC(GfMem_Program), bInEnable));
}

GfSmallComSoloRex::GfSmallComSoloRex(bool bInEnable)
	: GfSmallCom(GfSmallComType_SoloRex)
{
	bEnable = bInEnable;
}

bool GfSmallComSoloRex::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (uint32 i = 0; i < GF_BLADE_MAX; ++i)
	{
		uint32 BladeId = GfDataBlade::GetBladeId(i);

		if (not BladeId)
		{
			continue;
		}

		uint32 CreatorDriverId = GfDataBlade::GetCreatorDriverId(BladeId);

		if (not CreatorDriverId
			or CreatorDriverId == GfDriverId_Rex
			or GfDataBlade::IsDummyBlade(BladeId)
			or GfDataBlade::IsActivateMercenaryTeam(BladeId)
			or not GfDataBlade::GetDriverId(BladeId)
			or GfDataBlade::IsReleasedRareBlade(BladeId))
		{
			continue;
		}

		GfDataBlade::SetUnselect(BladeId, bEnable);
	}

	return true;
}
