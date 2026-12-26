#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComSetFlag : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InSize, uint32 InIndex, uint32 InValue);

	explicit GfSmallComSetFlag(uint32 InSize, uint32 InIndex, uint32 InValue);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 Size = 0;
	uint32 Index = 0;
	uint32 Value = 0;
};

MM_NAMESPACE_END()
