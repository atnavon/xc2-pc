#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

enum GfSmallComCreateMapObjState : uint8
{
	GfSmallComCreateMapObjState_None,
	GfSmallComCreateMapObjState_Loading,
	GfSmallComCreateMapObjState_Wait,
};

class GfSmallComCreateMapObj : public GfSmallCom
{
public:
	static GfSmallComHandle Create(uint32 InMapJumpId, uint32 InMapId);

	explicit GfSmallComCreateMapObj(uint32 InMapJumpId, uint32 InMapId);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	uint32 MapJumpId = 0;
	uint32 MapId = 0;
};

MM_NAMESPACE_END()
