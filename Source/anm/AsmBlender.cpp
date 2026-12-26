#include "AsmBlender.h"

#include "Animation.h"
#include "AsmClip.h"
#include "AsmClipData.h"
#include "AsmData.h"
#include "Blender.h"
#include "Control.h"
#include "Factory.h"
#include "ResAsmStateArray.h"
#include "Skeleton.h"
#include "Transform.h"
#include "Util.h"

anm::AsmBlender::AsmBlender()
{
}

anm::AsmBlender::~AsmBlender()
{
}

void anm::AsmBlender::Setup(const anm::AsmData* InAsmData, mm::MemHandle InMemHandle)
{
	Blender = anm::Factory::CreateBlender(InAsmData->GetSkeleton(), InMemHandle);
}

void anm::AsmBlender::Cleanup()
{
	mm::SafeRelease(Blender);

	Clips.Clear();
	bSampleExtraTracksOnly = false;
}

bool anm::AsmBlender::AddClip(anm::AsmClip* InClip)
{
	anm::Control* Control = InClip->GetControl();

	if (not Control)
	{
		return false;
	}

	if (not Blender->AddControl(Control))
	{
		return false;
	}

	Clips.Add(InClip);
	bSampleExtraTracksOnly = false;

	return true;
}

void anm::AsmBlender::RemoveClip(anm::AsmClip* InClip)
{
	anm::Control* Control = InClip->GetControl();

	if (Control)
	{
		if (Blender->RemoveControl(Control))
		{
			Clips.Remove(InClip);
		}
	}

	bSampleExtraTracksOnly = false;
}

void anm::AsmBlender::SampleTracks(uint32 InCount, anm::Transform* OutTransforms)
{
	if (Blender and not bSampleExtraTracksOnly)
	{
		Blender->SampleTracks(InCount, OutTransforms);
	}

	if (Clips.IsEmpty())
	{
		bSampleExtraTracksOnly = false;
	}
	else
	{
		bSampleExtraTracksOnly = true;

		for (anm::AsmClip* Clip : Clips)
		{
			if (not (Clip->GetClipData()->GetResClip()->Flags & anm::ResAsmClipFlag_ExtraTrackOnly))
			{
				bSampleExtraTracksOnly = false;

				break;
			}
		}
	}
}

void anm::AsmBlender::SampleTracksMS(uint32 InCount, anm::Transform* OutTransforms)
{
	if (Blender and not bSampleExtraTracksOnly)
	{
		Blender->SampleTracksMS(InCount, OutTransforms);
	}

	if (Clips.IsEmpty())
	{
		bSampleExtraTracksOnly = false;
	}
	else
	{
		bSampleExtraTracksOnly = true;

		for (anm::AsmClip* Clip : Clips)
		{
			if (not (Clip->GetClipData()->GetResClip()->Flags & anm::ResAsmClipFlag_ExtraTrackOnly))
			{
				bSampleExtraTracksOnly = false;

				break;
			}
		}
	}
}

void anm::AsmBlender::SampleExtraTracks(uint16 InSlotIndex, uint32 InCount, float* OutValues)
{
	if (Blender)
	{
		Blender->SampleExtraTracks(InSlotIndex, InCount, OutValues);

		anm::Util::ClampLimitExtraTrack(Blender->GetSkeleton()->GetExtraTrackSlot(InSlotIndex), InCount, OutValues);
	}
}

void anm::AsmBlender::GetDeltaExtractMotion(float InDeltaTime, anm::Transform& OutTransform)
{
	OutTransform.Position = mm::Vec3::Zero;
	OutTransform.Rotation = mm::Quat::Zero;
	OutTransform.Scale = mm::Vec3::Zero;

	float TotalWeight = 0.0f;
	bool bAnyValid = false;

	for (anm::AsmClip* Clip : Clips)
	{
		anm::Control* Control = Clip->GetControl();
		const anm::Binding* Binding = Control->GetBinding();
		float Weight = Control->GetWeight();

		if ((Weight > FLT_EPSILON and anm::Util::GetBlendMode(Binding) != anm::AnimationBlendMode_Add))
		{
			anm::Transform ClipTransform;

			if (anm::Util::CalcDeltaExtractMotion(Binding, Control->GetTime(), InDeltaTime * Control->GetSpeed(), Clip->GetClipData()->GetStartTime(), Clip->GetClipData()->GetDuration(), ClipTransform))
			{
				OutTransform.Position += ClipTransform.Position * Weight;
				OutTransform.Scale += ClipTransform.Scale * Weight;
				OutTransform.Rotation += mm::Quat::Shortest(ClipTransform.Rotation, OutTransform.Rotation) * Weight;

				TotalWeight += Weight;
				bAnyValid = true;
			}
		}
	}

	if (bAnyValid and TotalWeight > FLT_EPSILON)
	{
		OutTransform.Position = OutTransform.Position / TotalWeight;
		OutTransform.Scale = OutTransform.Scale / TotalWeight;
		OutTransform.Rotation = mm::Quat::Normalize(OutTransform.Rotation / TotalWeight);
	}
	else
	{
		OutTransform = anm::Transform::Identity;
	}
}
