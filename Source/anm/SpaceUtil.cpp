#include "SpaceUtil.h"

#include "Animation.h"
#include "Binding.h"
#include "Skeleton.h"

bool anm::SpaceUtil::FillMissingReferencePoseLS(const anm::Binding* InBinding, const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms)
{
	if (InBinding->GetBoneCount() != InSkeleton->GetBoneCount())
	{
		return false;
	}

	for (uint32 i = 0; i < InBinding->GetBoneCount(); ++i)
	{
		uint16 BoneIndex = InBinding->GetBoneIndexTable()[i];

		if (BoneIndex == NO_INDEX)
		{
			InOutTransforms[i] = InSkeleton->GetBoneTransforms()[i];
		}
	}

	return true;
}

bool anm::SpaceUtil::FillMissingReferencePoseMS(const anm::Binding* InBinding, const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms)
{
	if (InBinding->GetBoneCount() != InSkeleton->GetBoneCount())
	{
		return false;
	}

	for (uint32 i = 0; i < InBinding->GetBoneCount(); ++i)
	{
		uint16 BoneIndex = InBinding->GetBoneIndexTable()[i];

		if (BoneIndex == NO_INDEX)
		{
			uint16 ParentBoneIndex = InSkeleton->GetParentBoneIndices()[i];

			if (ParentBoneIndex != NO_INDEX)
			{
				InOutTransforms[i] = anm::Transform::Mul(InOutTransforms[ParentBoneIndex], InSkeleton->GetBoneTransforms()[i]);
			}
			else
			{
				InOutTransforms[i] = InSkeleton->GetBoneTransforms()[i];
			}
		}
	}

	return true;
}

void anm::SpaceUtil::ConvertLSToMS(const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms)
{
	for (uint32 i = 0; i < InSkeleton->GetBoneCount(); ++i)
	{
		uint16 ParentBoneIndex = InSkeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != NO_INDEX)
		{
			InOutTransforms[i] = anm::Transform::Mul(InOutTransforms[ParentBoneIndex], InOutTransforms[i]);
		}
	}
}

void anm::SpaceUtil::ConvertMSToLS(const anm::Skeleton* InSkeleton, anm::Transform* InOutTransforms)
{
	for (uint32 i = InSkeleton->GetBoneCount() - 1; i >= 1; --i)
	{
		uint16 ParentBoneIndex = InSkeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != NO_INDEX)
		{
			InOutTransforms[i] = anm::Transform::Mul(anm::Transform::Invert(InOutTransforms[ParentBoneIndex]), InOutTransforms[i]);
		}
	}
}

void anm::SpaceUtil::ConvertLSToMSPartial(const anm::Skeleton* InSkeleton, const bool* bInPartialTable, anm::Transform* InOutTransforms)
{
	for (uint32 i = 0; i < InSkeleton->GetBoneCount(); ++i)
	{
		if (not bInPartialTable[i])
		{
			continue;
		}

		uint16 ParentBoneIndex = InSkeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != NO_INDEX)
		{
			InOutTransforms[i] = anm::Transform::Mul(InOutTransforms[ParentBoneIndex], InOutTransforms[i]);
		}
	}
}

void anm::SpaceUtil::ConvertMSToLSPartial(const anm::Skeleton* InSkeleton, const bool* bInPartialTable, anm::Transform* InOutTransforms)
{
	for (uint32 i = InSkeleton->GetBoneCount() - 1; i >= 1; --i)
	{
		if (not bInPartialTable[i])
		{
			continue;
		}

		uint16 ParentBoneIndex = InSkeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != NO_INDEX)
		{
			InOutTransforms[i] = anm::Transform::Mul(anm::Transform::Invert(InOutTransforms[ParentBoneIndex]), InOutTransforms[i]);
		}
	}
}
