#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfFieldLocatorTalkDummyGroup : public GfFieldLocator
{
public:
	static GfFieldLocatorTalkDummyGroup* Create(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId, uint32 InDummyGroupId);

	explicit GfFieldLocatorTalkDummyGroup(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId, uint32 InDummyGroupId);
	virtual ~GfFieldLocatorTalkDummyGroup() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint32 GmkSetId = 0;
	mm::InlineVector<uint16, 9> NpcIds;
	mm::InlineVector<mm::Vec3, 9> Positions;
};

MM_NAMESPACE_END()
