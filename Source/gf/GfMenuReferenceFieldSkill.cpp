#include "GfMenuReferenceFieldSkill.h"

GfMenuReferenceFieldSkill* GfMenuReferenceFieldSkill::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuReferenceFieldSkill>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuReferenceFieldSkill::GfMenuReferenceFieldSkill()
	: mm::RefObj(GfMem_Program)
{
}

void GfMenuReferenceFieldSkill::SetFieldSkillInfo(const GfMenuFieldSkillInfo& InFieldSkillInfo)
{
	FieldSkillInfo = InFieldSkillInfo;
}

const GfMenuFieldSkillInfo& GfMenuReferenceFieldSkill::GetFieldSkillInfo() const
{
	return FieldSkillInfo;
}
