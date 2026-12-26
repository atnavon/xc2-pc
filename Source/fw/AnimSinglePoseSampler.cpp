#include "AnimSinglePoseSampler.h"

#include "anm/Binding.h"
#include "anm/Blender.h"
#include "anm/Control.h"
#include "anm/ExtraTrackBuffer.h"
#include "anm/ExtraTrackSlot.h"
#include "anm/Pose.h"
#include "anm/Skeleton.h"
#include "anm/Util.h"

fw::AnimSinglePoseSampler::AnimSinglePoseSampler()
{
}

fw::AnimSinglePoseSampler::~AnimSinglePoseSampler()
{
	Unbind();
}

void fw::AnimSinglePoseSampler::IAnimPoseSampler_Sample()
{
	anm::Util::SamplePose(Control, Pose, bLocalSpace);
	anm::Util::SampleExtraTrack(Control, ExtraTrackBuffer, ExtraTrackSlotIndex);
}

void fw::AnimSinglePoseSampler::Bind(anm::Control* InControl, anm::Pose* InPose, anm::ExtraTrackBuffer* InExtraTrackBuffer)
{
	Unbind();

	if (InControl->GetBinding()->GetBoneCount() == InPose->GetSkeleton()->GetBoneCount())
	{
		Control = InControl;
		Control->AddRef();

		Pose = InPose;
		Pose->AddRef();
	}

	if (InExtraTrackBuffer)
	{
		ExtraTrackSlotIndex = InExtraTrackBuffer->GetSkeleton()->GetExtraTrackSlotIndex(InExtraTrackBuffer->GetSlot()->GetName());

		if (ExtraTrackSlotIndex != NO_INDEX)
		{
			ExtraTrackBuffer = InExtraTrackBuffer;
			ExtraTrackBuffer->AddRef();
		}
	}
}

void fw::AnimSinglePoseSampler::Unbind()
{
	mm::SafeRelease(Control);
	mm::SafeRelease(Pose);
	mm::SafeRelease(ExtraTrackBuffer);

	ExtraTrackSlotIndex = NO_INDEX;
}

void fw::AnimSinglePoseSampler::SetLocalSpace(bool bInEnable)
{
	bLocalSpace = bInEnable;
}

bool fw::AnimSinglePoseSampler::IsBound() const
{
	return Control and Pose;
}
