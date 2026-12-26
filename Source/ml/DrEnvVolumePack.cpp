#include "DrEnvVolumePack.h"

#include "DrEnvVolumeBinary.h"
#include "DrEnvVolumeManager.h"
#include "DrManager.h"

ml::DrEnvVolumePack::DrEnvVolumePack(ml::DrManager* InDrawManager, ml::DrEnvVolumeManager* InVolumeManager)
{
	DrawManager = InDrawManager;
	VolumeManager = InVolumeManager;
}

ml::DrEnvVolumePack::~DrEnvVolumePack()
{
}

void ml::DrEnvVolumePack::Initialize(const ml::bin::DrEnvVolumePackData* InBinData)
{
	BinData = InBinData;
	BinVolumes = mm::Mem::Offset<ml::bin::DrEnvVolume>(InBinData, InBinData->VolumesOffset);
	BinTreeNodes = mm::Mem::Offset<ml::bin::DrEnvVolumeTreeNode>(InBinData, InBinData->NodesOffset);

	MM_ASSERT(InBinData->Version == 10006);
}

void ml::DrEnvVolumePack::Release()
{
	Flags.Set(ml::DrEnvVolumePackFlag_PendingReleaseEven + ml::DrDblNext);
}

bool ml::DrEnvVolumePack::IsRelease() const
{
	return Flags.Test(ml::DrEnvVolumePackFlag_PendingReleaseEven + ml::DrDblNow);
}

bool ml::DrEnvVolumePack::IsReleaseAll() const
{
	return Flags.TestAny(ml::DrEnvVolumePackFlag_PendingReleaseEven, ml::DrEnvVolumePackFlag_PendingReleaseOdd);
}

bool ml::DrEnvVolumePack::Query(ml::DrEnvVolumeQueryResult* OutResult, const mm::Vec3& InCameraPos, float InRange)
{
	if (Flags.Test(ml::DrEnvVolumePackFlag_Disabled))
	{
		return false;
	}

	return TraverseTree(OutResult, BinTreeNodes, InCameraPos, InRange);
}

