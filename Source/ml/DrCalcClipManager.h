#pragma once

#include "ml.h"

#include "mm/Bitmap.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrCalcClipManagerFlag : uint8
{
	DrCalcClipManagerFlag_VolumeGroupsBitmapDirty,
	DrCalcClipManagerFlag_ClipSeamBase,
	DrCalcClipManagerFlag_ClipSeamLow,
	DrCalcClipManagerFlag_COUNT,
};

MM_ENUM_BITMAP(DrCalcClipManagerFlag, DrCalcClipManagerFlags);

class DrCalcClipManager : public mm::NoCopy
{
public:
	explicit DrCalcClipManager(ml::DrManager* InDrawManager, ml::DrCalcViewManager* InViewManager);
	~DrCalcClipManager();
	void BeginUpdateView();
	void UpdateVolumeGroups();
	ml::DrCalcClipVolumeList* CreateVolumeList(const void* InBinData);
	ml::DrCalcClipPlaneList* CreatePlaneList(const void* InBinData);
	bool ClipTestVolumes(const mm::Vec3& InSpherePosition, float InSphereRadius) const;
	bool ClipTestPlanes(const mm::Vec3& InSpherePosition, float InSphereRadius) const;
	const mm::Bitmap32& GetVolumeGroupsBitmap() const;
	bool IsClipSeamBase() const;
	bool IsClipSeamLow() const;

private:
	ml::DrManager* DrawManager = nullptr;
	ml::DrCalcViewManager* ViewManager = nullptr;
	mm::IntrusiveList<ml::DrCalcClipVolumeList> VolumeLists;
	mm::IntrusiveList<ml::DrCalcClipVolumeList> PendingAddVolumeLists_Dbl[2];
	mm::IntrusiveList<ml::DrCalcClipPlaneList> PlaneLists;
	mm::IntrusiveList<ml::DrCalcClipPlaneList> PendingAddPlaneLists_Dbl[2];
	ml::DrCalcClipManagerFlags Flags;
	mm::Bitmap32 VolumeGroupsBitmap;
};

MM_NAMESPACE_END()
