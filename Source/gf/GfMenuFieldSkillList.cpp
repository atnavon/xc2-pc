#include "GfMenuFieldSkillList.h"

#include "GfDataObjAcc.h"
#include "GfMenuObjUtil.h"
#include "GfObjCommon.h"

GfMenuFieldSkillList* GfMenuFieldSkillList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuFieldSkillList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuFieldSkillList::GfMenuFieldSkillList()
	: ui::ListInfo<GfMenuFieldSkillInfo>(GfMem_Program)
{
}

GfMenuFieldSkillList::~GfMenuFieldSkillList()
{
}

void GfMenuFieldSkillList::AddFieldSkill(const GfMenuFieldSkillInfo& InFieldSkillInfo)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuFieldSkillInfo& FieldSkillInfo = GetContents(i);

		if (FieldSkillInfo.Id == InFieldSkillInfo.Id)
		{
			FieldSkillInfo.Level = mm::Math::Min(FieldSkillInfo.Level + InFieldSkillInfo.Level, 99);

			return;
		}
	}

	AddContents(InFieldSkillInfo);
}
