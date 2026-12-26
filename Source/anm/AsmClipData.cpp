#include "AsmClipData.h"

#include "Animation.h"
#include "Binding.h"
#include "Factory.h"
#include "IResResolver.h"
#include "MirrorMapper.h"
#include "ResAsmStateArray.h"
#include "RetargetMapper.h"
#include "Util.h"

anm::AsmClipData::AsmClipData()
{
}

anm::AsmClipData::~AsmClipData()
{
}

void anm::AsmClipData::Setup(const anm::ResAsmClip* InResClip, anm::IResResolver* InResolver, mm::MemHandle InMemHandle)
{
	ResClip = InResClip;
	Binding = InResolver->ImportBinding(InResClip->AnimationFileName, InResClip->AnimationPackIndex);

	if (Binding)
	{
		if (InResClip->Flags & anm::ResAsmClipFlag_Retarget)
		{
			if (anm::RetargetMapper* RetargetMapper = InResolver->GetRetargetMapper())
			{
				Binding = anm::Factory::CreateRetargetAnimation(Binding, RetargetMapper, InMemHandle);
			}
		}

		if (InResClip->Flags & anm::ResAsmClipFlag_Mirror)
		{
			if (anm::MirrorMapper* MirrorMapper = InResolver->GetMirrorMapper())
			{
				Binding = anm::Factory::CreateMirrorAnimation(Binding, MirrorMapper, InMemHandle);
			}
		}
	}

	if (not Binding)
	{
		Binding = anm::Factory::CreateReferencePoseAnimation(InResolver->GetSkeleton(), InMemHandle);
	}

	if (Binding and InResClip->TimeMin < 0.0f)
	{
		StartTime = anm::Util::GetDuration(Binding);
	}
	else
	{
		StartTime = InResClip->TimeMin;
	}

	if (Binding and InResClip->TimeMax < 0.0f)
	{
		Duration = anm::Util::GetDuration(Binding) - StartTime;
	}
	else
	{
		Duration = InResClip->TimeMax - StartTime;
	}

	for (uint32 i = 0; i < anm::NOTIFY_LAYER_MAX; ++i)
	{
		FrameNotifies[i].Initialize(InMemHandle);
	}

	if (Binding)
	{
		const anm::Animation* Animation = Binding->GetAnimation();

		FrameNotifies[0].Expand(Animation->GetNotifies().GetSize());

		for (const anm::Notify& Notify : Animation->GetNotifies())
		{
			anm::AsmFrameNotify& FrameNotify = FrameNotifies[0].Add();

			FrameNotify.Time = Notify.Frame * Animation->GetInvFPS();
			FrameNotify.Notify.Name = Notify.Name;
			FrameNotify.Notify.DataType = anm::AsmNotifyDataType_String;
			FrameNotify.Notify.Data.String = Notify.Value;
		}
	}
}

void anm::AsmClipData::Cleanup()
{
	mm::SafeRelease(Binding);

	for (uint32 i = 0; i < anm::NOTIFY_LAYER_MAX; ++i)
	{
		FrameNotifies[i].Clear();
	}
}

void anm::AsmClipData::SetFrameNotify(uint32 InLayerIndex, float InFrame, const anm::AsmNotify& InNotify)
{
	if (Binding)
	{
		anm::AsmFrameNotify& FrameNotify = FrameNotifies[InLayerIndex].Add();

		FrameNotify.Time = InFrame * Binding->GetAnimation()->GetInvFPS();
		FrameNotify.Notify = InNotify;

		bNewNotifies = true;
	}
}

void anm::AsmClipData::SortNotifies(uint32 InLayerIndex)
{
	FrameNotifies[InLayerIndex].Sort([](const anm::AsmFrameNotify& IterNotify1, const anm::AsmFrameNotify& IterNotify2)
	{
		return IterNotify1.Time < IterNotify2.Time;
	});

	bNewNotifies = false;
}

bool anm::AsmClipData::GetLocomotionReference(float InTime, anm::Transform& OutTransform) const
{
	if (not Binding)
	{
		return false;
	}

	const anm::Animation* Animation = Binding->GetAnimation();

	if (not Animation)
	{
		return false;
	}

	float ExtractTime = StartTime;
	float ExtractDuration = mm::Math::Clamp(InTime, StartTime, StartTime + Duration) - ExtractTime;

	return Animation->GetDeltaExtractMotion(ExtractTime, ExtractDuration, false, OutTransform);
}

bool anm::AsmClipData::GetLocomotionDeltaReference(float InStartTime, float InEndTime, anm::Transform& OutTransform) const
{
	if (not Binding)
	{
		return false;
	}

	const anm::Animation* Animation = Binding->GetAnimation();

	if (not Animation)
	{
		return false;
	}

	float ExtractTime = mm::Math::Clamp(InStartTime, StartTime, StartTime + Duration);
	float ExtractDuration = mm::Math::Clamp(InEndTime, StartTime, StartTime + Duration) - ExtractTime;

	return Animation->GetDeltaExtractMotion(ExtractTime, ExtractDuration, false, OutTransform);
}

const anm::ResAsmClip* anm::AsmClipData::GetResClip() const
{
	return ResClip;
}

const anm::Binding* anm::AsmClipData::GetBinding() const
{
	return Binding;
}

float anm::AsmClipData::GetStartTime() const
{
	return StartTime;
}

float anm::AsmClipData::GetDuration() const
{
	return Duration;
}

bool anm::AsmClipData::IsNeedSortNotifies() const
{
	return bNewNotifies;
}

const mm::Vector<anm::AsmFrameNotify>& anm::AsmClipData::GetFrameNotifies(uint32 InLayerIndex) const
{
	return FrameNotifies[InLayerIndex];
}
