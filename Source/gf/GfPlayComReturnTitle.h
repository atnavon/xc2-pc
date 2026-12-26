#pragma once

#include "gf.h"

#include "GfPlayCom.h"

#include "mm/PtrSingleton.h"

MM_NAMESPACE(gf)

struct GfReturnTitleParams
{
	bool bWaitVoiceEnd = false;
};

class GfPlayComReturnTitle : public GfPlayCom, public mm::PtrSingleton<GfPlayComReturnTitle>
{
public:
	MM_RTTI_CHILD(GfPlayComReturnTitle, GfPlayCom);

	static GfPlayComReturnTitle* Create(const GfReturnTitleParams& InParams);

	explicit GfPlayComReturnTitle(const GfReturnTitleParams& InParams);
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfReturnTitleParams Params;
	float WaitVoiceRemaining = 0.0f;
};

MM_NAMESPACE_END()
