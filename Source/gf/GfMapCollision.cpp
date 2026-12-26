#include "GfMapCollision.h"

#include "GfAssetManager.h"
#include "GfAssetResource.h"

#include "fw/ColiObj.h"

GfMapCollision::GfMapCollision()
{
}

GfMapCollision::~GfMapCollision()
{
}

void GfMapCollision::Initialize(GfAssetHandle InAssetHandle)
{
	if (not ColiObj)
	{
		if (GfAssetResource* Resource = GfAssetManager::GetResource(InAssetHandle, GfAssetFileIndex_Map_Coli))
		{
			ColiObj <<= fw::ColiObj::CreateGrand(Resource->GetAssetData());
		}
	}
}

void GfMapCollision::Finalize()
{
	mm::SafeRelease(ColiObj);
}

fw::ColiObj* GfMapCollision::GetCollider()
{
	return ColiObj;
}

bool GfMapCollision::IsReady() const
{
	return ColiObj != nullptr;
}
