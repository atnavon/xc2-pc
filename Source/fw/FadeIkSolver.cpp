#include "FadeIkSolver.h"

fw::FadeIkSolver::FadeIkSolver()
{
}

fw::FadeIkSolver::~FadeIkSolver()
{
}

void fw::FadeIkSolver::Solve(const fw::UpdateInfo& InUpdateInfo)
{
	switch (FadeType)
	{
		case fw::FadeIkType_In:
		{
			FadeElapsed += InUpdateInfo.ElapsedGameTime;

			float NewFadeAlpha = FadeElapsed / FadeDuration;

			if (NewFadeAlpha < 1.0f)
			{
				FadeAlpha = CalcBezier(NewFadeAlpha, FadeStartAlpha, 1.0f);
			}
			else
			{
				FadeAlpha = 1.0f;
				FadeType = fw::FadeIkType_None;
			}

			break;
		}
		case fw::FadeIkType_Out:
		{
			FadeElapsed += InUpdateInfo.ElapsedGameTime;

			float NewFadeAlpha = FadeElapsed / FadeDuration;

			if (NewFadeAlpha < 1.0f)
			{
				FadeAlpha = CalcBezier(NewFadeAlpha, FadeStartAlpha, 0.0f);
			}
			else
			{
				FadeAlpha = 0.0f;
				FadeType = fw::FadeIkType_None;

				OnDisable();
			}

			break;
		}
	}

	if (IsEnable())
	{
		CalcIk(InUpdateInfo);
	}
}

bool fw::FadeIkSolver::IsEnable() const
{
	return FadeAlpha > 0.0f;
}

void fw::FadeIkSolver::OnEnable()
{
}

void fw::FadeIkSolver::OnDisable()
{
}

void fw::FadeIkSolver::FadeIn(float InDuration)
{
	uint32 PrevFadeAlpha = FadeAlpha;

	if (InDuration > 0.0f)
	{
		FadeDuration = InDuration;
		FadeStartAlpha = FadeAlpha;
		FadeType = fw::FadeIkType_In;
	}
	else
	{
		FadeDuration = 0.0f;
		FadeStartAlpha = 0.0f;
		FadeAlpha = 1.0f;
		FadeType = fw::FadeIkType_None;
	}

	FadeElapsed = 0.0f;

	if (PrevFadeAlpha == 0.0f)
	{
		OnEnable();
	}
}

void fw::FadeIkSolver::FadeOut(float InDuration)
{
	if (InDuration > 0.0f)
	{
		FadeDuration = InDuration;
		FadeStartAlpha = FadeAlpha;
		FadeType = fw::FadeIkType_Out;
	}
	else
	{
		FadeDuration = 0.0f;
		FadeStartAlpha = 0.0f;
		FadeAlpha = 0.0f;
		FadeType = fw::FadeIkType_None;

		OnDisable();
	}

	FadeElapsed = 0.0f;
}

float fw::FadeIkSolver::CalcBezier(float InTime, float InValueStart, float InValueEnd) const
{
	return mm::Math::HermiteSlope(InValueStart, InValueEnd, 0.0f, 0.0f, InTime);
}

bool fw::FadeIkSolver::IsFade() const
{
	return FadeType != fw::FadeIkType_None;
}

bool fw::FadeIkSolver::IsFadeIn() const
{
	return FadeType == fw::FadeIkType_In;
}

bool fw::FadeIkSolver::IsFadeOut() const
{
	return FadeType == fw::FadeIkType_Out;
}
