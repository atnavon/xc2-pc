#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComArenaLeaveMapJump : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComArenaLeaveMapJump, GfPlayCom);

	static GfPlayComArenaLeaveMapJump* Create(const GfMapJumpParams& InParams);

	explicit GfPlayComArenaLeaveMapJump(const GfMapJumpParams& InParams);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfReqHandle ReqHandle;
	GfMapJumpParams MapJumpParams;
};

MM_NAMESPACE_END()
