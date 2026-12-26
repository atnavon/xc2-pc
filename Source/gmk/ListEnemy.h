#pragma once

#include "gmk.h"

#include "ListTrigger.h"
#include "ObjEnemy.h"
#include "ObjList.h"

MM_NAMESPACE(gmk)

class ListEnemy : public ObjList<gmk::ObjEnemy, 'MENE', 5>
{
public:
	explicit ListEnemy(uint32 InFrameUpdateCount);
	virtual ~ListEnemy() override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void UpdateImmediate() override;
	virtual void CreateObjs(void* InBinData) override;
	virtual void SetFrameUpdateCount(uint32 InCount) override;

private:
	gmk::ListTrigger TriggerList;
};

MM_NAMESPACE_END()
