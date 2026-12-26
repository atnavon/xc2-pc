#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjTutorial.h"

MM_NAMESPACE(gmk)

class ListTutorial : public ObjList<gmk::ObjTutorial, 'OTUT', 4>
{
public:
	explicit ListTutorial(uint32 InFrameUpdateCount);
	virtual ~ListTutorial() override;
	virtual uint32 GetStringOffsetCount() const override;
	virtual uint32 GetStringOffset(uint32 InIndex) const override;
	void SetStartedOthers(const gmk::ObjTutorial* InTutorialObj);
};

MM_NAMESPACE_END()
