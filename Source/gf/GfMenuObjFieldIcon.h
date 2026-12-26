#pragma once

#include "gf.h"

#include "GfMenuCommon.h"
#include "GfMenuObj.h"

MM_NAMESPACE(gf)

struct GfMenuFieldIconParams
{
	uint32 IconId = 0;
	mm::Vec3 Position = mm::Vec3::Zero;
	GfMenuOffset Offset;
};

class GfMenuObjFieldIcon : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext, const GfMenuFieldIconParams& InParams);
	static void Close(GfMenuCallContext* InCallContext);
	static void Disp(GfMenuCallContext* InCallContext, bool bInEnable);
	static void Disp(bool bInEnable);

	explicit GfMenuObjFieldIcon(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjFieldIcon() override;
	virtual void Initialize() override;
};

MM_NAMESPACE_END()
