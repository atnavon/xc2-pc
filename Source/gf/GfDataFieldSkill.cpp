#include "GfDataFieldSkill.h"

#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_FLD_FieldSkillSetting.h"
#include "GfBdat_FLD_JumpGimmick.h"
#include "GfBdat_FLD_MapGimmick.h"
#include "GfBdat_FLD_NpcPop.h"
#include "GfBdat_FLD_TboxPop.h"
#include "GfBdat_FLD_WarpGimmick.h"
#include "GfBdat_MSG_fld_fieldskilltxt.h"
#include "GfDataFlags.h"

#include "bdat/Sheet.h"

#include "gmk/Obj.h"

#include "mm/InlineString.h"

#include "ui/Str.h"

ui::Str GfDataFieldSkill::GetName(uint32 InFieldSkillId)
{
	return ui::Str(fld_fieldskilltxt, FLD_FieldSkillList_Name(InFieldSkillId));
}

ui::Str GfDataFieldSkill::GetCaption(uint32 InFieldSkillId)
{
	return ui::Str(fld_fieldskilltxt, FLD_FieldSkillList_Caption(InFieldSkillId));
}

uint32 GfDataFieldSkill::GetGmkFieldSkillSetting(gmk::Obj* InGmkObj)
{
	const bdat::Sheet* Sheet = InGmkObj->GetSheet();
	uint32 Id = InGmkObj->GetId();

	switch (InGmkObj->GetType())
	{
		case gmk::Type_Npc:
		case gmk::Type_RoutedNpc:
		{
			for (uint32 i = 0; i < FLD_NpcPop_FSID_COUNT; ++i)
			{
				if (uint32 SettingId = FLD_NpcPop_FSID(Id, i, Sheet))
				{
					if (IsSettingAccessed(SettingId) and not IsSettingComplete(SettingId))
					{
						return SettingId;
					}
				}
			}

			break;
		}
		case gmk::Type_TreasureBox:
		{
			uint32 SettingId = FLD_TboxPop_FSID2(Id, Sheet);

			if (not SettingId or IsSettingComplete(SettingId))
			{
				SettingId = FLD_TboxPop_FSID(Id, Sheet);
			}

			return SettingId;
		}
		case gmk::Type_MapGimmick:
		{
			return FLD_MapGimmick_FSID(Id);
		}
		case gmk::Type_Jump:
		{
			return FLD_JumpGimmick_FSID(Id);
		}
		case gmk::Type_Warp:
		{
			return FLD_WarpGimmick_FSID(Id);
		}
	}

	return 0;
}

void GfDataFieldSkill::SetSettingAccessed(uint32 InSettingId)
{
	uint32 FlagIndex = InSettingId - FLD_FieldSkillSetting->GetFirstRowId();

	GfDataFlags::Set(GfFlag2_FieldSkill_Start, FlagIndex, GfDataFlags::Get(GfFlag2_FieldSkill_Start, FlagIndex) | 0x1);
}

void GfDataFieldSkill::SetSettingComplete(uint32 InSettingId)
{
	uint32 FlagIndex = InSettingId - FLD_FieldSkillSetting->GetFirstRowId();

	GfDataFlags::Set(GfFlag2_FieldSkill_Start, FlagIndex, GfDataFlags::Get(GfFlag2_FieldSkill_Start, FlagIndex) | 0x2);
}

bool GfDataFieldSkill::IsSettingAccessed(uint32 InSettingId)
{
	uint32 FlagIndex = InSettingId - FLD_FieldSkillSetting->GetFirstRowId();

	return GfDataFlags::Get(GfFlag2_FieldSkill_Start, FlagIndex) & 0x1;
}

bool GfDataFieldSkill::IsSettingComplete(uint32 InSettingId)
{
	uint32 FlagIndex = InSettingId - FLD_FieldSkillSetting->GetFirstRowId();

	return GfDataFlags::Get(GfFlag2_FieldSkill_Start, FlagIndex) & 0x2;
}
