#pragma once

#include "gf.h"

#include "ui/ListInfo.h"

MM_NAMESPACE(gf)

struct GfMenuFieldSkillInfo
{
	uint16 Id = 0;
	uint8 Level = 0;
};

class GfMenuFieldSkillList : public ui::ListInfo<GfMenuFieldSkillInfo>
{
public:
	static GfMenuFieldSkillList* Create(const mm::CallInfo& InCallInfo);

	GfMenuFieldSkillList();
	virtual ~GfMenuFieldSkillList() override;
	void AddFieldSkill(const GfMenuFieldSkillInfo& InFieldSkillInfo);
};

MM_NAMESPACE_END()
