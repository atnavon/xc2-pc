#pragma once

#include "gf.h"

#include "GfObjCommon.h"
#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComPartyLeader : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjType InObjType, uint32 InObjId);

	explicit GfSmallComPartyLeader(GfObjType InObjType, uint32 InObjId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjType ObjType = GfObjType_None;
	uint32 ObjId = 0;
};

MM_NAMESPACE_END()
