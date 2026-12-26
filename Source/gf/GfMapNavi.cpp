#include "GfMapNavi.h"

#include "GfAssetManager.h"
#include "GfAssetResource.h"

#include "fw/NaviManager.h"

GfMapNavi::GfMapNavi()
{
}

GfMapNavi::~GfMapNavi()
{
}

void GfMapNavi::Initialize(GfAssetHandle InAssetHandle)
{
	if (not bInitialized)
	{
		if (GfAssetResource* Resource = GfAssetManager::GetResource(InAssetHandle, GfAssetFileIndex_Map_Navi))
		{
			bInitialized = fw::NaviManager::Get().CreateNaviMesh(Resource->GetAssetData(), Resource->GetAssetPath());
		}
	}
}

void GfMapNavi::Finalize()
{
	if (bInitialized)
	{
		fw::NaviManager::Get().ReleaseNaviMesh();

		bInitialized = false;
	}
}
