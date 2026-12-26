#include "DrCalcClipPlaneList.h"

#include "DrCalcClipPlaneListBinary.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"

ml::DrCalcClipPlaneList::DrCalcClipPlaneList(const void* InBinData)
{
	Initialize(mm::Cast<ml::bin::DrCalcClipPlaneList>(InBinData));
}

ml::DrCalcClipPlaneList::~DrCalcClipPlaneList()
{
	Finalize();
}

void ml::DrCalcClipPlaneList::Initialize(const ml::bin::DrCalcClipPlaneList* InBinData)
{
	PlaneCount = InBinData->PlaneCount;
	BinPlanes = mm::Mem::Offset<ml::bin::DrCalcClipPlane>(InBinData, InBinData->PlanesOffset);
	BinPlanesExt = mm::Mem::Offset<ml::bin::DrCalcClipPlaneExt>(InBinData, InBinData->PlanesExtOffset);
	ActivePlanes = mm::NewN<ml::DrCalcActiveClipPlane>(MM_TAG_ALLOC(ml::DrManager::Get().GetWorkMem()), PlaneCount);
}

void ml::DrCalcClipPlaneList::Finalize()
{
	mm::SafeDeleteN(ml::DrManager::Get().GetWorkMem(), ActivePlanes, PlaneCount);

	PlaneCount = 0;
}

void ml::DrCalcClipPlaneList::Update(const ml::DrCalcViewManager& InViewManager)
{
	CameraPos = InViewManager.GetCameraPos();
	ActivePlaneCount = 0;

	for (uint32 i = 0; i < PlaneCount; ++i)
	{
		const ml::bin::DrCalcClipPlane* BinPlane = &BinPlanes[i];
		const ml::bin::DrCalcClipPlaneExt* BinPlaneExt = &BinPlanesExt[i];

		if (ml::DrManager::Get().IsPartIdHide(BinPlaneExt->PartId))
		{
			continue;
		}

		mm::Vec3 Position = BinPlane->Position;
		ml::DrCalcActiveClipPlane& ActivePlane = ActivePlanes[ActivePlaneCount];
		float CameraDistanceSqr = mm::Vec3::LengthSqr(CameraPos - Position);

		if (CameraDistanceSqr <= mm::Math::Sqr(BinPlaneExt->MinCameraDistance))
		{
			continue;
		}

		if (CameraDistanceSqr > mm::Math::Sqr(BinPlaneExt->MaxCameraDistance))
		{
			continue;
		}

		if (not InViewManager.GetFrustumClipper().ClipTestSphere(BinPlane->Position, BinPlane->Radius))
		{
			continue;
		}

		mm::Mat44 XRotationMatrix = mm::Mat44::Pitch(BinPlanesExt[i].RotationX);
		mm::Mat44 YRotationMatrix = mm::Mat44::Yaw(BinPlanesExt[i].RotationY);
		mm::Mat44 ZRotationMatrix = mm::Mat44::Roll(BinPlanesExt[i].RotationZ);
		mm::Mat44 RotationMatrix = mm::Mat44::Mul(mm::Mat44::Mul(XRotationMatrix, YRotationMatrix), ZRotationMatrix);
		mm::Vec3 WidthOffset = mm::Mat44::TransformDir(RotationMatrix, mm::Vec3::UnitX * BinPlanes[i].LocalWidthPlaneDistance);
		mm::Vec3 HeightOffset = mm::Mat44::TransformDir(RotationMatrix, mm::Vec3::UnitZ * BinPlanes[i].LocalHeightPlaneDistance);

		mm::Vec3 SidePlaneCorners[4];

		SidePlaneCorners[0] = Position + WidthOffset + HeightOffset;
		SidePlaneCorners[1] = Position + WidthOffset - HeightOffset;
		SidePlaneCorners[2] = Position - WidthOffset + HeightOffset;
		SidePlaneCorners[3] = Position - WidthOffset - HeightOffset;

		if (not InViewManager.GetFrustumClipper().ClipTestPoints(SidePlaneCorners, mm::CountOf(SidePlaneCorners)))
		{
			continue;
		}

		mm::Plane MainPlane(BinPlanes[i].MainPlaneNormal, BinPlanes[i].MainPlaneDistance);

		ActivePlane.ViewSide = mm::Plane::Distance(MainPlane, CameraPos) >= 0;
		ActivePlane.PlaneIndex = i;
		ActivePlane.MainPlane = MainPlane;

		if (ActivePlane.ViewSide)
		{
			ActivePlane.SidePlanes[0] = mm::Plane(CameraPos, SidePlaneCorners[1], SidePlaneCorners[0]);
			ActivePlane.SidePlanes[1] = mm::Plane(CameraPos, SidePlaneCorners[2], SidePlaneCorners[3]);
			ActivePlane.SidePlanes[2] = mm::Plane(CameraPos, SidePlaneCorners[0], SidePlaneCorners[2]);
			ActivePlane.SidePlanes[3] = mm::Plane(CameraPos, SidePlaneCorners[3], SidePlaneCorners[1]);
		}
		else
		{
			ActivePlane.SidePlanes[0] = mm::Plane(CameraPos, SidePlaneCorners[0], SidePlaneCorners[1]);
			ActivePlane.SidePlanes[1] = mm::Plane(CameraPos, SidePlaneCorners[3], SidePlaneCorners[2]);
			ActivePlane.SidePlanes[2] = mm::Plane(CameraPos, SidePlaneCorners[2], SidePlaneCorners[0]);
			ActivePlane.SidePlanes[3] = mm::Plane(CameraPos, SidePlaneCorners[1], SidePlaneCorners[3]);
		}

		ActivePlaneCount++;
	}
}

void ml::DrCalcClipPlaneList::Release()
{
	Flags.Set(ml::DrCalcClipPlaneListFlag_PendingReleaseEven + ml::DrDblNext);
}

bool ml::DrCalcClipPlaneList::IsPendingRelease() const
{
	return Flags.Test(ml::DrCalcClipPlaneListFlag_PendingReleaseEven + ml::DrDblNow);
}

bool ml::DrCalcClipPlaneList::ClipTest(const mm::Vec3& InPosition, float InRadius) const
{
	for (uint32 i = 0; i < ActivePlaneCount; ++i)
	{
		const ml::DrCalcActiveClipPlane& ActivePlane = ActivePlanes[i];

		float DistToMainPlane = mm::Plane::Distance(ActivePlane.MainPlane, InPosition);
		uint16 SphereSide = DistToMainPlane >= 0;

		if (SphereSide != ActivePlane.ViewSide and InRadius <= mm::Math::Abs(DistToMainPlane))
		{
			bool bAllOccluded = true;

			for (uint32 j = 0; j < mm::CountOf(ActivePlane.SidePlanes); ++j)
			{
				float DistToSidePlane = mm::Plane::Distance(ActivePlane.SidePlanes[j], InPosition);

				if (DistToSidePlane < InRadius)
				{
					bAllOccluded = false;

					break;
				}
			}

			if (bAllOccluded)
			{
				return false;
			}
		}
	}

	return true;
}
