#include "CameraEffEvaPlayer.h"

#include "EnvManager.h"
#include "RchaCameraEff.h"
#include "SkipManager.h"

event::CameraEffEvaPlayer::CameraEffEvaPlayer()
{
}

event::CameraEffEvaPlayer::~CameraEffEvaPlayer()
{
	Stop();
}

void event::CameraEffEvaPlayer::Update(float InDeltaFrame)
{
	if (not Animation)
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InDeltaFrame = 1.0f;
	}

	do
	{
		float Frame = mm::Math::Min(ElapsedFrame, Animation->GetFrameCount() - 1);

		event::EnvColorFilterType ColorFilterType = event::EnvColorFilterType(Animation->GetColorFilter(Frame));
		uint32 ColorFilterNearId = Animation->GetColorFilterNearId(Frame);
		uint32 ColorFilterFarId = Animation->GetColorFilterFarId(Frame);
		float ColorFilterDuration = Animation->GetColorFilterDuration(Frame);

		if (mm::OneOf(ColorFilterType, event::EnvColorFilterType_FadeIn, event::EnvColorFilterType_FadeOut))
		{
			event::EnvManager::Get().SetColorFilter(ColorFilterType, ColorFilterNearId, ColorFilterFarId, ColorFilterDuration);
		}

		ElapsedFrame = mm::Math::Min(ElapsedFrame + mm::Math::Min(InDeltaFrame, 1.0f), Animation->GetFrameCount() - 1);

		InDeltaFrame = mm::Math::Max(InDeltaFrame - 1.0f, 0.0f);
	}
	while (InDeltaFrame > 0.0f);
}

void event::CameraEffEvaPlayer::Play(const void* InBinData)
{
	Stop();

	ElapsedFrame = 0.0f;
	Animation = mm::New<event::RchaCameraEff>(MM_TAG_ALLOC(event::Mem_System));
	Animation->Initialize(InBinData);
}

void event::CameraEffEvaPlayer::Stop()
{
	if (Animation)
	{
		Animation->Finalize();

		mm::SafeDelete(event::Mem_System, Animation);
	}
}
