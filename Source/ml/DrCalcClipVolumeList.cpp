#include "DrCalcClipVolumeList.h"

#include "DrCalcClipVolumeListBinary.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"

ml::DrCalcClipVolumeList::DrCalcClipVolumeList(const void* InBinData)
{
	Initialize(mm::Cast<ml::bin::DrCalcClipVolumeList>(InBinData));
}

ml::DrCalcClipVolumeList::~DrCalcClipVolumeList()
{
	Finalize();
}

void ml::DrCalcClipVolumeList::Initialize(const ml::bin::DrCalcClipVolumeList* InBinData)
{
	Finalize();

	BinData = InBinData;
	BinVolumes = mm::Mem::Offset<ml::bin::DrCalcClipVolumeListVolume>(BinData, BinData->VolumesOffset);
	BinVolumesExt = mm::Mem::Offset<ml::bin::DrCalcClipVolumeListVolumeExt>(BinData, BinData->VolumesExtOffset);
	BinTreeNodes = mm::Mem::Offset<ml::bin::DrCalcClipVolumeListNode>(BinData, BinData->VolumeNodesOffset);
	ActiveGroupMax = BinData->ActiveGroupMax;

	if (BinData->GroupCount)
	{
		BinGroups = mm::Mem::Offset<ml::bin::DrCalcClipVolumeListGroup>(BinData, BinData->GroupsOffset);
		TestGroupsBitmap.Initialize(ml::DrManager::Get().GetWorkMem(), BinData->GroupCount);

		MM_ASSERT(ActiveGroupMax == BinData->GroupCount);
	}
}

void ml::DrCalcClipVolumeList::Finalize()
{
	TestGroupsBitmap.Finalize();
}

void ml::DrCalcClipVolumeList::Update(const ml::DrCalcViewManager& InViewManager, mm::Bitmap32& InActiveGroupsBitmap)
{
	Flags.Clear(ml::DrCalcClipVolumeListFlag_ClipSeamBase);
	Flags.Clear(ml::DrCalcClipVolumeListFlag_ClipSeamLow);

	SearchTree(BinTreeNodes, InViewManager.GetCameraPos(), InActiveGroupsBitmap);
}

void ml::DrCalcClipVolumeList::Release()
{
	Flags.Set(ml::DrCalcClipVolumeListFlag_PendingReleaseEven + ml::DrDblNext);
}

bool ml::DrCalcClipVolumeList::IsPendingRelease() const
{
	return Flags.Test(ml::DrCalcClipVolumeListFlag_PendingReleaseEven + ml::DrDblNow);
}

bool ml::DrCalcClipVolumeList::IsClipSeamBase() const
{
	return Flags.Test(ml::DrCalcClipVolumeListFlag_ClipSeamBase);
}

bool ml::DrCalcClipVolumeList::IsClipSeamLow() const
{
	return Flags.Test(ml::DrCalcClipVolumeListFlag_ClipSeamLow);
}

bool ml::DrCalcClipVolumeList::ClipTest(const mm::Vec3& InPosition, float InRadius, const mm::Bitmap32& InActiveGroupsBitmap)
{
	if (not BinGroups)
	{
		return true;
	}

	TestGroupsBitmap.Clear();
	TestGroupIndices.Clear();
	TestGroupPriority = -1;

	const ml::bin::DrCalcClipVolumeListNode* BinRootIncludeNode = mm::Mem::Offset<ml::bin::DrCalcClipVolumeListNode>(BinData, BinData->IncludeNodesOffset);
	const ml::bin::DrCalcClipVolumeListNode* BinRootExcludeNode = mm::Mem::Offset<ml::bin::DrCalcClipVolumeListNode>(BinData, BinData->ExcludeNodesOffset);

	SearchIncludeVolumes(BinRootIncludeNode, InPosition, InRadius, InActiveGroupsBitmap);
	SearchExcludeVolumes(BinRootExcludeNode, InPosition, InRadius);

	bool bPass = true;

	for (uint16 TestGroupIndex : TestGroupIndices)
	{
		if (TestGroupsBitmap.Test(TestGroupIndex))
		{
			const ml::bin::DrCalcClipVolumeListGroup* BinGroup = &BinGroups[TestGroupIndex];

			bPass = (BinGroup->Flags & ml::bin::DrCalcClipVolumeListGroupFlag_CancelClip);
		}
	}

	return bPass;
}

