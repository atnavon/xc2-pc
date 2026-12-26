#pragma once

#include "gmk.h"

#include "ListTrigger.h"
#include "ObjList.h"
#include "ObjRoutedEnemy.h"

MM_NAMESPACE(gmk)

class ListRoutedEnemy : public ObjList<gmk::ObjRoutedEnemy, 'MNER', 8>
{
public:
	explicit ListRoutedEnemy(uint32 InFrameUpdateCount);
	virtual ~ListRoutedEnemy() override;
	virtual void Dispose() override;
	virtual void Update(float InDeltaTime) override;
	virtual void UpdateImmediate() override;
	virtual void CreateObjs(void* InBinData) override;
	virtual void SetFrameUpdateCount(uint32 InCount) override;

private:
	gmk::ListTrigger TriggerList;
};

MM_NAMESPACE_END()
