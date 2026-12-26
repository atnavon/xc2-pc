#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "gmk/Common.h"

MM_NAMESPACE(gf)

class GfFieldLocatorGimmick : public GfFieldLocator
{
public:
	static GfFieldLocatorGimmick* Create(GfQuestHandle InQuestHandle, uint32 InTaskId);

	explicit GfFieldLocatorGimmick(GfQuestHandle InQuestHandle, uint32 InTaskId);
	virtual ~GfFieldLocatorGimmick() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	gmk::Type GmkType = gmk::Type_COUNT;
	uint32 GmkId = 0;
	uint8 PositionCount = 0;
	mm::Vec3 Position;
};

MM_NAMESPACE_END()
