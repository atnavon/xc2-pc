#include "AnimPoseModifier.h"

#include "ModelObj.h"
#include "ReferenceFrame.h"

#include "anm/ExtraTrackBuffer.h"
#include "anm/ExtraTrackSlot.h"
#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Transform.h"

#include "ml/SceneAccEtcParams.h"
#include "ml/SceneAccNode.h"

fw::AnimPoseModifier::AnimPoseModifier()
{
}

fw::AnimPoseModifier::~AnimPoseModifier()
{
	Unbind();
}

void fw::AnimPoseModifier::IAnimPoseModifier_Apply()
{
	Pose->SyncMS();

	ml::SceneAccNode NodeAcc(ModelObj->GetSceneObj());
	mm::Mat44* BoneMatrices = NodeAcc.GetNodeMatrixPtr(0);

	for (uint32 i = 0; i < BoneIndices.GetSize(); ++i)
	{
		uint16 BoneIndex = BoneIndices[i];

		if (BoneIndex != NO_INDEX and BoneIndex >= 1)
		{
			BoneMatrices[i] = Pose->CalcMatrixMS(BoneIndex);
		}
	}

	for (uint32 i = 0; i < BoneFrames.GetSize(); ++i)
	{
		const fw::AnimPoseBoneFrame& BoneFrame = BoneFrames[i];
		const anm::Transform& BoneTransform = Pose->GetBoneMS(BoneFrame.BoneIndex);

		BoneFrame.Frame->SetLocalTransform(fw::Transform(BoneTransform.Position * ModelObj->GetScale(), BoneTransform.Rotation));
		BoneFrame.Frame->SetScale(BoneTransform.Scale);
	}

	if (ExtraTrackBuffer)
	{
		ml::SceneAccEtcParams EtcParamsAcc(ModelObj->GetSceneObj());

		for (uint32 i = 0; i < ExtraTrackIndices.GetSize(); ++i)
		{
			uint16 ExtraTrackIndex = ExtraTrackIndices[i];

			if (ExtraTrackIndex != NO_INDEX)
			{
				EtcParamsAcc.SetValue(i, ExtraTrackBuffer->GetTrackValues()[ExtraTrackIndex]);
			}
		}
	}
}

void fw::AnimPoseModifier::Bind(anm::Pose* InPose, fw::ModelObj* InModelObj, anm::ExtraTrackBuffer* InExtraTrackBuffer, mm::MemHandle InMemHandle)
{
	Unbind();

	Pose = InPose;
	Pose->AddRef();

	ModelObj = InModelObj;
	ModelObj->AddRef();

	ml::SceneAccNode NodeAcc(ModelObj->GetSceneObj());
	uint32 NodeCount = NodeAcc.GetNodeCount();

	BoneIndices.Initialize(InMemHandle);
	BoneIndices.Resize(NodeCount);

	const anm::Skeleton* Skeleton = InPose->GetSkeleton();

	for (uint32 i = 0; i < NodeCount; ++i)
	{
		uint16 BoneIndex = NO_INDEX;

		if (const char* BoneName = NodeAcc.GetNodeBoneName(i))
		{
			for (uint32 j = 0; j < Skeleton->GetBoneCount(); ++j)
			{
				if (mm::String::Equals(BoneName, Skeleton->GetBones()[j].Name))
				{
					BoneIndex = j;

					break;
				}
			}
		}

		BoneIndices[i] = BoneIndex;
	}

	if (InExtraTrackBuffer)
	{
		ExtraTrackBuffer = InExtraTrackBuffer;
		ExtraTrackBuffer->AddRef();

		ml::SceneAccEtcParams EtcParamsAcc(ModelObj->GetSceneObj());
		uint32 EtcParamsCount = EtcParamsAcc.GetCount();

		ExtraTrackIndices.Initialize(InMemHandle);
		ExtraTrackIndices.Resize(EtcParamsCount);

		const anm::ExtraTrackSlot* Slot = ExtraTrackBuffer->GetSlot();

		for (uint32 i = 0; i < EtcParamsCount; ++i)
		{
			ExtraTrackIndices[i] = Slot->GetExtraTrackIndex(EtcParamsAcc.GetName(i));
		}
	}
}

void fw::AnimPoseModifier::Unbind()
{
	mm::SafeRelease(Pose);
	mm::SafeRelease(ModelObj);

	BoneIndices.Clear();
	BoneFrames.Clear();

	mm::SafeRelease(ExtraTrackBuffer);

	ExtraTrackIndices.Clear();
}

bool fw::AnimPoseModifier::IsBound() const
{
	return Pose and ModelObj;
}

void fw::AnimPoseModifier::BindBoneFrame(uint16 InBoneIndex, fw::ReferenceFrame* InFrame)
{
	fw::AnimPoseBoneFrame& BoneFrame = BoneFrames.Add();

	BoneFrame.BoneIndex = InBoneIndex;
	BoneFrame.Frame = InFrame;

	if (InFrame)
	{
		InFrame->SetScale(mm::Vec3::One);
	}
}

void fw::AnimPoseModifier::UnbindBoneFrame(fw::ReferenceFrame* InFrame)
{
	for (auto Iter = BoneFrames.Iter(); Iter; ++Iter)
	{
		const fw::AnimPoseBoneFrame& BoneFrame = *Iter;

		if (BoneFrame.Frame == InFrame)
		{
			Iter.RemoveCurrent();

			break;
		}
	}
}
