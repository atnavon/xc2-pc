#pragma once

#include "gf.h"

#include "GfQuestCommon.h"

MM_NAMESPACE(gf)

class GfFieldLocator : public mm::NoCopy
{
public:
	GfFieldLocator();
	virtual ~GfFieldLocator();
	virtual void Update() = 0;
	virtual uint32 GetPositionCount() const = 0;
	virtual mm::Vec3 GetPosition(uint32 InIndex) const = 0;
	GfQuestHandle GetQuestHandle() const;
	uint32 GetMapId() const;
	uint32 GetIconId() const;

protected:
	GfQuestHandle QuestHandle;
	uint32 MapId = 0;
	uint32 IconId = 0;
};

MM_NAMESPACE_END()
