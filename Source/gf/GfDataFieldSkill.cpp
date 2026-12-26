#include "GfDataFieldSkill.h"

#include "GfBdat_FLD_FieldSkillList.h"
#include "GfBdat_FLD_FieldSkillSetting.h"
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
			for (uint32 i = 0; i < 5; ++i)
			{
				if (const bdat::Property* Property = Sheet->GetProperty(mm::Str32::Format("FSID%d", i + 1)))
				{
					if (uint32 SettingId = Sheet->GetUInt16Check(Property, Id))
					{
						if (IsSettingAccessed(SettingId) and not IsSettingComplete(SettingId))
						{
							return SettingId;
						}
					}
				}
			}

			break;
		}
		default:
		{
			uint32 SettingId = Sheet->GetUInt16Check("FSID2", Id);

			if (const bdat::Property* Property = Sheet->GetProperty("FSID"))
			{
				if (not SettingId or IsSettingComplete(SettingId))
				{
					SettingId = Sheet->GetUInt16Check(Property, Id);
				}
			}

			return SettingId;
		};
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
