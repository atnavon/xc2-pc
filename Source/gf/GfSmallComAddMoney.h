#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComAddMoney : public GfSmallCom
{
public:
	static GfSmallComHandle Create(int32 InAmount);

	explicit GfSmallComAddMoney(int32 InAmount);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	int32 Amount = 0;
};

MM_NAMESPACE_END()
