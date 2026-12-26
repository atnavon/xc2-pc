#include "Blender.h"

#include "Animation.h"
#include "Binding.h"
#include "BlendUtil.h"
#include "Control.h"
#include "ExtraTrackAnimation.h"
#include "ExtraTrackBuffer.h"
#include "ExtraTrackSlot.h"
#include "Skeleton.h"
#include "SpaceUtil.h"
#include "Transform.h"
#include "Util.h"

anm::Blender::Blender(const anm::Skeleton* InSkeleton, mm::MemHandle InMemHandle)
	: mm::BinaryRefObj(InMemHandle)
{
	Skeleton = InSkeleton;
	Skeleton->AddRef();

	Controls.Initialize(InMemHandle, 8);

	uint32 BoneCount = InSkeleton->GetBoneCount();
	uint32 ExtraTrackCount = 0;

	for (const anm::ExtraTrackSlot& ExtraTrackSlot : InSkeleton->GetExtraTrackSlots())
	{
		ExtraTrackCount = mm::Math::Max(ExtraTrackCount, ExtraTrackSlot.GetTrackCount());
	}

	BlendWeights.Initialize(InMemHandle);
	BlendTransforms.Initialize(InMemHandle);
	BlendExtraValues.Initialize(InMemHandle);
	BlendAddBones.Initialize(InMemHandle);

	BlendWeights.Resize(mm::Math::Max(BoneCount, ExtraTrackCount));
	BlendTransforms.Resize(BoneCount);
	BlendExtraValues.Resize(ExtraTrackCount);
	BlendAddBones.Resize(BoneCount);
}

anm::Blender::~Blender()
{
	for (anm::Control* Control : Controls)
	{
		Control->Release();
	}

	Controls.Clear();

	mm::Release(Skeleton);
}

void anm::Blender::Update(float InDeltaTime)
{
	for (anm::Control* Control : Controls)
	{
		Control->Update(InDeltaTime);
	}
}

bool anm::Blender::AddControl(anm::Control* InControl)
{
	MM_ASSERT(InControl);

	if (InControl->GetBinding()->GetBoneCount() != Skeleton->GetBoneCount())
	{
		return false;
	}

	InControl->AddRef();

	Controls.Add(InControl);

	return true;
}

bool anm::Blender::RemoveControl(anm::Control* InControl)
{
	if (not Controls.Remove(InControl))
	{
		return false;
	}

	InControl->Release();

	return true;
}

void anm::Blender::SampleTracks(uint32 InCount, anm::Transform* OutTransforms)
{
	if (InCount != Skeleton->GetBoneCount())
	{
		return;
	}

	const mm::BinaryArray<anm::Transform>& BoneTransforms = Skeleton->GetBoneTransforms();

	if (Controls.IsEmpty())
	{
		for (uint32 i = 0; i < InCount; ++i)
		{
			OutTransforms[i] = BoneTransforms[i];
		}
	}
	else
	{
		mm::Mem::ZeroN(OutTransforms, InCount);
		mm::Mem::ZeroN(BlendWeights.GetData(), BlendWeights.GetSize());

		for (anm::Control* Control : Controls)
		{
			const anm::Binding* Binding = Control->GetBinding();
			const anm::Animation* Animation = Binding->GetAnimation();

			if (Animation->GetBlendMode() != anm::AnimationBlendMode_Blend)
			{
				continue;
			}

			if (Animation->GetType() == anm::AnimationType_Empty)
			{
				continue;
			}

			float Weight = Control->GetWeight();

			if (Weight < FLT_EPSILON)
			{
				continue;
			}

			if (Animation->GetSpaceMode() == anm::AnimationSpaceMode_Local)
			{
				Control->SampleTracks(BlendTransforms.GetSize(), BlendTransforms.GetData());

				anm::BlendUtil::BlendPose(BlendTransforms.GetSize(), Weight, BlendTransforms.GetData(), Control->GetBoneWeights(), OutTransforms, BlendWeights.GetData());
			}
			else if (Animation->GetSpaceMode() == anm::AnimationSpaceMode_Model)
			{
				Control->SampleTracks(BlendTransforms.GetSize(), BlendTransforms.GetData());

				anm::SpaceUtil::FillMissingReferencePoseMS(Binding, Skeleton, BlendTransforms.GetData());
				anm::SpaceUtil::ConvertMSToLS(Skeleton, BlendTransforms.GetData());

				anm::BlendUtil::BlendPose(BlendTransforms.GetSize(), Weight, BlendTransforms.GetData(), Control->GetBoneWeights(), OutTransforms, BlendWeights.GetData());
			}
		}

		anm::BlendUtil::NormalizePose(Skeleton, BlendWeights.GetData(), OutTransforms);

		for (anm::Control* Control : Controls)
		{
			const anm::Binding* Binding = Control->GetBinding();
			const anm::Animation* Animation = Binding->GetAnimation();

			if (Animation->GetBlendMode() != anm::AnimationBlendMode_Add)
			{
				continue;
			}

			float Weight = Control->GetWeight();

			if (Weight < FLT_EPSILON)
			{
				continue;
			}

			if (Animation->GetSpaceMode() == anm::AnimationSpaceMode_Local)
			{
				Control->SampleTracks(BlendTransforms.GetSize(), BlendTransforms.GetData());

				anm::BlendUtil::BlendAddPose(BlendTransforms.GetSize(), Weight, BlendTransforms.GetData(), Control->GetBoneWeights(), OutTransforms);
			}
		}
	}
}

