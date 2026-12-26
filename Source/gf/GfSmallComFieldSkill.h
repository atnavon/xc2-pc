#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComFieldSkill : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InFieldSkillId);
	static GfSmallComHandle CreateWithBlade(uint32 InFieldSkillId, uint32 InBladeId);

	explicit GfSmallComFieldSkill(uint32 InFieldSkillId, uint32 InBladeId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 FieldSkillId = 0;
	uint32 BladeId = 0;
};

MM_NAMESPACE_END()
