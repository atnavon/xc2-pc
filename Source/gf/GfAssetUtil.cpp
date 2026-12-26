#include "GfAssetUtil.h"

#include "GfAssetManager.h"
#include "GfObjAcc.h"
#include "GfObjManager.h"

void GfAssetUtil::DestroyObj(GfAssetHandle InAssetHandle, bool bInDestroyMultiBind)
{
	if (not IsDestroyObj(InAssetHandle))
	{
		GfObjManager::DestroyObj(GfAssetManager::GetObjHandle(InAssetHandle), bInDestroyMultiBind);
	}
}

bool GfAssetUtil::IsDestroyObj(GfAssetHandle InAssetHandle)
{
	GfObjHandle ObjHandle = GfAssetManager::GetObjHandle(InAssetHandle);
	GfObjAcc ObjAcc(ObjHandle);

	return not ObjAcc or ObjAcc.IsDestroy();
}
