#pragma once

#include "gf.h"

#include "GfSmallCom.h"

MM_NAMESPACE(gf)

class GfSmallComObjAlpha : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, float InDuration, float InAlpha);
	static GfSmallComHandle CreateEventPause(GfObjHandle InObjHandle, float InDuration, float InAlpha);
	static void CreateWeapon(GfObjHandle InObjHandle, float InDuration, float InAlpha);

	explicit GfSmallComObjAlpha(GfObjHandle InObjHandle, float InDuration, float InAlpha);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
	float Duration = 0.0f;
	float Elapsed = 0.0f;
	float StartAlpha = -1.0f;
	float EndAlpha = 0.0;
	bool bEvent = false;
};

MM_NAMESPACE_END()
