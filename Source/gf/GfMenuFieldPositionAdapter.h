#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

MM_NAMESPACE(gf)

class GfMenuFieldPositionAdapter : public GfMenuAdapter
{
public:
	static GfMenuFieldPositionAdapter* Create(ui::ObjHandle InObjHandle, const mm::Vec3& InPosition);

	explicit GfMenuFieldPositionAdapter(ui::ObjPlugin* InPlugin);
	virtual ~GfMenuFieldPositionAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	mm::Vec3 Position = mm::Vec3::Zero;
	ui::ObjHandle ObjHandle;
	bool bScreenCheck = false;
	bool bScreenCheckSkipFirst = true;
};

MM_NAMESPACE_END()
