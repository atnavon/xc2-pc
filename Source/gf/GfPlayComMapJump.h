#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComMapJump : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComMapJump, GfPlayCom);

	static GfPlayComMapJump* Create(const GfMapJumpParams& InParams);

	explicit GfPlayComMapJump(const GfMapJumpParams& InParams);
	virtual void Start() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfReqHandle ReqHandle;
	GfMapJumpParams MapJumpParams;
};

MM_NAMESPACE_END()
