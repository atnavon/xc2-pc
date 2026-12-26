#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComDeadParticle : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, GfAttribute InAttribute, float InDuration);

	explicit GfSmallComDeadParticle(GfObjHandle InObjHandle, GfAttribute InAttribute, float InDuration);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
	GfAttribute Attribute = GfAttribute_None;
	float Duration = 0.0f;
	float Remaining = 0.0f;
	uint32 State = 0;
};

MM_NAMESPACE_END()
