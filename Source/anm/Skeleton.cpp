#include "Skeleton.h"

#include "ExtraTrackBuffer.h"
#include "ExtraTrackSlot.h"

#include "mm/BinaryImporter.h"

anm::Skeleton* anm::Skeleton::Import(const void* InBinData)
{
	return mm::BinaryImporter::Import<anm::Skeleton>(InBinData, 'LEKS', 6);
}

anm::Skeleton::Skeleton(mm::BinarySerialize)
{
}

uint16 anm::Skeleton::GetBoneCount() const
{
	return Bones.GetSize();
}

uint16 anm::Skeleton::GetExtraTrackSlotCount() const
{
	return ExtraTrackSlots.GetSize();
}

uint16 anm::Skeleton::GetBoneIndex(const char* InName) const
{
	for (uint32 i = 0; i < Bones.GetSize(); ++i)
	{
		if (mm::String::Equals(Bones[i].Name, InName))
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint16 anm::Skeleton::GetMountIndex(const char* InName) const
{
	for (uint32 i = 0; i < MountNames.GetSize(); ++i)
	{
		if (mm::String::Equals(MountNames[i], InName))
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint16 anm::Skeleton::GetExtraTrackSlotIndex(const char* InName) const
{
	uint32 Index = ExtraTrackSlots.BinarySearch([InName](const anm::ExtraTrackSlot& IterSlot)
	{
		return mm::String::Compare(IterSlot.GetName(), InName);
	});

	return mm::IndexCast<uint16>(Index);
}

uint16 anm::Skeleton::GetBoneIndexFromLabel(uint32 InType, uint16 InIndex) const
{
	uint32 LabelIndex = Labels.BinarySearch([InType, InIndex](const anm::SkeletonLabel& IterLabel)
	{
		int32 TypeCompare = mm::Math::Compare(IterLabel.Type, InType);

		if (TypeCompare)
		{
			return TypeCompare;
		}

		return mm::Math::Compare(IterLabel.Index, InIndex);
	});

	if (LabelIndex == NO_INDEX)
	{
		return NO_INDEX;
	}

	return Labels[LabelIndex].BoneIndex;
}

const char* anm::Skeleton::GetBoneNameFromLabel(uint32 InType, uint16 InIndex) const
{
	uint16 BoneIndex = GetBoneIndexFromLabel(InType, InIndex);

	if (BoneIndex == NO_INDEX)
	{
		return nullptr;
	}

	return Bones[BoneIndex].Name;
}

const anm::ExtraTrackSlot* anm::Skeleton::GetExtraTrackSlot(uint32 InIndex) const
{
	return &ExtraTrackSlots[InIndex];
}

const mm::BinaryArray<uint16>& anm::Skeleton::GetParentBoneIndices() const
{
	return ParentBoneIndices;
}

const mm::BinaryArray<uint16>& anm::Skeleton::GetMountBoneIndices() const
{
	return MountBoneIndices;
}

const mm::BinaryArray<anm::SkeletonBone>& anm::Skeleton::GetBones() const
{
	return Bones;
}

const mm::BinaryArray<anm::Transform>& anm::Skeleton::GetBoneTransforms() const
{
	return BoneTransforms;
}

const mm::BinaryArray<anm::Transform>& anm::Skeleton::GetMountTransforms() const
{
	return MountTransforms;
}

const mm::BinaryArray<anm::ExtraTrackSlot>& anm::Skeleton::GetExtraTrackSlots() const
{
	return ExtraTrackSlots;
}
