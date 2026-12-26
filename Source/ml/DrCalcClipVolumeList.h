#pragma once

#include "ml.h"

#include "mm/Bitmap.h"
#include "mm/InlineVector.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

enum DrCalcClipVolumeListFlag : uint8
{
	DrCalcClipVolumeListFlag_PendingReleaseEven,
	DrCalcClipVolumeListFlag_PendingReleaseOdd,
	DrCalcClipVolumeListFlag_ClipSeamBase,
	DrCalcClipVolumeListFlag_ClipSeamLow,
	DrCalcClipVolumeListFlag_COUNT,
};

MM_ENUM_BITMAP(DrCalcClipVolumeListFlag, DrCalcClipVolumeListFlags);

class DrCalcClipVolumeList : public mm::NoCopy
{
public:
	explicit DrCalcClipVolumeList(const void* InBinData);
	~DrCalcClipVolumeList();
	void Initialize(const ml::bin::DrCalcClipVolumeList* InBinData);
	void Finalize();
	void Update(const ml::DrCalcViewManager& InViewManager, mm::Bitmap32& InActiveGroupsBitmap);
	void Release();
	bool IsPendingRelease() const;
	bool IsClipSeamBase() const;
	bool IsClipSeamLow() const;
	bool ClipTest(const mm::Vec3& InPosition, float InRadius, const mm::Bitmap32& InActiveGroupsBitmap);
	void SearchTree(const ml::bin::DrCalcClipVolumeListNode* InBinNode, const mm::Vec3& InCameraPos, mm::Bitmap32& InActiveGroupsBitmap);
	void SearchIncludeVolumes(const ml::bin::DrCalcClipVolumeListNode* InBinNode, const mm::Vec3& InPosition, float InRadius, const mm::Bitmap32& InActiveGroupsBitmap);
	void SearchExcludeVolumes(const ml::bin::DrCalcClipVolumeListNode* InBinNode, const mm::Vec3& InPosition, float InRadius);
	uint32 GetActiveGroupMax() const;
	bool CheckVolumeShape(const ml::bin::DrCalcClipVolumeListVolume* InBinVolume, const mm::Vec3& InCameraPos);
	bool CheckShape_Box(const void* InBinShapeData, const mm::Vec3& InCameraPos);
	bool CheckShape_Cylinder(const void* InBinShapeData, const mm::Vec3& InCameraPos);
	bool CheckShape_Sphere(const void* InBinShapeData, const mm::Vec3& InCameraPos);
	bool CheckShape_BoxNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos);
	bool CheckShape_CylinderNoRot(const void* InBinShapeData, const mm::Vec3& InCameraPos);

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrCalcClipVolumeList);
	const ml::bin::DrCalcClipVolumeList* BinData = nullptr;
	const ml::bin::DrCalcClipVolumeListNode* BinTreeNodes = nullptr;
	const ml::bin::DrCalcClipVolumeListVolume* BinVolumes = nullptr;
	const ml::bin::DrCalcClipVolumeListVolumeExt* BinVolumesExt = nullptr;
	const ml::bin::DrCalcClipVolumeListGroup* BinGroups = nullptr;
	ml::DrCalcClipVolumeListFlags Flags;
	uint32 ActiveGroupMax = 0;
	mm::Bitmap32 TestGroupsBitmap;
	int16 TestGroupPriority = -1;
	mm::InlineVector<uint16, 8> TestGroupIndices;
};

MM_NAMESPACE_END()
