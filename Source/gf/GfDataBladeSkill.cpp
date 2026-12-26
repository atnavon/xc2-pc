#include "GfDataBladeSkill.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_Skill_Bl.h"
#include "GfBdat_MSG_btl_enhance_cap.h"
#include "GfBdat_MSG_btl_skill_bl_name.h"

#include "ui/Str.h"

ui::Str GfDataBladeSkill::GetName(uint32 InSkillId)
{
	return ui::Str(btl_skill_bl_name, BTL_Skill_Bl_Name(InSkillId));
}

uint32 GfDataBladeSkill::GetEnhance(uint32 InSkillId, uint32 InLevel)
{
	return BTL_Skill_Bl_Enhance(InSkillId, InLevel - 1);
}

ui::Str GfDataBladeSkill::GetEnhanceCaption(uint32 InSkillId, uint32 InLevel)
{
	uint32 EnhanceId = GetEnhance(InSkillId, InLevel);

	if (not EnhanceId)
	{
		return ui::Str();
	}

	return ui::Str(btl_enhance_cap, BTL_Enhance_Caption(EnhanceId), EnhanceId);
}
