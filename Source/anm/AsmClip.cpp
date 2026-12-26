#include "AsmClip.h"

#include "Animation.h"
#include "AsmCallbackDetector.h"
#include "AsmClipData.h"
#include "Control.h"
#include "Factory.h"
#include "ResAsmStateArray.h"
#include "Util.h"

anm::AsmClip::AsmClip()
{
}

anm::AsmClip::~AsmClip()
{
	Cleanup();
}

void anm::AsmClip::Setup(const anm::AsmClipData* InClipData, mm::MemHandle InMemHandle)
{
	Control = anm::Factory::CreateControl(InClipData->GetBinding(), InMemHandle);
	ClipData = InClipData;
}

void anm::AsmClip::Cleanup()
{
	mm::SafeRelease(Control);

	ClipData = nullptr;
}

bool anm::AsmClip::Update(float InDeltaTime, anm::IAsmListener* InListener)
{
	if (not Control)
	{
		return true;
	}

	anm::AnimationPlayMode PlayMode = anm::Util::GetPlayMode(Control->GetBinding());
	float PrevLocalTime = Control->GetTime();
	float NewTime = PrevLocalTime + (InDeltaTime * Control->GetSpeed());
	float NewLocalTime = anm::Util::CalcLocalTime(NewTime, ClipData->GetStartTime(), ClipData->GetDuration(), PlayMode);
	bool bEnded = NewTime != NewLocalTime;

	Control->SetTime(NewLocalTime);

	if (InListener)
	{
		bool bReverse = ClipData->GetResClip()->Speed < 0.0f;
		bool bNewLoop = PlayMode == anm::AnimationPlayMode_Loop and bEnded;

		for (uint32 i = 0; i < anm::NOTIFY_LAYER_MAX; ++i)
		{
			const mm::Vector<anm::AsmFrameNotify>& FrameNotifies = ClipData->GetFrameNotifies(i);

			if (not FrameNotifies.IsEmpty())
			{
				anm::AsmCallbackDetector::ExecuteFrame(InListener, PrevLocalTime, NewLocalTime, bReverse, bNewLoop, FrameNotifies);
			}
		}
	}

	if (PlayMode == anm::AnimationPlayMode_Single)
	{
		return NewTime >= (ClipData->GetDuration() - 0.0001f);
	}
	else
	{
		return bEnded;
	}
}

void anm::AsmClip::SetLocalTime(float InTime)
{
	if (not Control)
	{
		return;
	}

	Control->SetTime(InTime);
}

float anm::AsmClip::GetLocalTime()
{
	if (not Control)
	{
		return 0.0f;
	}

	return Control->GetTime();
}

void anm::AsmClip::SetSpeed(float InSpeed)
{
	if (not Control)
	{
		return;
	}

	Control->SetSpeed(InSpeed * ClipData->GetResClip()->Speed);
}

void anm::AsmClip::SetWeight(float InWeight)
{
	if (not Control)
	{
		return;
	}

	Control->SetWeight(InWeight * ClipData->GetResClip()->Weight);
}

const anm::AsmClipData* anm::AsmClip::GetClipData() const
{
	return ClipData;
}

anm::Control* anm::AsmClip::GetControl() const
{
	return Control;
}
