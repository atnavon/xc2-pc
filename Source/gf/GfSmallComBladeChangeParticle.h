#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComBladeChangeParticle : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, float InDuration);
	static GfSmallComHandle CreatePortal(GfObjHandle InObjHandle, float InDuration);
	static GfSmallComHandle CreatePortalEvent(GfObjHandle InObjHandle, float InDuration);

	explicit GfSmallComBladeChangeParticle(GfObjHandle InObjHandle, float InDuration);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
	uint32 ParticleMeshId = 0;
	float Duration = 0.0f;
	float Remaining = 0.0f;
	uint32 State = 0;
	bool bHold = false;
};

MM_NAMESPACE_END()
