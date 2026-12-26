#include "Pose.h"

#include "Skeleton.h"
#include "Transform.h"

anm::Pose::Pose(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Skeleton = InSkeleton;
	Skeleton->AddRef();

	uint32 BoneCount = Skeleton->GetBoneCount();

	TransformsLS.Initialize(InMemHandle, BoneCount);
	TransformsMS.Initialize(InMemHandle, BoneCount);
	DirtyBitmapLS.Initialize(InMemHandle, BoneCount);
	DirtyBitmapMS.Initialize(InMemHandle, BoneCount);
	ParentDirtyBitmap.Initialize(InMemHandle, BoneCount);

	TransformsLS.Resize(BoneCount);
	TransformsMS.Resize(BoneCount);
	DirtyBitmapLS.Set();
}

anm::Pose::~Pose()
{
	mm::Release(Skeleton);
}

void anm::Pose::SetReferencePose()
{
	mm::Mem::CopyN(TransformsLS.GetData(), Skeleton->GetBoneTransforms().GetData(), Skeleton->GetBoneCount());

	DirtyBitmapLS.Clear();
	DirtyBitmapMS.Set();

	Flags.Clear(anm::PoseFlag_SyncMS);
	Flags.Set(anm::PoseFlag_SyncLS);
}

void anm::Pose::SyncLS()
{
	if (Flags.Test(anm::PoseFlag_SyncLS))
	{
		return;
	}

	for (uint32 i = 0; i < Skeleton->GetBoneCount(); ++i)
	{
		if (not DirtyBitmapLS.Test(i))
		{
			continue;
		}

		MM_ASSERT(not DirtyBitmapMS.Test(i));

		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != NO_INDEX)
		{
			MM_ASSERT(not DirtyBitmapMS.Test(ParentBoneIndex));

			TransformsLS[i] = anm::Transform::Mul(anm::Transform::Invert(TransformsMS[ParentBoneIndex]), TransformsMS[i]);
		}
		else
		{
			TransformsLS[i] = TransformsMS[i];
		}

		DirtyBitmapLS.Clear(i);
	}

	Flags.Set(anm::PoseFlag_SyncLS);
}

void anm::Pose::SyncMS()
{
	if (Flags.Test(anm::PoseFlag_SyncMS))
	{
		return;
	}

	for (uint32 i = 0; i < Skeleton->GetBoneCount(); ++i)
	{
		if (not DirtyBitmapMS.Test(i))
		{
			continue;
		}

		MM_ASSERT(not DirtyBitmapLS.Test(i));

		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != NO_INDEX)
		{
			MM_ASSERT(not DirtyBitmapMS.Test(ParentBoneIndex));

			TransformsMS[i] = anm::Transform::Mul(TransformsMS[ParentBoneIndex], TransformsLS[i]);
		}
		else
		{
			TransformsMS[i] = TransformsLS[i];
		}

		DirtyBitmapMS.Clear(i);
	}

	Flags.Set(anm::PoseFlag_SyncMS);
}

void anm::Pose::CalcBoneLS(uint32 InBoneIndex)
{
	if (not DirtyBitmapLS.Test(InBoneIndex))
	{
		return;
	}

	MM_ASSERT(not DirtyBitmapMS.Test(InBoneIndex));

	uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[InBoneIndex];

	if (ParentBoneIndex != NO_INDEX)
	{
		TransformsLS[InBoneIndex] = anm::Transform::Mul(anm::Transform::Invert(GetBoneMS(ParentBoneIndex)), TransformsMS[InBoneIndex]);
	}
	else
	{
		TransformsLS[InBoneIndex] = TransformsMS[InBoneIndex];
	}

	DirtyBitmapLS.Clear(InBoneIndex);
}

