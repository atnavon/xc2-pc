#include "LandmarkManager.h"

void gmk::LandmarkManager::AddLandmark(gmk::ObjLandmark* InLandmarkObj)
{
	This->Landmarks.InsertWhere([InLandmarkObj](const gmk::ObjLandmark* IterLandmark)
	{
		return InLandmarkObj->GetCategory() <= IterLandmark->GetCategory();
	}, InLandmarkObj);
}

void gmk::LandmarkManager::RemoveLandmark(gmk::ObjLandmark* InLandmarkObj)
{
	if (This and InLandmarkObj)
	{
		This->Landmarks.Remove(InLandmarkObj);
	}
}

gmk::ObjLandmark* gmk::LandmarkManager::GetLandmark()
{
	if (This and not This->Landmarks.IsEmpty())
	{
		return This->Landmarks.GetHead();
	}

	return nullptr;
}

gmk::LandmarkManager::LandmarkManager()
{
}

gmk::LandmarkManager::~LandmarkManager()
{
	Dispose();
}

void gmk::LandmarkManager::Dispose()
{
	This->Landmarks.Clear();
}
