#include "GfDataBladeArts.h"

#include "GfBdat_BTL_Arts_Bl.h"
#include "GfBdat_BTL_Arts_BlSp.h"
#include "GfBdat_BTL_Buff.h"
#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_MSG_btl_arts_bl_ms.h"
#include "GfBdat_MSG_btl_arts_blsp_ms.h"
#include "GfBdat_MSG_btl_buff_cap.h"
#include "GfBdat_MSG_btl_buff_ms.h"
#include "GfBdat_MSG_btl_enhance_cap.h"

#include "ui/Str.h"

ui::Str GfDataBladeArts::GetName(uint32 InArtsId)
{
	return ui::Str(btl_arts_bl_ms, BTL_Arts_Bl_Name(InArtsId));
}

ui::Str GfDataBladeArts::GetCaption(uint32 InArtsId)
{
	return ui::Str(btl_arts_bl_ms, BTL_Arts_Bl_Caption(InArtsId));
}

ui::Str GfDataBladeArts::GetExName(uint32 InArtsId)
{
	return ui::Str(btl_arts_blsp_ms, BTL_Arts_BlSp_Name(InArtsId));
}

ui::Str GfDataBladeArts::GetExCaption(uint32 InArtsId)
{
	return ui::Str(btl_arts_blsp_ms, BTL_Arts_BlSp_Caption(InArtsId));
}

uint32 GfDataBladeArts::GetEnhance(uint32 InArtsId, uint32 InLevel)
{
	return BTL_Arts_Bl_Enhance(InArtsId, InLevel - 1);
}

ui::Str GfDataBladeArts::GetEnhanceCaption(uint32 InArtsId, uint32 InLevel)
{
	uint32 EnhanceId = GetEnhance(InArtsId, InLevel);

	if (not EnhanceId)
	{
		return ui::Str();
	}

	return ui::Str(btl_enhance_cap, BTL_Enhance_Caption(EnhanceId), EnhanceId);
}

ui::Str GfDataBladeArts::GetSupportName(uint32 InArtsId)
{
	return ui::Str(btl_buff_ms, BTL_Buff_Name(InArtsId));
}

ui::Str GfDataBladeArts::GetSupportCaption(uint32 InArtsId)
{
	return ui::Str(btl_buff_cap, BTL_Buff_Caption(InArtsId));
}