bool ml::DrEnvVolumePack::TraverseTree(ml::DrEnvVolumeQueryResult* OutResult, const ml::bin::DrEnvVolumeTreeNode* InBinNode, const mm::Vec3& InCameraPos, float InRange)
{
	if (not mm::Vec3::IsWithin(InCameraPos, InBinNode->BoundsMin, InBinNode->BoundsMax, InRange))
	{
		return false;
	}

	bool bAnyFound = false;

	for (uint32 i = 0; i < InBinNode->ChildNodeCount; ++i)
	{
		uint16 NodeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->ChildNodeIndicesOffset, i);

		bAnyFound |= TraverseTree(OutResult, &BinTreeNodes[NodeIndex], InCameraPos, InRange);
	}

	for (uint32 i = 0; i < InBinNode->VolumeCount; ++i)
	{
		uint16 VolumeIndex = *mm::Mem::Offset<uint16>(BinData, InBinNode->VolumeIndicesOffset, i);
		const ml::bin::DrEnvVolume* BinVolume = &BinVolumes[VolumeIndex];

		if (BinVolume->PrimaryPriority < OutResult->PrimaryPriority)
		{
			continue;
		}

		if ((BinVolume->PrimaryPriority == OutResult->PrimaryPriority) and BinVolume->SecondaryPriority < OutResult->SecondaryPriority)
		{
			continue;
		}

		if (DrawManager->IsPartIdHide(BinVolume->PartId))
		{
			continue;
		}

		if (not CheckVolumeShape(BinVolume, InCameraPos, InRange))
		{
			continue;
		}

		OutResult->PrimaryPriority = BinVolume->PrimaryPriority;
		OutResult->SecondaryPriority = BinVolume->SecondaryPriority;
		OutResult->Flags |= BinVolume->Flags;

		if (BinVolume->Flags & ml::bin::DrEnvVolumeFlag_Bgm)
		{
			OutResult->BgmId = BinVolume->BgmId;
		}

		OutResult->LayerId = BinVolume->LayerId;
		OutResult->ReverbId = BinVolume->ReverbId;
		OutResult->CaveId = BinVolume->CaveId;
		OutResult->AreaId = BinVolume->AreaId;
		OutResult->PostParamId = BinVolume->PostParamId;
		OutResult->WindId = 0;

		const ml::bin::DrEnvPostParamData* BinPostParamData = mm::Mem::Offset<ml::bin::DrEnvPostParamData>(BinData, BinData->PostParamDataOffset);
		uint32 Weather = VolumeManager->GetWeather();
		float DayTimeMinutes = VolumeManager->GetDayTime() * 1440.0f;

		const ml::bin::DrEnvPostParamGroup* BinGroup = mm::Mem::Offset<ml::bin::DrEnvPostParamGroup>(BinPostParamData, BinPostParamData->GroupsOffset, BinVolume->PostParamId);
		const ml::bin::DrEnvPostParamTimeInterval* BinBestWeatherGroup = nullptr;
		const ml::bin::DrEnvPostParamTimeInterval* BinLastWeatherGroup = nullptr;

		for (uint32 k = 0; k < BinGroup->TimeIntervalCount; ++k)
		{
			const ml::bin::DrEnvPostParamTimeInterval* BinWeatherGroup = mm::Mem::Offset<ml::bin::DrEnvPostParamTimeInterval>(BinPostParamData, BinPostParamData->TimeIntervalsOffset, BinGroup->FirstTimeIntervalIndex + k);

			if (mm::Bit::Test(BinWeatherGroup->WeatherBitmap, Weather))
			{
				if (not BinLastWeatherGroup or BinWeatherGroup->DayTimeStartMinutes >= BinLastWeatherGroup->DayTimeStartMinutes)
				{
					BinLastWeatherGroup = BinWeatherGroup;
				}

				if (BinWeatherGroup->DayTimeStartMinutes < DayTimeMinutes)
				{
					BinBestWeatherGroup = BinWeatherGroup;
				}
			}
		}

		if (not BinBestWeatherGroup)
		{
			BinBestWeatherGroup = BinLastWeatherGroup;
		}

		if (BinBestWeatherGroup)
		{
			OutResult->WindId = BinBestWeatherGroup->WindId;
		}

		bAnyFound = true;
	}

	return bAnyFound;
}

bool ml::DrEnvVolumePack::CheckVolumeShape(const ml::bin::DrEnvVolume* InBinVolume, const mm::Vec3& InCameraPos, float InRange)
{
	const void* BinShapeData = mm::Mem::Offset(BinData, InBinVolume->ShapeOffset);

	switch (InBinVolume->ShapeType)
	{
		case ml::bin::DrEnvVolumeShapeType_Box:
			return CheckShape_Box(BinShapeData, InCameraPos, InRange);
		case ml::bin::DrEnvVolumeShapeType_Sphere:
			return CheckShape_Sphere(BinShapeData, InCameraPos, InRange);
		case ml::bin::DrEnvVolumeShapeType_Cylinder:
			return CheckShape_Cylinder(BinShapeData, InCameraPos, InRange);
		case ml::bin::DrEnvVolumeShapeType_BoxNoRot:
			return CheckShape_BoxNoRot(BinShapeData, InCameraPos, InRange);
		case ml::bin::DrEnvVolumeShapeType_CylinderNoRot:
			return CheckShape_CylinderNoRot(BinShapeData, InCameraPos, InRange);
		default:
			MM_UNREACHABLE();
	}

	return false;
}

bool ml::DrEnvVolumePack::CheckShape_Box(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange)
{
	const ml::bin::DrEnvVolumeBox* BinBox = mm::Cast<ml::bin::DrEnvVolumeBox>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinBox->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > mm::Math::Sqr(BinBox->OuterRadius + InRange))
	{
		return false;
	}

	float XDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinBox->Rotation.m[0][0], BinBox->Rotation.m[1][0], BinBox->Rotation.m[2][0]));

	if (not mm::Math::IsWithin(XDist, -BinBox->Size.x - InRange, BinBox->Size.x + InRange))
	{
		return false;
	}

	float ZDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinBox->Rotation.m[0][2], BinBox->Rotation.m[1][2], BinBox->Rotation.m[2][2]));

	if (not mm::Math::IsWithin(ZDist, -BinBox->Size.z - InRange, BinBox->Size.z + InRange))
	{
		return false;
	}

	float YDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinBox->Rotation.m[0][1], BinBox->Rotation.m[1][1], BinBox->Rotation.m[2][1]));

	if (not mm::Math::IsWithin(YDist, -BinBox->Size.y - InRange, BinBox->Size.y + InRange))
	{
		return false;
	}

	return true;
}

