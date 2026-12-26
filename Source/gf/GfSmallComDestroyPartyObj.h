#pragma once

#include "gf.h"

#include "GfSmallCom.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfSmallComDestroyPartyObj : public GfSmallCom
{
public:
	static GfSmallComHandle Create();

	GfSmallComDestroyPartyObj();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	bool bPendingDestroy = false;
	mm::InlineVector<GfObjHandle, 32> PendingDestroyObjHandles;
};

MM_NAMESPACE_END()
