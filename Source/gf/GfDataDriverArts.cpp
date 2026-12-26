#include "GfDataDriverArts.h"

#include "GfBdat_BTL_Arts_Dr.h"
#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_MSG_btl_arts_dr_cap.h"
#include "GfBdat_MSG_btl_arts_dr_ms.h"
#include "GfBdat_MSG_btl_enhance_cap.h"

#include "bdat/Sheet.h"

#include "btl/Utility.h"

#include "mm/InlineArray.h"

#include "ui/Str.h"

ui::Str GfDataDriverArts::GetName(uint32 InArtsId)
{
	return ui::Str(btl_arts_dr_ms, BTL_Arts_Dr_Name(InArtsId));
}

ui::Str GfDataDriverArts::GetCaption(uint32 InArtsId)
{
	uint32 CaptionId = BTL_Arts_Dr_Caption(InArtsId);

	if (InArtsId == btl::Utility::GetConditionParameter(btl::ConditionType_AnchorShotPowerup)
		and btl::Utility::IsSatisfyCondition(btl::ConditionType_AnchorShotPowerup))
	{
		CaptionId++;
	}

	return ui::Str(btl_arts_dr_cap, CaptionId);
}

GfArtsType GfDataDriverArts::GetArtsType(uint32 InArtsId)
{
	return (GfArtsType)BTL_Arts_Dr_ArtsType(InArtsId);
}

uint32 GfDataDriverArts::GetWeaponTypeId(uint32 InArtsId)
{
	return BTL_Arts_Dr_WpnType(InArtsId);
}

uint32 GfDataDriverArts::GetLevelMax(uint32 InArtsId)
{
	for (uint32 i = 1; i < GF_DRIVER_ARTS_LEVEL_MAX; ++i)
	{
		if (BTL_Arts_Dr_ReleaseLv(InArtsId, i) == 0)
		{
			return i;
		}
	}

	return GF_DRIVER_ARTS_LEVEL_MAX;
}

uint32 GfDataDriverArts::GetReleaseLevel(uint32 InArtsId, uint32 InLevel)
{
	return BTL_Arts_Dr_ReleaseLv(InArtsId, InLevel - 1);
}

uint32 GfDataDriverArts::GetDamage(uint32 InArtsId, uint32 InLevel)
{
	return BTL_Arts_Dr_DmgMgn(InArtsId, InLevel - 1);
}

uint32 GfDataDriverArts::GetRecast(uint32 InArtsId, uint32 InLevel)
{
	return BTL_Arts_Dr_Recast(InArtsId, InLevel - 1);
}

uint32 GfDataDriverArts::GetEnhance(uint32 InArtsId, uint32 InLevel)
{
	return BTL_Arts_Dr_Enhance(InArtsId, InLevel - 1);
}

ui::Str GfDataDriverArts::GetEnhanceCaption(uint32 InArtsId, uint32 InLevel)
{
	uint32 EnhanceId = GetEnhance(InArtsId, InLevel);

	if (not EnhanceId)
	{
		return ui::Str();
	}

	return ui::Str(btl_enhance_cap, BTL_Enhance_Caption(EnhanceId), EnhanceId);
}

uint32 GfDataDriverArts::GetLevelupWeaponPoint(uint32 InArtsId, uint32 InLevel)
{
	switch (InLevel)
	{
		case 0:
		case 1:
			return BTL_Arts_Dr_NeedWP2(InArtsId);
		case 2:
			return BTL_Arts_Dr_NeedWP3(InArtsId);
		case 3:
			return BTL_Arts_Dr_NeedWP4(InArtsId);
		case 4:
			return BTL_Arts_Dr_NeedWP5(InArtsId);
	}

	return 0;
}

bool GfDataDriverArts::GetEnableArts(mm::InlineArray<uint32, GF_WEAPON_TYPE_ARTS_MAX>& OutArtsIds, uint32 InDriverId, uint32 InWeaponTypeId)
{
	for (uint32 i = 0; i < GF_WEAPON_TYPE_ARTS_MAX; ++i)
	{
		OutArtsIds[i] = 0;
	}

	uint32 ArtsCount = 0;

	for (uint32 IterArtsId : BTL_Arts_Dr)
	{
		if (BTL_Arts_Dr_Driver(IterArtsId) == InDriverId
			and BTL_Arts_Dr_WpnType(IterArtsId) == InWeaponTypeId
			and not BTL_Arts_Dr_Normal(IterArtsId))
		{
			OutArtsIds[ArtsCount++] = IterArtsId;

			if (ArtsCount == GF_WEAPON_TYPE_ARTS_MAX)
			{
				break;
			}
		}
	}

	return ArtsCount > 0;
}