void ml::DrCalcClipVolumeList::SearchTree(const ml::bin::DrCalcClipVolumeListNode* InBinNode, const mm::Vec3& InCameraPos, mm::Bitmap32& InActiveGroupsBitmap)
{
	if (not mm::Vec3::IsWithin(InCameraPos, InBinNode->BoundsMin, InBinNode->BoundsMax))
	{
		return;
	}

	for (uint32 i = 0; i < InBinNode->ChildNodeIndexCount; ++i)
	{
		uint16 ChildNodeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->ChildNodeIndicesOffset, i);

		SearchTree(&BinTreeNodes[ChildNodeIndex], InCameraPos, InActiveGroupsBitmap);
	}

	for (uint32 i = 0; i < InBinNode->VolumeIndexCount; ++i)
	{
		uint16 VolumeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->VolumeIndicesOffset, i);
		const ml::bin::DrCalcClipVolumeListVolume* BinVolume = &BinVolumes[VolumeIndex];

		if (InActiveGroupsBitmap.Test(BinVolume->GroupIndex))
		{
			continue;
		}

		const ml::bin::DrCalcClipVolumeListVolumeExt* BinVolumeExt = &BinVolumesExt[VolumeIndex];

		if (ml::DrManager::Get().IsPartIdHide(BinVolumeExt->PartId))
		{
			continue;
		}

		if (not CheckVolumeShape(BinVolume, InCameraPos))
		{
			continue;
		}

		InActiveGroupsBitmap.Set(BinVolume->GroupIndex);

		if (BinGroups)
		{
			const ml::bin::DrCalcClipVolumeListGroup* BinGroup = &BinGroups[BinVolume->GroupIndex];

			if (BinGroup->Flags & ml::bin::DrCalcClipVolumeListGroupFlag_ClipSeamBase)
			{
				Flags.Set(ml::DrCalcClipVolumeListFlag_ClipSeamBase);
			}

			if (BinGroup->Flags & ml::bin::DrCalcClipVolumeListGroupFlag_ClipSeamLow)
			{
				Flags.Set(ml::DrCalcClipVolumeListFlag_ClipSeamLow);
			}
		}
	}
}

void ml::DrCalcClipVolumeList::SearchIncludeVolumes(const ml::bin::DrCalcClipVolumeListNode* InBinNode, const mm::Vec3& InPosition, float InRadius, const mm::Bitmap32& InActiveGroupsBitmap)
{
	if (not mm::Vec3::IsWithin(InPosition, InBinNode->BoundsMin, InBinNode->BoundsMax))
	{
		return;
	}

	for (uint32 i = 0; i < InBinNode->ChildNodeIndexCount; ++i)
	{
		uint16 ChildNodeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->ChildNodeIndicesOffset, i);

		SearchIncludeVolumes(&BinTreeNodes[ChildNodeIndex], InPosition, InRadius, InActiveGroupsBitmap);
	}

	for (uint32 i = 0; i < InBinNode->VolumeIndexCount; ++i)
	{
		uint16 VolumeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->VolumeIndicesOffset, i);
		const ml::bin::DrCalcClipVolumeListVolume* BinVolume = &BinVolumes[VolumeIndex];
		uint16 GroupIndex = BinVolume->GroupIndex;

		if (not InActiveGroupsBitmap.Test(GroupIndex) or TestGroupsBitmap.Test(GroupIndex))
		{
			continue;
		}

		const ml::bin::DrCalcClipVolumeListVolumeExt* BinVolumeExt = &BinVolumesExt[VolumeIndex];

		if (ml::DrManager::Get().IsPartIdHide(BinVolumeExt->PartId))
		{
			continue;
		}

		const ml::bin::DrCalcClipVolumeListGroup* BinGroup = &BinGroups[GroupIndex];

		if (BinGroup->Flags & ml::bin::DrCalcClipVolumeListGroupFlag_NoInclude)
		{
			continue;
		}

		if (InRadius > BinGroup->MaxVolumeRadius)
		{
			continue;
		}

		if (BinGroup->Priority < TestGroupPriority)
		{
			continue;
		}

		if (not CheckVolumeShape(BinVolume, InPosition))
		{
			continue;
		}

		if (BinGroup->Priority > TestGroupPriority)
		{
			TestGroupIndices.Clear();
			TestGroupPriority = BinGroup->Priority;
		}

		if (not TestGroupIndices.IsFull())
		{
			TestGroupIndices.Add(GroupIndex);
			TestGroupsBitmap.Set(GroupIndex);
		}
	}
}

