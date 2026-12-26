#include "GfSmallComObjWarp.h"

#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComObjWarp::Create(GfObjHandle InObjHandle, const fw::Transform& InTransform, bool bInMessage)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComObjWarp>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InTransform, bInMessage));
}

GfSmallComHandle GfSmallComObjWarp::Create(GfObjHandle InObjHandle, const mm::Vec3& InPosition, const mm::Vec3& InRotation, bool bInMessage)
{
	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComObjWarp>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, fw::Transform(InPosition, mm::Quat::RollPitchYaw(InRotation)), bInMessage));
}

GfSmallComObjWarp::GfSmallComObjWarp(GfObjHandle InObjHandle, const fw::Transform& InTransform, bool bInMessage)
	: GfSmallCom(GfSmallComType_ObjWarp)
{
	ObjHandle = InObjHandle;
	Transform = InTransform;
	bMessage = bInMessage;
}

bool GfSmallComObjWarp::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfObjUtil::SetWarpTransform(ObjHandle, Transform, bMessage);

	return true;
}
