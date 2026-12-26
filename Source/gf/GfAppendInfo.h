#pragma once

#include "gf.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

class GfAppendInfo : public mm::NoCopy
{
public:
	GfAppendInfo();
	~GfAppendInfo();
	void Clear();
	void AddAppend(GfAppend* InAppend);
	GfAppend* GetAppend(uint32 InIndex) const;
	GfAppend* GetAppend(uint32 InIndex, bool bInAlternate) const;
	void SetAlternate(bool bInEnable);
	bool IsAlternate() const;
	uint32 GetAppendCount() const;
	uint32 GetAppendCount(bool bInAlternate) const;

private:
	uint8 Alternate = 0;
	mm::InlineVector<GfAppend*, GF_APPEND_MAX> Appends[2];
};

MM_NAMESPACE_END()
