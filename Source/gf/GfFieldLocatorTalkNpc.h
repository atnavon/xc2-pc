#pragma once

#include "gf.h"

#include "GfFieldLocator.h"

MM_NAMESPACE(gf)

class GfFieldLocatorTalkNpc : public GfFieldLocator
{
public:
	static GfFieldLocatorTalkNpc* Create(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId);
	static GfFieldLocatorTalkNpc* Create(uint32 InMapId, uint32 InNpcId);

	explicit GfFieldLocatorTalkNpc(GfQuestHandle InQuestHandle, uint32 InMapId, uint32 InNpcId);
	explicit GfFieldLocatorTalkNpc(uint32 InMapId, uint32 InNpcId);
	virtual ~GfFieldLocatorTalkNpc() override;
	virtual void Update() override;
	virtual uint32 GetPositionCount() const override;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const override;

private:
	uint32 GmkSetId = 0;
	uint32 NpcId = 0;
	uint8 PositionCount = 0;
	mm::Vec3 Position;
};

MM_NAMESPACE_END()
