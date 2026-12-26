#include "RetargetMapper.h"

#include "ExtraTrackSlot.h"
#include "Skeleton.h"

anm::RetargetMapper::RetargetMapper(const anm::Skeleton* InSourceSkeleton, const anm::Skeleton* InTargetSkeleton, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	SourceSkeleton = InSourceSkeleton;
	SourceSkeleton->AddRef();

	TargetSkeleton = InTargetSkeleton;
	TargetSkeleton->AddRef();

	BoneIndexTable.Initialize(InMemHandle);
	BoneIndexTable.Resize(TargetSkeleton->GetBoneCount());
	BoneIndexTable[0] = 0;

	for (uint32 i = 1; i < BoneIndexTable.GetSize(); ++i)
	{
		uint16 Index = NO_INDEX;

		for (uint32 j = 0; j < SourceSkeleton->GetBoneCount(); ++j)
		{
			if (mm::String::Equals(TargetSkeleton->GetBones()[i].Name, SourceSkeleton->GetBones()[j].Name))
			{
				Index = j;

				break;
			}
		}

		BoneIndexTable[i] = Index;
	}

	ExtraTrackIndexTable.Initialize(InMemHandle);
	ExtraTrackIndexTable.Resize(TargetSkeleton->GetExtraTrackSlotCount());

	for (uint32 i = 0; i < ExtraTrackIndexTable.GetSize(); ++i)
	{
		const anm::ExtraTrackSlot& TargetExtraTrackSlot = TargetSkeleton->GetExtraTrackSlots()[i];

		ExtraTrackIndexTable[i].Initialize(InMemHandle);
		ExtraTrackIndexTable[i].Resize(TargetExtraTrackSlot.GetTrackCount());

		uint16 SourceExtraTrackSlotIndex = SourceSkeleton->GetExtraTrackSlotIndex(TargetExtraTrackSlot.GetName());

		if (SourceExtraTrackSlotIndex != NO_INDEX)
		{
			const anm::ExtraTrackSlot& SourceExtraTrackSlot = SourceSkeleton->GetExtraTrackSlots()[SourceExtraTrackSlotIndex];

			for (uint32 j = 0; j < ExtraTrackIndexTable[i].GetSize(); ++j)
			{
				ExtraTrackIndexTable[i][j] = SourceExtraTrackSlot.GetExtraTrackIndex(TargetExtraTrackSlot.GetTrackNames()[j]);
			}
		}
		else
		{
			for (uint32 j = 0; j < ExtraTrackIndexTable[i].GetSize(); ++j)
			{
				ExtraTrackIndexTable[i][j] = NO_INDEX;
			}
		}
	}
}

anm::RetargetMapper::~RetargetMapper()
{
	mm::Release(SourceSkeleton);
	mm::Release(TargetSkeleton);
}

const anm::Skeleton* anm::RetargetMapper::GetSourceSkeleton() const
{
	return SourceSkeleton;
}

const anm::Skeleton* anm::RetargetMapper::GetTargetSkeleton() const
{
	return TargetSkeleton;
}

const mm::Vector<uint16>& anm::RetargetMapper::GetBoneIndexTable() const
{
	return BoneIndexTable;
}

const mm::Vector<mm::Vector<uint16>>& anm::RetargetMapper::GetExtraTrackIndexTable() const
{
	return ExtraTrackIndexTable;
}
