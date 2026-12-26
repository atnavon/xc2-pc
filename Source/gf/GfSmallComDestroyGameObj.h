#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComDestroyGameObj : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, GfAttribute InFadeOutAttribute = GfAttribute_None, float InFadeOutDuration = 1.0f);

	explicit GfSmallComDestroyGameObj(GfObjHandle InObjHandle, GfAttribute InFadeOutAttribute, float InFadeOutDuration);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
	GfAttribute FadeOutAttribute = GfAttribute_None;
	float FadeOutDuration = 0.0f;
};

MM_NAMESPACE_END()
