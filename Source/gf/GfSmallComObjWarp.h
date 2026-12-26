#pragma once

#include "gf.h"

#include "GfSmallCom.h"

#include "fw/Transform.h"

MM_NAMESPACE(gf)

class GfSmallComObjWarp : public GfSmallCom
{
public:
	static GfSmallComHandle Create(GfObjHandle InObjHandle, const fw::Transform& InTransform, bool bInMessage);
	static GfSmallComHandle Create(GfObjHandle InObjHandle, const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInMessage);

	explicit GfSmallComObjWarp(GfObjHandle InObjHandle, const fw::Transform& InTransform, bool bInMessage);
	virtual bool Update(const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfObjHandle ObjHandle;
	fw::Transform Transform;
	bool bMessage = false;
};

MM_NAMESPACE_END()
