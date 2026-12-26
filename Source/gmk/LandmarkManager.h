#pragma once

#include "gmk.h"

#include "ObjLandmark.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gmk)

class LandmarkManager : public mm::PtrSingleton<gmk::LandmarkManager>
{
public:
	static void AddLandmark(gmk::ObjLandmark* InLandmarkObj);
	static void RemoveLandmark(gmk::ObjLandmark* InLandmarkObj);
	static gmk::ObjLandmark* GetLandmark();

	LandmarkManager();
	virtual ~LandmarkManager() override;
	void Dispose();

private:
	mm::IntrusiveList<gmk::ObjLandmark> Landmarks;
};

MM_NAMESPACE_END()
