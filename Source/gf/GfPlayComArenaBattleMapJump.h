#pragma once

#include "gf.h"

#include "GfPlayCom.h"

MM_NAMESPACE(gf)

class GfPlayComArenaBattleMapJump : public GfPlayCom
{
public:
	MM_RTTI_CHILD(GfPlayComArenaBattleMapJump, GfPlayCom);

	static GfPlayComArenaBattleMapJump* Create(const GfMapJumpParams& InParams);

	explicit GfPlayComArenaBattleMapJump(const GfMapJumpParams& InParams);
	virtual void Start() override;
	virtual void End() override;
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting) override;

private:
	GfReqHandle ReqHandle;
	GfMapJumpParams MapJumpParams;
};

MM_NAMESPACE_END()
