#include "AnimPoseSampler.h"

#include "anm/Blender.h"
#include "anm/ExtraTrackBuffer.h"
#include "anm/ExtraTrackSlot.h"
#include "anm/Pose.h"
#include "anm/Skeleton.h"

fw::AnimPoseSampler::AnimPoseSampler()
{
}

fw::AnimPoseSampler::~AnimPoseSampler()
{
	Unbind();
}

void fw::AnimPoseSampler::IAnimPoseSampler_Sample()
{
	if (not Blender)
	{
		return;
	}

	if (bLocalSpace)
	{
		mm::Vector<anm::Transform>& Transforms = Pose->AccessSyncedPoseLS();

		Blender->SampleTracks(Transforms.GetSize(), Transforms.GetData());
		Pose->SyncMS();
	}
	else
	{
		mm::Vector<anm::Transform>& Transforms = Pose->AccessSyncedPoseMS();

		Blender->SampleTracksMS(Transforms.GetSize(), Transforms.GetData());
	}

	if (ExtraTrackBuffer)
	{
		mm::Vector<float>& TrackValues = ExtraTrackBuffer->AccessTrackValues();

		Blender->SampleExtraTracks(ExtraTrackSlotIndex, TrackValues.GetSize(), TrackValues.GetData());
	}
}

void fw::AnimPoseSampler::Bind(anm::Blender* InBlender, anm::Pose* InPose, anm::ExtraTrackBuffer* InExtraTrackBuffer)
{
	Unbind();

	Blender = InBlender;
	Blender->AddRef();

	Pose = InPose;
	Pose->AddRef();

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

void fw::AnimPoseSampler::Unbind()
{
	mm::SafeRelease(Blender);
	mm::SafeRelease(Pose);
	mm::SafeRelease(ExtraTrackBuffer);

	ExtraTrackSlotIndex = NO_INDEX;
}

void fw::AnimPoseSampler::SetLocalSpace(bool bInEnable)
{
	bLocalSpace = bInEnable;
}

bool fw::AnimPoseSampler::IsBound() const
{
	return Blender and Pose;
}
