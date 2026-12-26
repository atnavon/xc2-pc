#pragma once

#include "ml.h"

#include "DrEnvVolumeBinary.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrEnvVolumePackFlag : uint8
{
	DrEnvVolumePackFlag_PendingReleaseEven,
	DrEnvVolumePackFlag_PendingReleaseOdd,
	DrEnvVolumePackFlag_Disabled,
	DrEnvVolumePackFlag_COUNT,
};

MM_ENUM_BITMAP(DrEnvVolumePackFlag, DrEnvVolumePackFlags);

struct DrEnvVolumeQueryResult
{
	int32 PrimaryPriority = -1;
	int32 SecondaryPriority = -1;
	uint32 BgmId = NO_INDEX;
	uint32 LayerId = 0;
	uint32 ReverbId = 0;
	uint32 CaveId = 0;
	uint32 AreaId = 0;
	uint32 PostParamId = 0;
	uint32 WindId = 0;
	ml::bin::DrEnvVolumeFlags Flags = ml::bin::DrEnvVolumeFlag_None;
};

class DrEnvVolumePack : public mm::NoCopy
{
public:
	explicit DrEnvVolumePack(ml::DrManager* InDrawManager, ml::DrEnvVolumeManager* InVolumeManager);
	~DrEnvVolumePack();
	void Initialize(const ml::bin::DrEnvVolumePackData* InBinData);
	void Release();
	bool IsRelease() const;
	bool IsReleaseAll() const;
	bool Query(ml::DrEnvVolumeQueryResult* OutResult, const mm::Vec3& InCameraPos, float InRange);
	bool TraverseTree(ml::DrEnvVolumeQueryResult* OutResult, const ml::bin::DrEnvVolumeTreeNode* InBinNode, const mm::Vec3& InCameraPos, float InRange);
	bool CheckVolumeShape(const ml::bin::DrEnvVolume* InBinVolume, const mm::Vec3& InCameraPos, float InRange);
	bool CheckShape_Box(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange);
	bool CheckShape_Cylinder(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange);
	bool CheckShape_Sphere(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange);
	bool CheckShape_BoxNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange);
	bool CheckShape_CylinderNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos, float InRange);
	const ml::bin::DrEnvPostParamData* GetBinPostParamData() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrEnvVolumePack);
	ml::DrManager* DrawManager = nullptr;
	ml::DrEnvVolumeManager* VolumeManager = nullptr;
	const ml::bin::DrEnvVolumePackData* BinData = nullptr;
	const ml::bin::DrEnvVolume* BinVolumes = nullptr;
	const ml::bin::DrEnvVolumeTreeNode* BinTreeNodes = nullptr;
	ml::DrEnvVolumePackFlags Flags;
};

MM_NAMESPACE_END()