void ml::DrCalcClipVolumeList::SearchExcludeVolumes(const ml::bin::DrCalcClipVolumeListNode* InBinNode, const mm::Vec3& InPosition, float InRadius)
{
	if (not mm::Vec3::IsWithin(InPosition, InBinNode->BoundsMin, InBinNode->BoundsMax))
	{
		return;
	}

	for (uint32 i = 0; i < InBinNode->ChildNodeIndexCount; ++i)
	{
		uint16 ChildNodeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->ChildNodeIndicesOffset, i);

		SearchExcludeVolumes(&BinTreeNodes[ChildNodeIndex], InPosition, InRadius);
	}

	for (uint32 i = 0; i < InBinNode->VolumeIndexCount; ++i)
	{
		uint16 VolumeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->VolumeIndicesOffset, i);
		const ml::bin::DrCalcClipVolumeListVolume* BinVolume = &BinVolumes[VolumeIndex];
		uint16 GroupIndex = BinVolume->GroupIndex;

		if (TestGroupsBitmap.Test(GroupIndex))
		{
			const ml::bin::DrCalcClipVolumeListVolumeExt* BinVolumeExt = &BinVolumesExt[VolumeIndex];

			if (ml::DrManager::Get().IsPartIdHide(BinVolumeExt->PartId))
			{
				continue;
			}

			const ml::bin::DrCalcClipVolumeListGroup* BinGroup = &BinGroups[GroupIndex];

			if (InRadius > BinGroup->MaxVolumeRadius)
			{
				continue;
			}

			if (BinGroup->Priority < TestGroupPriority)
			{
				continue;
			}

			if (not CheckVolumeShape(BinVolume, InPosition))
			{
				continue;
			}

			if (TestGroupIndices.Contains(GroupIndex))
			{
				TestGroupsBitmap.Clear(GroupIndex);
			}
		}
	}
}

uint32 ml::DrCalcClipVolumeList::GetActiveGroupMax() const
{
	return ActiveGroupMax;
}

bool ml::DrCalcClipVolumeList::CheckVolumeShape(const ml::bin::DrCalcClipVolumeListVolume* InBinVolume, const mm::Vec3& InCameraPos)
{
	const void* BinShapeData = mm::Mem::Offset(BinData, InBinVolume->ShapeOffset);

	switch (InBinVolume->Type)
	{
		case ml::bin::DrCalcClipVolumeListVolumeType_Box:
			return CheckShape_Box(BinShapeData, InCameraPos);
		case ml::bin::DrCalcClipVolumeListVolumeType_Sphere:
			return CheckShape_Sphere(BinShapeData, InCameraPos);
		case ml::bin::DrCalcClipVolumeListVolumeType_Cylinder:
			return CheckShape_Cylinder(BinShapeData, InCameraPos);
		case ml::bin::DrCalcClipVolumeListVolumeType_BoxNoRot:
			return CheckShape_BoxNoRot(BinShapeData, InCameraPos);
		case ml::bin::DrCalcClipVolumeListVolumeType_CylinderNoRot:
			return CheckShape_CylinderNoRot(BinShapeData, InCameraPos);
		default:
			MM_UNREACHABLE();
	}

	return false;
}

