#include "EffectEvaPlayer.h"

#include "EffectControl.h"
#include "RchaEffect.h"
#include "SkipManager.h"

event::EffectEvaPlayer::EffectEvaPlayer()
{
}

event::EffectEvaPlayer::~EffectEvaPlayer()
{
	Stop();
}

void event::EffectEvaPlayer::Update(float InDeltaFrame)
{
	if (not Control)
	{
		return;
	}

	if (not Animation)
	{
		return;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		InDeltaFrame = 1.0f;
	}

	float Frame = mm::Math::Min(ElapsedFrame, Animation->GetFrameCount() - 1);

	Control->SetPosition(Animation->GetPosition(Frame));
	Control->SetRotation(Animation->GetRotation(Frame));
	Control->SetScale(Animation->GetScale(Frame));
	Control->SetColor(Animation->GetColor(Frame));
	Control->SetSpeed(Animation->GetSpeed(Frame));
	Control->SetSkip(Animation->GetSkip(Frame));

	for (; TriggerFrame <= Frame; ++TriggerFrame)
	{
		if (Animation->IsKill(TriggerFrame))
		{
			Control->Kill();
		}

		if (Animation->IsEnd(TriggerFrame))
		{
			Control->Dead();
		}

		if (Animation->IsGenerate(TriggerFrame))
		{
			Control->Generate();
		}
	}

	ElapsedFrame = mm::Math::Min(ElapsedFrame + InDeltaFrame, Animation->GetFrameCount() - 1);
}

void event::EffectEvaPlayer::Play(event::EffectControl* InControl, const void* InBinData)
{
	Stop();

	ElapsedFrame = 0.0f;
	TriggerFrame = 0;
	Control = InControl;
	Animation = mm::New<event::RchaEffect>(MM_TAG_ALLOC(event::Mem_System));
	Animation->Initialize(InBinData);
}

void event::EffectEvaPlayer::Stop()
{
	if (Animation)
	{
		Animation->Finalize();

		mm::SafeDelete(event::Mem_System, Animation);
	}

	Control = nullptr;
}
