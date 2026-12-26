#include "GfEventModelSalvage.h"

#include "GfComModel.h"
#include "GfGameObjManager.h"
#include "GfObj.h"
#include "GfObjUtil.h"
#include "GfSmallComObjWarp.h"

#include "fw/ModelObj.h"

#include "ml/DrMdoCtlObj.h"
#include "ml/SceneObjModel.h"

GfEventModelSalvage* GfEventModelSalvage::Create(GfObjParamsDriver& InParams)
{
	return mm::New<GfEventModelSalvage>(MM_TAG_ALLOC(GfMem_Program), InParams);
}

GfEventModelSalvage::GfEventModelSalvage(GfObjParamsDriver& InParams)
	: GfEventModelDriver(InParams)
{
}

GfEventModelSalvage::~GfEventModelSalvage()
{
}

void GfEventModelSalvage::SetTransform(const mm::Vec3& InPosition, float InRotation)
{
	if (IsValid())
	{
		GfSmallComObjWarp::Create(ObjHandle, InPosition, mm::Vec3(0.0f, InRotation, 0.0f), false);
	}
}

bool GfEventModelSalvage::IsValid() const
{
	if (not GfGameObjManager::IsValidGameObj(ObjHandle, false))
	{
		return false;
	}

	if (GfComModel* ModelComponent = GfObjUtil::GetObj(ObjHandle)->GetModelComponent())
	{
		if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
		{
			if (ml::SceneObjModel* SceneObj = ModelObj->GetSceneObj())
			{
				if (not SceneObj->GetModel()->IsReady())
				{
					return false;
				}
			}
		}
	}

	return true;
}
