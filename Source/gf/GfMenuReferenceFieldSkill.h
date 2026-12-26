#pragma once

#include "gf.h"

#include "GfMenuFieldSkillList.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfMenuReferenceFieldSkill : public mm::RefObj
{
public:
	static GfMenuReferenceFieldSkill* Create(const mm::CallInfo& InCallInfo);

	GfMenuReferenceFieldSkill();
	void SetFieldSkillInfo(const GfMenuFieldSkillInfo& InFieldSkillInfo);
	const GfMenuFieldSkillInfo& GetFieldSkillInfo() const;

private:
	GfMenuFieldSkillInfo FieldSkillInfo;
};

MM_NAMESPACE_END()
