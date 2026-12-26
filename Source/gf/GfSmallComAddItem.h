#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddItem : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InItemId, int32 InAmount);
	static GfSmallComHandle CreateForBattle(uint32 InItemId, int32 InAmount);

	explicit GfSmallComAddItem(uint32 InItemId, int32 InAmount, bool bInBattle);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 ItemId = 0;
	int32 Amount = 0;
	bool bBattle = false;
};

MM_NAMESPACE_END()
