#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfFieldLocatorEnemyGroup : public GfFieldLocator
{
public:
	static GfFieldLocatorEnemyGroup* Create(GfQuestHandle InQuestHandle, uint32 InGroupId);

	explicit GfFieldLocatorEnemyGroup(GfQuestHandle InQuestHandle, uint32 InGroupId);
	virtual ~GfFieldLocatorEnemyGroup() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint32 GroupId = 0;
	uint32 GmkSetId = 0;
	mm::InlineVector<uint32, 8> ArrangeIds;
	mm::InlineVector<mm::Vec3, 16> Positions;
};

MM_NAMESPACE_END()