bool ml::DrCalcClipVolumeList::CheckShape_Box(const void* InBinShapeData, const mm::Vec3& InCameraPos)
{
	const ml::bin::DrCalcClipVolumeListBox* BinBox = mm::Cast<ml::bin::DrCalcClipVolumeListBox>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinBox->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > BinBox->OuterRadiusSqr)
	{
		return false;
	}

	float XDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinBox->Rotation.m[0][0], BinBox->Rotation.m[1][0], BinBox->Rotation.m[2][0]));

	if (not mm::Math::IsWithin(XDist, -BinBox->Size.x, BinBox->Size.x))
	{
		return false;
	}

	float ZDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinBox->Rotation.m[0][2], BinBox->Rotation.m[1][2], BinBox->Rotation.m[2][2]));

	if (not mm::Math::IsWithin(ZDist, -BinBox->Size.z, BinBox->Size.z))
	{
		return false;
	}

	float YDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinBox->Rotation.m[0][1], BinBox->Rotation.m[1][1], BinBox->Rotation.m[2][1]));

	if (not mm::Math::IsWithin(YDist, -BinBox->Size.y, BinBox->Size.y))
	{
		return false;
	}

	return true;
}

bool ml::DrCalcClipVolumeList::CheckShape_Cylinder(const void* InBinShapeData, const mm::Vec3& InCameraPos)
{
	const ml::bin::DrCalcClipVolumeListCylinder* BinCylinder = mm::Cast<ml::bin::DrCalcClipVolumeListCylinder>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinCylinder->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > BinCylinder->OuterRadiusSqr)
	{
		return false;
	}

	float YDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinCylinder->Rotation.m[0][1], BinCylinder->Rotation.m[1][1], BinCylinder->Rotation.m[2][1]));

	if (not mm::Math::IsWithin(YDist, -BinCylinder->HalfHeight, BinCylinder->HalfHeight))
	{
		return false;
	}

	float XDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinCylinder->Rotation.m[0][0], BinCylinder->Rotation.m[1][0], BinCylinder->Rotation.m[2][0]));
	float ZDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinCylinder->Rotation.m[0][2], BinCylinder->Rotation.m[1][2], BinCylinder->Rotation.m[2][2]));

	if (mm::Vec2::LengthSqr(mm::Vec2(XDist, ZDist)) > BinCylinder->RadiusSqr)
	{
		return false;
	}

	return true;
}

bool ml::DrCalcClipVolumeList::CheckShape_Sphere(const void* InBinShapeData, const mm::Vec3& InCameraPos)
{
	const ml::bin::DrCalcClipVolumeListSphere* BinSphere = mm::Cast<ml::bin::DrCalcClipVolumeListSphere>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinSphere->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > BinSphere->RadiusSqr)
	{
		return false;
	}

	return true;
}

bool ml::DrCalcClipVolumeList::CheckShape_BoxNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos)
{
	const ml::bin::DrCalcClipVolumeListBoxNoRot* BinBox = mm::Cast<ml::bin::DrCalcClipVolumeListBoxNoRot>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinBox->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > BinBox->OuterRadiusSqr)
	{
		return false;
	}

	if (not mm::Math::IsWithin(CenterDist.X, -BinBox->Size.x, BinBox->Size.x))
	{
		return false;
	}

	if (not mm::Math::IsWithin(CenterDist.Z, -BinBox->Size.z, BinBox->Size.z))
	{
		return false;
	}

	if (not mm::Math::IsWithin(CenterDist.Y, -BinBox->Size.y, BinBox->Size.y))
	{
		return false;
	}

	return true;
}

bool ml::DrCalcClipVolumeList::CheckShape_CylinderNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos)
{
	const ml::bin::DrCalcClipVolumeListCylinderNoRot* BinCylinder = mm::Cast<ml::bin::DrCalcClipVolumeListCylinderNoRot>(InBinShapeData);

	float YDist = InCameraPos.Y - BinCylinder->Center.y;

	if (not mm::Math::IsWithin(YDist, -BinCylinder->HalfHeight, BinCylinder->HalfHeight))
	{
		return false;
	}

	float XDist = InCameraPos.X - BinCylinder->Center.x;
	float ZDist = InCameraPos.Z - BinCylinder->Center.z;

	if (mm::Vec2::LengthSqr(mm::Vec2(XDist, ZDist)) > BinCylinder->RadiusSqr)
	{
		return false;
	}

	return true;
}
