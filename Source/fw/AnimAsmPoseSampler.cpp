#include "AnimAsmPoseSampler.h"

#include "anm/AsmControl.h"
#include "anm/ExtraTrackBuffer.h"
#include "anm/ExtraTrackSlot.h"
#include "anm/Pose.h"
#include "anm/Skeleton.h"

fw::AnimAsmPoseSampler::AnimAsmPoseSampler()
{
}

fw::AnimAsmPoseSampler::~AnimAsmPoseSampler()
{
	Unbind();
}

void fw::AnimAsmPoseSampler::IAnimPoseSampler_Sample()
{
	if (bPause)
	{
		return;
	}

	if (bLocalSpace)
	{
		mm::Vector<anm::Transform>& Transforms = Pose->AccessSyncedPoseLS();

		AsmControl->GetBlender()->SampleTracks(Transforms.GetSize(), Transforms.GetData());
		Pose->SyncMS();
	}
	else
	{
		mm::Vector<anm::Transform>& Transforms = Pose->AccessSyncedPoseMS();

		AsmControl->GetBlender()->SampleTracksMS(Transforms.GetSize(), Transforms.GetData());
	}

	if (ExtraTrackBuffer)
	{
		mm::Vector<float>& TrackValues = ExtraTrackBuffer->AccessTrackValues();

		AsmControl->GetBlender()->SampleExtraTracks(ExtraTrackSlotIndex, TrackValues.GetSize(), TrackValues.GetData());
	}
}

void fw::AnimAsmPoseSampler::Bind(anm::AsmControl* InAsmControl, anm::Pose* InPose, anm::ExtraTrackBuffer* InExtraTrackBuffer)
{
	Unbind();

	AsmControl = InAsmControl;
	AsmControl->AddRef();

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

void fw::AnimAsmPoseSampler::Unbind()
{
	mm::SafeRelease(AsmControl);
	mm::SafeRelease(Pose);
	mm::SafeRelease(ExtraTrackBuffer);

	ExtraTrackSlotIndex = NO_INDEX;
}

void fw::AnimAsmPoseSampler::SetLocalSpace(bool bInEnable)
{
	bLocalSpace = bInEnable;
}

void fw::AnimAsmPoseSampler::SetPause(bool bInEnable)
{
	bPause = bInEnable;
}

bool fw::AnimAsmPoseSampler::IsBound() const
{
	return AsmControl and Pose;
}
