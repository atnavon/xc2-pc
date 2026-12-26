#include "MirrorMapper.h"

#include "Binding.h"
#include "Pose.h"
#include "Skeleton.h"
#include "Transform.h"

anm::MirrorMapper::MirrorMapper(const anm::Skeleton* InSkeleton, const uint16* InBoneIndexTable, const mm::Quat& InAxis, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Skeleton = InSkeleton;
	Skeleton->AddRef();

	BoneIndexTable.Initialize(InMemHandle);
	BoneIndexTable.Resize(InSkeleton->GetBoneCount());
	mm::Mem::CopyN(BoneIndexTable.GetData(), InBoneIndexTable, BoneIndexTable.GetSize());

	BoneInvariants.Initialize(InMemHandle);
	BoneInvariants.Resize(InSkeleton->GetBoneCount() + 1);

	CalcBoneInvariants(InAxis);
}

anm::MirrorMapper::~MirrorMapper()
{
	mm::Release(Skeleton);
}

void anm::MirrorMapper::CalcBoneInvariants(const mm::Quat& InAxis)
{
	anm::Pose Pose(Skeleton, MemHandle);

	Pose.SetReferencePose();
	Pose.SyncMS();

	BoneInvariants[0] = InAxis;

	for (uint32 i = 0; i < BoneIndexTable.GetSize(); ++i)
	{
		if (BoneIndexTable[i] != NO_INDEX)
		{
			mm::Quat BoneRotation = Pose.GetRotationMS(i);
			mm::Quat MirrorBoneRotation = Pose.GetRotationMS(BoneIndexTable[i]);

			BoneInvariants[i + 1] = mm::Quat::Normalize(mm::Quat::Mul(MirrorBoneRotation, mm::Quat::Mul(InAxis, mm::Quat::Invert(BoneRotation))));
		}
	}
}

void anm::MirrorMapper::MirrorPose(const anm::Binding* InSourceBinding, const anm::Binding* InBinding, const anm::Transform* InSourceTransforms, anm::Transform* OutTransforms) const
{
	for (uint32 i = 0; i < InBinding->GetBoneCount(); ++i)
	{
		uint16 MirrorBoneIndex = BoneIndexTable[i];

		if (MirrorBoneIndex != NO_INDEX)
		{
			uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[i];
			mm::Quat Invariant = BoneInvariants[i + 1];
			mm::Quat ParentInvariant = BoneInvariants[ParentBoneIndex == NO_INDEX ? 0 : (ParentBoneIndex + 1)];

			OutTransforms[MirrorBoneIndex].Position = -mm::Quat::Rotate(ParentInvariant, InSourceTransforms[i].Position);
			OutTransforms[MirrorBoneIndex].Rotation = mm::Quat::Mul(mm::Quat::Mul(mm::Quat::Invert(Invariant), InSourceTransforms[i].Rotation), ParentInvariant);
			OutTransforms[MirrorBoneIndex].Scale = InSourceTransforms[i].Scale;
		}
		else
		{
			OutTransforms[i] = InSourceTransforms[i];
		}
	}
}

void anm::MirrorMapper::MirrorExtractMotion(const anm::Transform& InTransform, anm::Transform& OutTransform) const
{
	OutTransform.Position = -mm::Quat::Rotate(BoneInvariants[0], InTransform.Position);
	OutTransform.Rotation = mm::Quat::Mul(mm::Quat::Mul(mm::Quat::Invert(BoneInvariants[1]), InTransform.Rotation), BoneInvariants[0]);
	OutTransform.Scale = InTransform.Scale;
}

const anm::Skeleton* anm::MirrorMapper::GetSkeleton() const
{
	return Skeleton;
}

const mm::Vector<uint16>& anm::MirrorMapper::GetBoneIndexTable() const
{
	return BoneIndexTable;
}
