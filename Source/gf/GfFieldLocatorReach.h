#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

MM_NAMESPACE(gf)

class GfFieldLocatorReach : public GfFieldLocator
{
public:
	static GfFieldLocatorReach* Create(GfQuestHandle InQuestHandle, uint32 InTaskId);

	explicit GfFieldLocatorReach(GfQuestHandle InQuestHandle, uint32 InTaskId);
	virtual ~GfFieldLocatorReach() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint32 PlaceId = 0;
	GfQuestReachType Type = GfQuestReachType_None;
	uint8 PositionCount = 0;
	mm::Vec3 Position;
};

MM_NAMESPACE_END()
