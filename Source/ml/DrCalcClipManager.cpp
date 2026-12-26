#include "DrCalcClipManager.h"

#include "DrCalcClipPlaneList.h"
#include "DrCalcClipVolumeList.h"
#include "DrManager.h"

#include "mm/Lock.h"

ml::DrCalcClipManager::DrCalcClipManager(ml::DrManager* InDrawManager, ml::DrCalcViewManager* InViewManager)
{
	DrawManager = InDrawManager;
	ViewManager = InViewManager;
}

ml::DrCalcClipManager::~DrCalcClipManager()
{
	VolumeLists.DeleteAll(DrawManager->GetWorkMem());
	PendingAddVolumeLists_Dbl[0].DeleteAll(DrawManager->GetWorkMem());
	PendingAddVolumeLists_Dbl[1].DeleteAll(DrawManager->GetWorkMem());
	PlaneLists.DeleteAll(DrawManager->GetWorkMem());
	PendingAddPlaneLists_Dbl[0].DeleteAll(DrawManager->GetWorkMem());
	PendingAddPlaneLists_Dbl[1].DeleteAll(DrawManager->GetWorkMem());
}

void ml::DrCalcClipManager::BeginUpdateView()
{
	Flags.Clear(ml::DrCalcClipManagerFlag_ClipSeamBase);
	Flags.Clear(ml::DrCalcClipManagerFlag_ClipSeamLow);

	for (auto Iter = PendingAddVolumeLists_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrCalcClipVolumeList* VolumeList = *Iter;

		Iter.RemoveCurrent();

		VolumeLists.Add(VolumeList);
		Flags.Set(ml::DrCalcClipManagerFlag_VolumeGroupsBitmapDirty);
	}

	if (Flags.Test(ml::DrCalcClipManagerFlag_VolumeGroupsBitmapDirty))
	{
		UpdateVolumeGroups();
	}

	VolumeGroupsBitmap.Clear();

	for (auto Iter = VolumeLists.Iter(); Iter; ++Iter)
	{
		ml::DrCalcClipVolumeList* VolumeList = *Iter;

		if (VolumeList->IsPendingRelease())
		{
			Iter.DeleteCurrent(DrawManager->GetWorkMem());

			Flags.Set(ml::DrCalcClipManagerFlag_VolumeGroupsBitmapDirty);
		}
		else
		{
			VolumeList->Update(*ViewManager, VolumeGroupsBitmap);

			if (VolumeList->IsClipSeamBase())
			{
				Flags.Set(ml::DrCalcClipManagerFlag_ClipSeamBase);
			}

			if (VolumeList->IsClipSeamLow())
			{
				Flags.Set(ml::DrCalcClipManagerFlag_ClipSeamLow);
			}
		}
	}

	for (auto Iter = PendingAddPlaneLists_Dbl[ml::DrDblNow].Iter(); Iter; ++Iter)
	{
		ml::DrCalcClipPlaneList* PlaneList = *Iter;

		Iter.RemoveCurrent();

		PlaneLists.Add(PlaneList);
	}

	for (auto Iter = PlaneLists.Iter(); Iter; ++Iter)
	{
		ml::DrCalcClipPlaneList* PlaneList = *Iter;

		if (PlaneList->IsPendingRelease())
		{
			Iter.DeleteCurrent(DrawManager->GetWorkMem());
		}
		else
		{
			PlaneList->Update(*ViewManager);
		}
	}
}

void ml::DrCalcClipManager::UpdateVolumeGroups()
{
	Flags.Clear(ml::DrCalcClipManagerFlag_VolumeGroupsBitmapDirty);

	uint32 ActiveGroupMax = 0;

	for (ml::DrCalcClipVolumeList* VolumeList : VolumeLists)
	{
		ActiveGroupMax = mm::Math::Max(ActiveGroupMax, VolumeList->GetActiveGroupMax());
	}

	if (ActiveGroupMax)
	{
		VolumeGroupsBitmap.Initialize(DrawManager->GetWorkMem(), ActiveGroupMax);
	}
	else
	{
		VolumeGroupsBitmap.Finalize();
	}
}

ml::DrCalcClipVolumeList* ml::DrCalcClipManager::CreateVolumeList(const void* InBinData)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrCalcClipVolumeList* VolumeList = mm::New<ml::DrCalcClipVolumeList>(MM_TAG_ALLOC(DrawManager->GetWorkMem()), InBinData);

	PendingAddVolumeLists_Dbl[ml::DrDblNext].Add(VolumeList);

	return VolumeList;
}

ml::DrCalcClipPlaneList* ml::DrCalcClipManager::CreatePlaneList(const void* InBinData)
{
	MM_SCOPED_LOCK(DrawManager->GetLock());

	ml::DrCalcClipPlaneList* PlaneList = mm::New<ml::DrCalcClipPlaneList>(MM_TAG_ALLOC(DrawManager->GetWorkMem()), InBinData);

	PendingAddPlaneLists_Dbl[ml::DrDblNext].Add(PlaneList);

	return PlaneList;
}

bool ml::DrCalcClipManager::ClipTestVolumes(const mm::Vec3& InSpherePosition, float InSphereRadius) const
{
	for (ml::DrCalcClipVolumeList* VolumeList : VolumeLists)
	{
		if (not VolumeList->ClipTest(InSpherePosition, InSphereRadius, VolumeGroupsBitmap))
		{
			return false;
		}
	}

	return true;
}

bool ml::DrCalcClipManager::ClipTestPlanes(const mm::Vec3& InSpherePosition, float InSphereRadius) const
{
	for (const ml::DrCalcClipPlaneList* PlaneList : PlaneLists)
	{
		if (not PlaneList->ClipTest(InSpherePosition, InSphereRadius))
		{
			return false;
		}
	}

	return true;
}

const mm::Bitmap32& ml::DrCalcClipManager::GetVolumeGroupsBitmap() const
{
	return VolumeGroupsBitmap;
}

bool ml::DrCalcClipManager::IsClipSeamBase() const
{
	return Flags.Test(ml::DrCalcClipManagerFlag_ClipSeamBase);
}

bool ml::DrCalcClipManager::IsClipSeamLow() const
{
	return Flags.Test(ml::DrCalcClipManagerFlag_ClipSeamLow);
}