void anm::Pose::CalcBoneMS(uint32 InBoneIndex)
{
	if (not DirtyBitmapMS.Test(InBoneIndex))
	{
		return;
	}

	MM_ASSERT(not DirtyBitmapLS.Test(InBoneIndex));

	uint32 FirstBoneIndex = InBoneIndex;

	if (DirtyBitmapMS.Test(InBoneIndex))
	{
		while (true)
		{
			uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[FirstBoneIndex];

			if (ParentBoneIndex != NO_INDEX)
			{
				ParentDirtyBitmap.Set(FirstBoneIndex);

				FirstBoneIndex = ParentBoneIndex;

				if (not DirtyBitmapMS.Test(FirstBoneIndex))
				{
					break;
				}
			}
			else
			{
				MM_ASSERT(not DirtyBitmapLS.Test(FirstBoneIndex));

				TransformsMS[FirstBoneIndex] = TransformsLS[FirstBoneIndex];
				DirtyBitmapMS.Clear(FirstBoneIndex);

				break;
			}
		}
	}

	MM_ASSERT(not DirtyBitmapMS.Test(FirstBoneIndex));

	for (uint32 i = FirstBoneIndex + 1; i <= InBoneIndex; ++i)
	{
		if (not ParentDirtyBitmap.Test(i))
		{
			continue;
		}

		MM_ASSERT(not DirtyBitmapLS.Test(i));

		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[i];

		MM_ASSERT(not DirtyBitmapMS.Test(ParentBoneIndex));

		TransformsMS[i] = anm::Transform::Mul(TransformsMS[ParentBoneIndex], TransformsLS[i]);
		ParentDirtyBitmap.Set(i, false);
		DirtyBitmapMS.Set(i, false);
	}
}

mm::Mat44 anm::Pose::CalcMatrixMS(uint32 InBoneIndex) const
{
	if (not Flags.Test(anm::PoseFlag_SyncMS))
	{
		return mm::Mat44::Identity;
	}

	return anm::Transform::Matrix(TransformsMS[InBoneIndex]);
}

void anm::Pose::MakeAllChildrenLS(uint32 InBoneIndex)
{
	ParentDirtyBitmap.Set(InBoneIndex, true);

	for (uint32 i = InBoneIndex + 1; i < Skeleton->GetBoneCount(); ++i)
	{
		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != NO_INDEX and ParentDirtyBitmap.Test(ParentBoneIndex))
		{
			CalcBoneLS(i);

			ParentDirtyBitmap.Set(i, true);
			Flags.Clear(anm::PoseFlag_SyncMS);
		}
	}

	for (uint32 i = InBoneIndex + 1; i < Skeleton->GetBoneCount(); ++i)
	{
		if (ParentDirtyBitmap.Test(i))
		{
			ParentDirtyBitmap.Set(i, false);
			DirtyBitmapMS.Set(i, true);
		}
	}

	ParentDirtyBitmap.Set(InBoneIndex, false);
}

void anm::Pose::MakeAllChildrenMS(uint32 InBoneIndex)
{
	for (uint32 i = InBoneIndex + 1; i < Skeleton->GetBoneCount(); ++i)
	{
		uint16 ParentBoneIndex = Skeleton->GetParentBoneIndices()[i];

		if (ParentBoneIndex != InBoneIndex)
		{
			continue;
		}

		CalcBoneMS(i);
		SetDirtyLS(i);
	}
}

anm::Transform& anm::Pose::AccessBoneLS(uint32 InBoneIndex)
{
	MakeAllChildrenLS(InBoneIndex);
	CalcBoneLS(InBoneIndex);
	SetDirtyMS(InBoneIndex);

	return TransformsLS[InBoneIndex];
}

anm::Transform& anm::Pose::AccessBoneMS(uint32 InBoneIndex, bool bInChildrenLocal)
{
	if (bInChildrenLocal)
	{
		MakeAllChildrenLS(InBoneIndex);
	}
	else
	{
		MakeAllChildrenMS(InBoneIndex);
	}

	CalcBoneMS(InBoneIndex);
	SetDirtyLS(InBoneIndex);

	return TransformsMS[InBoneIndex];
}

const anm::Transform& anm::Pose::GetBoneLS(uint32 InBoneIndex)
{
	CalcBoneLS(InBoneIndex);

	return TransformsLS[InBoneIndex];
}

const anm::Transform& anm::Pose::GetBoneMS(uint32 InBoneIndex)
{
	CalcBoneMS(InBoneIndex);

	return TransformsMS[InBoneIndex];
}

