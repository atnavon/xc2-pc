#include "AsmAdditiveState.h"

#include "AsmState.h"
#include "Util.h"

anm::AsmAdditiveState::AsmAdditiveState()
{
}

anm::AsmAdditiveState::~AsmAdditiveState()
{
}

void anm::AsmAdditiveState::Cleanup(anm::AsmBlender* InBlender)
{
	if (not State)
	{
		return;
	}

	State->Detach(InBlender);
}

void anm::AsmAdditiveState::UpdateFirst(float InDeltaTime, anm::AsmBlender* InBlender, anm::IAsmListener* InListener)
{
	if (not State)
	{
		return;
	}

	if (EaseMode != anm::AsmEaseMode_None)
	{
		EaseTime += InDeltaTime;

		float EaseAlpha = EaseTime / EaseBlendParams.Duration;

		if (EaseMode == anm::AsmEaseMode_EaseIn)
		{
			if (EaseAlpha >= 1.0f)
			{
				EaseAlpha = 1.0f;

				EaseMode = anm::AsmEaseMode_None;
			}

			EaseAlpha = anm::Util::CalcBlendCurve(EaseAlpha, EaseBlendParams.Curve);

			State->SetWeight((EaseWeight * EaseAlpha) * Weight);
		}
		else
		{
			if (EaseAlpha >= 1.0f)
			{
				EaseMode = anm::AsmEaseMode_None;

				State->OnLeave(InListener);
				State->Detach(InBlender);
				State = nullptr;
			}
			else
			{
				EaseAlpha = anm::Util::CalcBlendCurve(EaseAlpha, EaseBlendParams.Curve);

				State->SetWeight((EaseWeight * (1.0f - EaseAlpha)) * Weight);
			}
		}
	}
}

void anm::AsmAdditiveState::UpdateLast(float InDeltaTime, anm::IAsmListener* InListener)
{
	if (not State)
	{
		return;
	}

	if (EaseMode == anm::AsmEaseMode_None or EaseBlendParams.Mode == anm::AsmBlendMode_Crossfade)
	{
		State->Update(InDeltaTime, InListener);
	}
}

void anm::AsmAdditiveState::EaseIn(anm::AsmBlender* InBlender, anm::IAsmListener* InListener, anm::AsmState* InState, float InDuration, float InWeight, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve)
{
	if (State)
	{
		State->OnLeave(InListener);
		State->Detach(InBlender);
		State = nullptr;
	}

	State = InState;
	State->SetLocalTime(0.0f);
	State->Attach(InBlender);
	State->OnEnter(InListener);

	if (mm::Math::Abs(InDuration) < FLT_EPSILON)
	{
		State->SetWeight(InWeight * Weight);

		EaseMode = anm::AsmEaseMode_None;
	}
	else
	{
		EaseBlendParams.Duration = InDuration;
		EaseBlendParams.Mode = InBlendMode;
		EaseBlendParams.Curve = InBlendCurve;

		State->SetWeight(0.0f);

		EaseMode = anm::AsmEaseMode_EaseIn;
	}

	EaseWeight = InWeight;
	EaseTime = 0.0f;
}

void anm::AsmAdditiveState::EaseOut(anm::AsmBlender* InBlender, anm::IAsmListener* InListener, float InDuration, anm::AsmBlendMode InBlendMode, anm::AsmBlendCurve InBlendCurve)
{
	if (mm::Math::Abs(InDuration) < FLT_EPSILON)
	{
		if (State)
		{
			State->OnLeave(InListener);
			State->Detach(InBlender);
			State = nullptr;
		}

		EaseMode = anm::AsmEaseMode_None;
	}
	else
	{
		EaseBlendParams.Duration = InDuration;
		EaseBlendParams.Mode = InBlendMode;
		EaseBlendParams.Curve = InBlendCurve;

		EaseMode = anm::AsmEaseMode_EaseOut;
	}

	EaseTime = 0.0f;
}

void anm::AsmAdditiveState::SetWeight(float InWeight)
{
	Weight = InWeight;

	if (State)
	{
		float EaseAlpha = 1.0f;

		if (EaseMode != anm::AsmEaseMode_None)
		{
			if (EaseMode == anm::AsmEaseMode_EaseIn)
			{
				EaseAlpha = EaseTime / EaseBlendParams.Duration;
			}
			else if (EaseMode == anm::AsmEaseMode_EaseOut)
			{
				EaseAlpha = 1.0f - (EaseTime / EaseBlendParams.Duration);
			}

			EaseAlpha = anm::Util::CalcBlendCurve(mm::Math::Sat(EaseAlpha), EaseBlendParams.Curve);
		}

		State->SetWeight((EaseWeight * EaseAlpha) * Weight);
	}
}

void anm::AsmAdditiveState::SetSpeed(float InSpeed)
{
	if (State)
	{
		State->SetSpeed(InSpeed);
	}
}

bool anm::AsmAdditiveState::IsEnd() const
{
	return not State;
}