bool ml::DrEnvVolumePack::CheckShape_Cylinder(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange)
{
	const ml::bin::DrEnvVolumeCylinder* BinCylinder = mm::Cast<ml::bin::DrEnvVolumeCylinder>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinCylinder->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > mm::Math::Sqr(BinCylinder->OuterRadius + InRange))
	{
		return false;
	}

	float YDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinCylinder->Rotation.m[0][1], BinCylinder->Rotation.m[1][1], BinCylinder->Rotation.m[2][1]));

	if (not mm::Math::IsWithin(YDist, -BinCylinder->HalfHeight - InRange, BinCylinder->HalfHeight + InRange))
	{
		return false;
	}

	float XDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinCylinder->Rotation.m[0][0], BinCylinder->Rotation.m[1][0], BinCylinder->Rotation.m[2][0]));
	float ZDist = mm::Vec3::Dot(CenterDist, mm::Vec3(BinCylinder->Rotation.m[0][2], BinCylinder->Rotation.m[1][2], BinCylinder->Rotation.m[2][2]));

	if (mm::Vec2::LengthSqr(mm::Vec2(XDist, ZDist)) > mm::Math::Sqr(BinCylinder->Radius + InRange))
	{
		return false;
	}

	return true;
}

bool ml::DrEnvVolumePack::CheckShape_Sphere(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange)
{
	const ml::bin::DrEnvVolumeSphere* BinSphere = mm::Cast<ml::bin::DrEnvVolumeSphere>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinSphere->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > mm::Math::Sqr(BinSphere->Radius + InRange))
	{
		return false;
	}

	return true;
}

bool ml::DrEnvVolumePack::CheckShape_BoxNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange)
{
	const ml::bin::DrEnvVolumeBoxNoRot* BinBox = mm::Cast<ml::bin::DrEnvVolumeBoxNoRot>(InBinShapeData);

	mm::Vec3 CenterDist = InCameraPos - BinBox->Center;

	if (mm::Vec3::LengthSqr(CenterDist) > mm::Math::Sqr(BinBox->OuterRadius + InRange))
	{
		return false;
	}

	if (not mm::Math::IsWithin(CenterDist.X, -BinBox->Size.x - InRange, BinBox->Size.x + InRange))
	{
		return false;
	}

	if (not mm::Math::IsWithin(CenterDist.Z, -BinBox->Size.z - InRange, BinBox->Size.z + InRange))
	{
		return false;
	}

	if (not mm::Math::IsWithin(CenterDist.Y, -BinBox->Size.y - InRange, BinBox->Size.y + InRange))
	{
		return false;
	}

	return true;
}

bool ml::DrEnvVolumePack::CheckShape_CylinderNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange)
{
	const ml::bin::DrEnvVolumeCylinderNoRot* BinCylinder = mm::Cast<ml::bin::DrEnvVolumeCylinderNoRot>(InBinShapeData);

	float YDist = InCameraPos.Y - BinCylinder->Center.y;

	if (not mm::Math::IsWithin(YDist, -BinCylinder->HalfHeight - InRange, BinCylinder->HalfHeight + InRange))
	{
		return false;
	}

	float XDist = InCameraPos.X - BinCylinder->Center.x;
	float ZDist = InCameraPos.Z - BinCylinder->Center.z;

	if (mm::Vec2::LengthSqr(mm::Vec2(XDist, ZDist)) > mm::Math::Sqr(BinCylinder->Radius + InRange))
	{
		return false;
	}

	return true;
}

const ml::bin::DrEnvPostParamData* ml::DrEnvVolumePack::GetBinPostParamData() const
{
	return mm::Mem::Offset<ml::bin::DrEnvPostParamData>(BinData, BinData->PostParamDataOffset);
}
