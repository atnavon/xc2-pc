#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComFade : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint8 InPriority, uint32 InDuration, const mm::Col4& InColor);
	static GfSmallComHandle CreateForEvent(uint8 InPriority, uint32 InDuration, const mm::Col4& InColor);

	GfSmallComFade();
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;
};

MM_NAMESPACE_END()
