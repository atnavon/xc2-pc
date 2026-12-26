#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfFieldLocatorEnemy : public GfFieldLocator
{
public:
	static GfFieldLocatorEnemy* Create(GfQuestHandle InQuestHandle, uint32 InEnemyId);

	explicit GfFieldLocatorEnemy(GfQuestHandle InQuestHandle, uint32 InArrangeId);
	virtual ~GfFieldLocatorEnemy() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint32 ArrangeId = 0;
	uint32 GmkSetId = 0;
	mm::InlineVector<mm::Vec3, 16> Positions;
};

MM_NAMESPACE_END()
