#include "GfSmallComDestroyGameObj.h"

#include "GfGameObjManager.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComDestroyGameObj::Create(GfObjHandle InObjHandle, GfAttribute InFadeOutAttribute, float InFadeOutDuration)
{
	GfObjAcc ObjAcc(InObjHandle);

	ObjAcc.SetFlag(GfObjFlag_Out, true);
	ObjAcc.SetAttribute(GfObjAttributeFlag_Target, false);

	return GfReqSmallComManager::AddRequestParallel(mm::New<GfSmallComDestroyGameObj>(MM_TAG_ALLOC(GfMem_Program), InObjHandle, InFadeOutAttribute, InFadeOutDuration));
}

GfSmallComDestroyGameObj::GfSmallComDestroyGameObj(GfObjHandle InObjHandle, GfAttribute InFadeOutAttribute, float InFadeOutDuration)
	: GfSmallCom(GfSmallComType_DestroyGameObj)
{
	ObjHandle = InObjHandle;
	FadeOutAttribute = InFadeOutAttribute;
	FadeOutDuration = InFadeOutDuration;
}

bool GfSmallComDestroyGameObj::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameObjManager::DestroyGameObjWithAttribute(ObjHandle, FadeOutAttribute, FadeOutDuration);

	return true;
}
