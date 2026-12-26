#pragma once

#include "gmk.h"

#include "ListTrigger.h"
#include "ObjList.h"
#include "ObjMapGimmick.h"

MM_NAMESPACE(gmk)

class ListMapGimmick : public ObjList<gmk::ObjMapGimmick, 'GPAM', 2>
{
public:
	explicit ListMapGimmick(uint32 InFrameUpdateCount);
	virtual ~ListMapGimmick() override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void UpdateImmediate() override;
	virtual void CreateObjs(void* InBinData) override;
	virtual void SetFrameUpdateCount(uint32 InCount) override;

private:
	gmk::ListTrigger TriggerList;
};

MM_NAMESPACE_END()
