#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComCharDead : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, const GfMsgObjNotifyDead& InNotifyDeadMsg);

	explicit GfSmallComCharDead(GfObjHandle InObjHandle, const GfMsgObjNotifyDead& InNotifyDeadMsg);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
};

MM_NAMESPACE_END()
