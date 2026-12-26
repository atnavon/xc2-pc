#pragma once

#include "gf.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(gf)

struct GfFieldDepopMeterParams
{
	GfObjHandle ObjHandle;
	bool bDestroy = true;
};

class GfFieldDepopMeter : public mm::NoCopy
{
public:
	GfFieldDepopMeter();
	~GfFieldDepopMeter();
	void Create(const GfFieldDepopMeterParams& InParams);
	void Dispose();
	void Update(float InDeltaTime);
	void SetEnable(bool bInEnable);

private:
	MM_INTRUSIVE_LIST_OBJ(GfFieldDepopMeter);
	GfFieldDepopMeterParams Params;
	bool bEnable = true;
	bool bDepop = false;
	mm::Vec3 PrevPosition = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
