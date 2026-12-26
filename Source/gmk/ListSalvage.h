#pragma once

#include "gmk.h"

#include "ObjList.h"
#include "ObjSalvage.h"
#include "SalvageSet.h"

MM_NAMESPACE(gmk)

class ListSalvage : public ObjList<gmk::ObjSalvage, 'VLAS', 2>
{
public:
	explicit ListSalvage(uint32 InFrameUpdateCount);
	virtual ~ListSalvage() override;
	virtual void Update(float InDeltaTime) override;
	virtual void CreateObjs(void* InBinData) override;
	virtual void DisposeObjs() override;
	gmk::SalvageSet* GetSalvageSet();

private:
	gmk::SalvageSet SalvageSet;
};

MM_NAMESPACE_END()
