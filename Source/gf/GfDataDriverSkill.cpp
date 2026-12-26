#include "GfDataDriverSkill.h"

#include "GfBdat_BTL_Enhance.h"
#include "GfBdat_BTL_EnhanceEff.h"
#include "GfBdat_BTL_Skill_Dr_Table.h"
#include "GfBdat_BTL_Skill_Dr_Table01.h"
#include "GfBdat_BTL_Skill_Dr_Table02.h"
#include "GfBdat_BTL_Skill_Dr_Table03.h"
#include "GfBdat_BTL_Skill_Dr_Table04.h"
#include "GfBdat_BTL_Skill_Dr_Table05.h"
#include "GfBdat_BTL_Skill_Dr_Table06.h"
#include "GfBdat_BTL_Skill_Dr.h"
#include "GfBdat_MSG_btl_enhance_cap.h"
#include "GfBdat_MSG_btl_skill_dr_name.h"

#include "ui/Str.h"

static constexpr bool GetBdatInfo(const bdat::Sheet*& OutSheet, uint32& OutId, uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound)
{
	switch (InDriverId)
	{
		case GfDriverId_Rex:
			OutSheet = BTL_Skill_Dr_Table01;
			break;
		case GfDriverId_Nia:
			OutSheet = BTL_Skill_Dr_Table02;
			break;
		case GfDriverId_Sieg:
			OutSheet = BTL_Skill_Dr_Table03;
			break;
		case GfDriverId_Tora:
			OutSheet = BTL_Skill_Dr_Table04;
			break;
		case GfDriverId_Vandamme:
			OutSheet = BTL_Skill_Dr_Table05;
			break;
		case GfDriverId_Melef:
			OutSheet = BTL_Skill_Dr_Table06;
			break;
		default:
			return false;
	}

	OutId = mm::Math::Index2D(InLine, InLevel, GF_DRIVER_SKILL_LEVEL_MAX);
	OutId += InRound * GF_DRIVER_SKILL_MAX;

	return true;
}

uint32 GfDataDriverSkill::GetSkillId(uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound)
{
	const bdat::Sheet* TableSheet;
	uint32 TableId;

	if (not GetBdatInfo(TableSheet, TableId, InDriverId, InLine, InLevel, InRound))
	{
		return 0;
	}

	return BTL_Skill_Dr_Table_SkillID(TableId, TableSheet);
}

uint32 GfDataDriverSkill::GetSkillPointCost(uint32 InDriverId, uint32 InLine, uint32 InLevel, uint32 InRound)
{
	const bdat::Sheet* TableSheet;
	uint32 TableId;

	if (not GetBdatInfo(TableSheet, TableId, InDriverId, InLine, InLevel, InRound))
	{
		return 0;
	}

	return BTL_Skill_Dr_Table_NeedSp(TableId, TableSheet);
}

ui::Str GfDataDriverSkill::GetName(uint32 InSkillId)
{
	return ui::Str(btl_skill_dr_name, BTL_Skill_Dr_Name(InSkillId));
}

uint32 GfDataDriverSkill::GetEnhance(uint32 InSkillId)
{
	return BTL_Skill_Dr_Enhance(InSkillId);
}

ui::Str GfDataDriverSkill::GetEnhanceCaption(uint32 InSkillId)
{
	uint32 EnhanceId = GetEnhance(InSkillId);

	if (not EnhanceId)
	{
		return ui::Str();
	}

	return ui::Str(btl_enhance_cap, BTL_Enhance_Caption(EnhanceId), EnhanceId);
}

uint32 GfDataDriverSkill::GetCategory(uint32 InSkillId)
{
	uint32 EnhanceId = GetEnhance(InSkillId);

	if (not EnhanceId)
	{
		return 0;
	}

	uint32 EnhanceEffectId = BTL_Enhance_EnhanceEffect(EnhanceId);

	if (not EnhanceEffectId)
	{
		return 0;
	}

	return BTL_EnhanceEff_Category(EnhanceEffectId);
}
