#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"
#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfMenuPositionAdapter : public GfMenuAdapter
{
public:
	static GfMenuPositionAdapter* Create(ui::ObjHandle InObjHandle, GfObjHandle InGameObjHandle, const GfMenuOffset* InOffset);
	static GfMenuPositionAdapter* CreateOffset(ui::ObjHandle InObjHandle, GfObjHandle InGameObjHandle, const GfMenuOffset* InOffset, const mm::Vec2i16& InOffsetLimit);
	static GfMenuPositionAdapter* CreateFixed(ui::ObjHandle InObjHandle, const mm::Vec3& InPosition, bool bInWorldMode);

	explicit GfMenuPositionAdapter(ui::ObjPlugin* InPlugin);
	virtual ~GfMenuPositionAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void ChangeReference(GfObjHandle InGameObjHandle, const GfMenuOffset* InOffset);
	void SetScreenOffset(mm::Vec2i16 InOffset);
	void SetFractional(bool bInEnable);
	void SetCameraBehindDisp(bool bInEnable);

private:
	GfObjHandle ObjHandle;
	mm::Vec3 Position = mm::Vec3::Zero;
	mm::Vec3 Offset = mm::Vec3::Zero;
	mm::Vec2i16 ScreenOffset = mm::Vec2i16::Zero;
	mm::Str16 BoneName;
	bool bFixedPosition = false;
	bool bWorldPositionMode = false;
	bool bOffsetMode = false;
	bool bFractional = false;
	bool bCameraBehindDisp = false;
};

MM_NAMESPACE_END()
