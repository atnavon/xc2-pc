#pragma once

#include "ml.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrCalcClipPlaneListFlag : uint8
{
	DrCalcClipPlaneListFlag_PendingReleaseEven,
	DrCalcClipPlaneListFlag_PendingReleaseOdd,
	DrCalcClipPlaneListFlag_COUNT,
};

MM_ENUM_BITMAP(DrCalcClipPlaneListFlag, DrCalcClipPlaneListFlags);

struct DrCalcActiveClipPlane
{
	uint16 PlaneIndex;
	uint16 ViewSide;
	mm::Plane MainPlane;
	mm::Plane SidePlanes[4];
};

class DrCalcClipPlaneList : public mm::NoCopy
{
public:
	explicit DrCalcClipPlaneList(const void* InBinData);
	~DrCalcClipPlaneList();
	void Initialize(const ml::bin::DrCalcClipPlaneList* InBinData);
	void Finalize();
	void Update(const ml::DrCalcViewManager& InViewManager);
	void Release();
	bool IsPendingRelease() const;
	bool ClipTest(const mm::Vec3& InPosition, float InRadius) const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrCalcClipPlaneList);
	const ml::bin::DrCalcClipPlane* BinPlanes = nullptr;
	const ml::bin::DrCalcClipPlaneExt* BinPlanesExt = nullptr;
	ml::DrCalcClipPlaneListFlags Flags;
	uint32 PlaneCount = 0;
	uint32 ActivePlaneCount = 0;
	ml::DrCalcActiveClipPlane* ActivePlanes = nullptr;
	mm::Vec3 CameraPos = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
