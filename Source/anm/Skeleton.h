#pragma once

#include "anm.h"

#include "mm/BinaryArray.h"
#include "mm/BinaryRefObj.h"

MM_NAMESPACE(anm)

enum SkeletonBoneFlags : uint32
{
	SkeletonBoneFlag_None = 0x0,
	SkeletonBoneFlag_NoMirror = 0x1,
};

struct SkeletonBone
{
	const char* Name;
	MM_UNUSED_FIELD(uint32);
	anm::SkeletonBoneFlags Flags;
};

struct SkeletonLabel
{
	uint32 Type;
	uint16 Index;
	uint16 BoneIndex;
};

class Skeleton : public mm::BinaryRefObj
{
public:
	static anm::Skeleton* Import(const void* InBinData);

	explicit Skeleton(mm::BinarySerialize);
	uint16 GetBoneCount() const;
	uint16 GetExtraTrackSlotCount() const;
	uint16 GetBoneIndex(const char* InName) const;
	uint16 GetMountIndex(const char* InName) const;
	uint16 GetExtraTrackSlotIndex(const char* InName) const;
	uint16 GetBoneIndexFromLabel(uint32 InType, uint16 InIndex) const;
	const char* GetBoneNameFromLabel(uint32 InType, uint16 InIndex) const;
	const anm::ExtraTrackSlot* GetExtraTrackSlot(uint32 InIndex) const;
	const mm::BinaryArray<uint16>& GetParentBoneIndices() const;
	const mm::BinaryArray<uint16>& GetMountBoneIndices() const;
	const mm::BinaryArray<anm::SkeletonBone>& GetBones() const;
	const mm::BinaryArray<anm::Transform>& GetBoneTransforms() const;
	const mm::BinaryArray<anm::Transform>& GetMountTransforms() const;
	const mm::BinaryArray<anm::ExtraTrackSlot>& GetExtraTrackSlots() const;

private:
	const char* RootBoneName;
	mm::BinaryArray<uint16> ParentBoneIndices;
	mm::BinaryArray<anm::SkeletonBone> Bones;
	mm::BinaryArray<anm::Transform> BoneTransforms;
	mm::BinaryArray<anm::ExtraTrackSlot> ExtraTrackSlots;
	mm::BinaryArray<uint16> MountBoneIndices;
	mm::BinaryArray<const char*> MountNames;
	mm::BinaryArray<anm::Transform> MountTransforms;
	mm::BinaryArray<anm::SkeletonLabel> Labels;
};

MM_NAMESPACE_END()