const mm::Vec3& anm::Pose::GetPositionLS(uint32 InBoneIndex)
{
	CalcBoneLS(InBoneIndex);

	return TransformsLS[InBoneIndex].Position;
}

const mm::Vec3& anm::Pose::GetPositionMS(uint32 InBoneIndex)
{
	CalcBoneMS(InBoneIndex);

	return TransformsMS[InBoneIndex].Position;
}

const mm::Quat& anm::Pose::GetRotationLS(uint32 InBoneIndex)
{
	CalcBoneLS(InBoneIndex);

	return TransformsLS[InBoneIndex].Rotation;
}

const mm::Quat& anm::Pose::GetRotationMS(uint32 InBoneIndex)
{
	CalcBoneMS(InBoneIndex);

	return TransformsMS[InBoneIndex].Rotation;
}

void anm::Pose::SetBoneLS(uint32 InBoneIndex, const anm::Transform& InTransform)
{
	MakeAllChildrenLS(InBoneIndex);

	TransformsLS[InBoneIndex] = InTransform;

	SetDirtyMS(InBoneIndex);
}

void anm::Pose::SetBoneMS(uint32 InBoneIndex, const anm::Transform& InTransform, bool bInChildrenLocal)
{
	if (bInChildrenLocal)
	{
		MakeAllChildrenLS(InBoneIndex);
	}
	else
	{
		MakeAllChildrenMS(InBoneIndex);
	}

	TransformsMS[InBoneIndex] = InTransform;

	SetDirtyLS(InBoneIndex);
}

void anm::Pose::SetPositionLS(uint32 InBoneIndex, const mm::Vec3& InPosition)
{
	MakeAllChildrenLS(InBoneIndex);

	TransformsLS[InBoneIndex].Position = InPosition;

	SetDirtyMS(InBoneIndex);
}

void anm::Pose::SetPositionMS(uint32 InBoneIndex, const mm::Vec3& InPosition, bool bInChildrenLocal)
{
	if (bInChildrenLocal)
	{
		MakeAllChildrenLS(InBoneIndex);
	}
	else
	{
		MakeAllChildrenMS(InBoneIndex);
	}

	TransformsMS[InBoneIndex].Position = InPosition;

	SetDirtyLS(InBoneIndex);
}

void anm::Pose::SetRotationLS(uint32 InBoneIndex, const mm::Quat& InRotation)
{
	MakeAllChildrenLS(InBoneIndex);

	TransformsLS[InBoneIndex].Rotation = InRotation;

	SetDirtyMS(InBoneIndex);
}

void anm::Pose::SetRotationMS(uint32 InBoneIndex, const mm::Quat& InRotation, bool bInChildrenLocal)
{
	if (bInChildrenLocal)
	{
		MakeAllChildrenLS(InBoneIndex);
	}
	else
	{
		MakeAllChildrenMS(InBoneIndex);
	}

	TransformsMS[InBoneIndex].Rotation = InRotation;

	SetDirtyLS(InBoneIndex);
}

void anm::Pose::SetDirtyLS(uint32 InBoneIndex)
{
	DirtyBitmapLS.Set(InBoneIndex, true);
	Flags.Clear(anm::PoseFlag_SyncLS);
}

void anm::Pose::SetDirtyMS(uint32 InBoneIndex)
{
	DirtyBitmapMS.Set(InBoneIndex, true);
	Flags.Clear(anm::PoseFlag_SyncMS);
}

mm::Vector<anm::Transform>& anm::Pose::AccessSyncedPoseLS()
{
	SyncLS();

	DirtyBitmapMS.Set();

	Flags.Clear(anm::PoseFlag_SyncMS);
	Flags.Set(anm::PoseFlag_SyncLS);

	return TransformsLS;
}

mm::Vector<anm::Transform>& anm::Pose::AccessSyncedPoseMS()
{
	SyncMS();

	DirtyBitmapLS.Set();

	Flags.Clear(anm::PoseFlag_SyncLS);
	Flags.Set(anm::PoseFlag_SyncMS);

	return TransformsMS;
}

const anm::Skeleton* anm::Pose::GetSkeleton() const
{
	return Skeleton;
}