void anm::Blender::SampleTracksMS(uint32 InCount, anm::Transform* OutTransforms)
{
	if (InCount != Skeleton->GetBoneCount())
	{
		return;
	}

	const mm::BinaryArray<uint16>& ParentBoneIndices = Skeleton->GetParentBoneIndices();
	const mm::BinaryArray<anm::Transform>& BoneTransforms = Skeleton->GetBoneTransforms();

	if (Controls.IsEmpty())
	{
		for (uint32 i = 0; i < InCount; ++i)
		{
			uint16 ParentBoneIndex = ParentBoneIndices[i];

			if (ParentBoneIndex != NO_INDEX)
			{
				OutTransforms[i] = anm::Transform::Mul(OutTransforms[ParentBoneIndex], BoneTransforms[i]);
			}
			else
			{
				OutTransforms[i] = BoneTransforms[i];
			}
		}
	}
	else
	{
		mm::Mem::ZeroN(OutTransforms, InCount);
		mm::Mem::ZeroN(BlendWeights.GetData(), BlendWeights.GetSize());
		mm::Mem::ZeroN(BlendAddBones.GetData(), BlendAddBones.GetSize());

		for (anm::Control* Control : Controls)
		{
			const anm::Binding* Binding = Control->GetBinding();
			const anm::Animation* Animation = Binding->GetAnimation();

			if (Animation->GetBlendMode() != anm::AnimationBlendMode_Blend)
			{
				continue;
			}

			if (Animation->GetType() == anm::AnimationType_Empty)
			{
				continue;
			}

			float Weight = Control->GetWeight();

			if (Weight < FLT_EPSILON)
			{
				continue;
			}

			if (Animation->GetSpaceMode() == anm::AnimationSpaceMode_Local)
			{
				Control->SampleTracks(BlendTransforms.GetSize(), BlendTransforms.GetData());

				anm::SpaceUtil::FillMissingReferencePoseLS(Binding, Skeleton, BlendTransforms.GetData());
				anm::SpaceUtil::ConvertLSToMS(Skeleton, BlendTransforms.GetData());

				anm::BlendUtil::BlendPose(BlendTransforms.GetSize(), Weight, BlendTransforms.GetData(), Control->GetBoneWeights(), OutTransforms, BlendWeights.GetData());
			}
			else if (Animation->GetSpaceMode() == anm::AnimationSpaceMode_Model)
			{
				Control->SampleTracks(BlendTransforms.GetSize(), BlendTransforms.GetData());

				anm::BlendUtil::BlendPose(BlendTransforms.GetSize(), Weight, BlendTransforms.GetData(), Control->GetBoneWeights(), OutTransforms, BlendWeights.GetData());
			}
		}

		anm::BlendUtil::NormalizePoseMS(Skeleton, BlendWeights.GetData(), OutTransforms);

		for (anm::Control* Control : Controls)
		{
			const anm::Binding* Binding = Control->GetBinding();
			const anm::Animation* Animation = Binding->GetAnimation();

			if (Animation->GetBlendMode() != anm::AnimationBlendMode_Add)
			{
				continue;
			}

			float Weight = Control->GetWeight();

			if (Weight < FLT_EPSILON)
			{
				continue;
			}

			for (uint32 i = 0; i < InCount; ++i)
			{
				uint16 ParentBoneIndex = ParentBoneIndices[i];

				if (ParentBoneIndex != NO_INDEX)
				{
					if (Control->GetBoneWeights()[ParentBoneIndex] != 0.0f or BlendAddBones[ParentBoneIndex])
					{
						BlendAddBones[i] = true;
					}
				}
			}
		}

		anm::SpaceUtil::ConvertMSToLSPartial(Skeleton, BlendAddBones.GetData(), OutTransforms);

		for (anm::Control* Control : Controls)
		{
			const anm::Binding* Binding = Control->GetBinding();
			const anm::Animation* Animation = Binding->GetAnimation();

			if (Animation->GetBlendMode() != anm::AnimationBlendMode_Add)
			{
				continue;
			}

			float Weight = Control->GetWeight();

			if (Weight < FLT_EPSILON)
			{
				continue;
			}

			if (Animation->GetSpaceMode() == anm::AnimationSpaceMode_Local)
			{
				Control->SampleTracks(BlendTransforms.GetSize(), BlendTransforms.GetData());

				anm::BlendUtil::BlendAddPose(BlendTransforms.GetSize(), Weight, BlendTransforms.GetData(), Control->GetBoneWeights(), OutTransforms);
			}
		}

		anm::SpaceUtil::ConvertLSToMSPartial(Skeleton, BlendAddBones.GetData(), OutTransforms);
	}
}

void anm::Blender::SampleExtraTracks(uint16 InSlotIndex, uint32 InCount, float* OutValues)
{
	const anm::ExtraTrackSlot* Slot = Skeleton->GetExtraTrackSlot(InSlotIndex);

	mm::Mem::ZeroN(OutValues, InCount);
	mm::Mem::ZeroN(BlendWeights.GetData(), BlendWeights.GetSize());

	for (anm::Control* Control : Controls)
	{
		float Weight = Control->GetWeight();

		if (Weight < FLT_EPSILON)
		{
			continue;
		}

		const anm::Binding* Binding = Control->GetBinding();

		if (InSlotIndex >= Binding->GetExtraTrackSlotCount())
		{
			continue;
		}

		const anm::ExtraTrackSlotBinding* ExtraTrackSlotBinding = Binding->GetExtraTrackSlotBinding(InSlotIndex);

		if (not ExtraTrackSlotBinding->Animation)
		{
			continue;
		}

		if (ExtraTrackSlotBinding->Animation->GetBlendMode() != anm::AnimationBlendMode_Blend)
		{
			continue;
		}

		if (ExtraTrackSlotBinding->Animation->GetType() == anm::AnimationType_Empty)
		{
			continue;
		}

		if (not Control->SampleExtraTracks(InSlotIndex, InCount, BlendExtraValues.GetData()))
		{
			continue;
		}

		anm::BlendUtil::BlendExtraTracks(InCount, Weight, ExtraTrackSlotBinding->TrackIndexTable.GetData(), BlendExtraValues.GetData(), OutValues, BlendWeights.GetData());
	}

	anm::BlendUtil::NormalizeExtraTracks(InCount, Slot->GetTrackValues().GetData(), BlendWeights.GetData(), OutValues);

	for (anm::Control* Control : Controls)
	{
		float Weight = Control->GetWeight();

		if (Weight < FLT_EPSILON)
		{
			continue;
		}

		const anm::Binding* Binding = Control->GetBinding();

		if (InSlotIndex >= Binding->GetExtraTrackSlotCount())
		{
			continue;
		}

		const anm::ExtraTrackSlotBinding* ExtraTrackSlotBinding = Binding->GetExtraTrackSlotBinding(InSlotIndex);

		if (not ExtraTrackSlotBinding->Animation)
		{
			continue;
		}

		if (ExtraTrackSlotBinding->Animation->GetBlendMode() != anm::AnimationBlendMode_Add)
		{
			continue;
		}

		if (ExtraTrackSlotBinding->Animation->GetType() == anm::AnimationType_Empty)
		{
			continue;
		}

		if (not Control->SampleExtraTracks(InSlotIndex, InCount, BlendExtraValues.GetData()))
		{
			continue;
		}

		anm::BlendUtil::BlendAddExtraTracks(InCount, Weight, ExtraTrackSlotBinding->TrackIndexTable.GetData(), BlendExtraValues.GetData(), OutValues);
	}

	anm::Util::ClampLimitExtraTrack(Slot, InCount, OutValues);
}

const anm::Skeleton* anm::Blender::GetSkeleton() const
{
	return Skeleton;
}
