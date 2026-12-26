#include "CharaTargetMotionPlayer.h"

#include "CharaTargetUtil.h"
#include "CharaWeightPlayer.h"

#include "gf/GfAnimCommon.h"

event::CharaTargetMotionPlayer::CharaTargetMotionPlayer()
{
}

event::CharaTargetMotionPlayer::~CharaTargetMotionPlayer()
{
}

void event::CharaTargetMotionPlayer::Setup(GfObjHandle InGameObjHandle, event::CharaWeightPlayer* InWeightPlayer)
{
	GameObjHandle = InGameObjHandle;
	WeightPlayer = InWeightPlayer;
	TargetPosition = mm::Vec3::Zero;
	StartTargetPosition = mm::Vec3::Zero;
	EndTargetPosition = mm::Vec3::Zero;
	MotionWeightAnim.Clear();
	MotionWeightAnim.Append(0.0f, 1.0f, event::Curve_EaseInOutQuadratic);
	TargetWeightAnim.Clear();
	TargetWeightAnim.Append(0.0f, 1.0f, event::Curve_EaseInOutQuadratic);

	for (uint32 i = 0; i < event::CharaTargetMotionType_COUNT; ++i)
	{
		MotionWeights[i] = 0.0f;
	}
}

void event::CharaTargetMotionPlayer::Cleanup()
{
	Update(1.0f);

	WeightPlayer = nullptr;
}

void event::CharaTargetMotionPlayer::Update(float InDeltaTime)
{
	if (not WeightPlayer)
	{
		return;
	}

	switch (State)
	{
		case event::CharaTargetMotionPlayerState_FadeIn:
		{
			MotionWeightAnim.Clear();

			if (Duration > 0.0f)
			{
				MotionWeightAnim.Append(0.0f, 0.0f, event::Curve_EaseInOutQuadratic);
			}

			MotionWeightAnim.Append(Duration, 1.0f, event::Curve_EaseInOutQuadratic);
			TargetWeightAnim.Clear();
			TargetWeightAnim.Append(0.0f, 1.0f, event::Curve_EaseInOutQuadratic);
			StartTargetPosition = TargetPosition;
			Flags.Set(event::CharaTarMotionPlayerFlag_Target);

			if (bNeckOnly)
			{
				Flags.Set(event::CharaTarMotionPlayerFlag_NeckOnly);
			}
			else
			{
				Flags.Clear(event::CharaTarMotionPlayerFlag_NeckOnly);
			}

			break;
		}
		case event::CharaTargetMotionPlayerState_Change:
		{
			TargetWeightAnim.Clear();

			if (Duration > 0.0f)
			{
				TargetWeightAnim.Append(0.0f, 0.0f, event::Curve_EaseInOutQuadratic);
			}

			TargetWeightAnim.Append(Duration, 1.0f, event::Curve_EaseInOutQuadratic);
			StartTargetPosition = TargetPosition;

			if (bNeckOnly)
			{
				Flags.Set(event::CharaTarMotionPlayerFlag_NeckOnly);
			}
			else
			{
				Flags.Clear(event::CharaTarMotionPlayerFlag_NeckOnly);
			}

			break;
		}
		case event::CharaTargetMotionPlayerState_FadeOut:
		{
			for (uint32 i = 0; i < event::CharaTargetMotionType_COUNT; ++i)
			{
				WeightPlayer->EaseOut(GfAnimLayer_Head, event::CharaTargetUtil::GetMotionStateName(i), Duration, event::Curve_EaseInOutQuadratic, 0);
				MotionWeights[i] = 0.0f;
			}

			Flags.Clear(event::CharaTarMotionPlayerFlag_Target);

			break;
		}
	}

	State = event::CharaTargetMotionPlayerState_None;
	MotionWeightAnim.Update(InDeltaTime);
	TargetWeightAnim.Update(InDeltaTime);

	if (not Flags.Test(event::CharaTarMotionPlayerFlag_Target))
	{
		return;
	}

	float PrevMotionWeights[event::CharaTargetMotionType_COUNT];

	for (uint32 i = 0; i < event::CharaTargetMotionType_COUNT; ++i)
	{
		PrevMotionWeights[i] = MotionWeights[i];
	}

	mm::Vec3 EyePosition = event::CharaTargetUtil::GetEyePosition(GameObjHandle);
	float EyeYaw = event::CharaTargetUtil::GetEyeYaw(GameObjHandle);

	TargetPosition = EndTargetPosition;

	if (TargetWeightAnim.IsActive())
	{
		TargetPosition = event::CharaTargetUtil::CalcTarget(StartTargetPosition, EndTargetPosition, TargetWeightAnim.GetValue(), EyePosition, EyeYaw);
	}

	mm::Vec2 MotionWeight = event::CharaTargetUtil::CalcMotionWeight(TargetPosition, EyePosition, EyeYaw);

	MotionWeight *= MotionWeightAnim.GetValue();

	if (MotionWeight.Y > 0.0f and not Flags.Test(event::CharaTarMotionPlayerFlag_NeckOnly))
	{
		MotionWeights[event::CharaTargetMotionType_Left] = MotionWeight.Y;
	}
	else
	{
		MotionWeights[event::CharaTargetMotionType_Left] = 0.0f;
	}

	if (MotionWeight.Y < 0.0f and not Flags.Test(event::CharaTarMotionPlayerFlag_NeckOnly))
	{
		MotionWeights[event::CharaTargetMotionType_Right] = -MotionWeight.Y;
	}
	else
	{
		MotionWeights[event::CharaTargetMotionType_Right] = 0.0f;
	}

	if (MotionWeight.Y > 0.0f and Flags.Test(event::CharaTarMotionPlayerFlag_NeckOnly))
	{
		MotionWeights[event::CharaTargetMotionType_LeftLook] = MotionWeight.Y;
	}
	else
	{
		MotionWeights[event::CharaTargetMotionType_LeftLook] = 0.0f;
	}

	if (MotionWeight.Y < 0.0f and Flags.Test(event::CharaTarMotionPlayerFlag_NeckOnly))
	{
		MotionWeights[event::CharaTargetMotionType_RightLook] = -MotionWeight.Y;
	}
	else
	{
		MotionWeights[event::CharaTargetMotionType_RightLook] = 0.0f;
	}

	if (MotionWeight.X < 0.0f)
	{
		MotionWeights[event::CharaTargetMotionType_Up] = -MotionWeight.X;
	}
	else
	{
		MotionWeights[event::CharaTargetMotionType_Up] = 0.0f;
	}

	if (MotionWeight.X > 0.0f)
	{
		MotionWeights[event::CharaTargetMotionType_Down] = MotionWeight.X;
	}
	else
	{
		MotionWeights[event::CharaTargetMotionType_Down] = 0.0f;
	}

	for (uint32 i = 0; i < event::CharaTargetMotionType_COUNT; ++i)
	{
		float PrevWeight = PrevMotionWeights[i];
		float Weight = MotionWeights[i];

		if (Weight == PrevWeight)
		{
			continue;
		}

		const char* MotionState = event::CharaTargetUtil::GetMotionStateName(i);

		if (PrevWeight > 0.0f and Weight <= 0.0f)
		{
			WeightPlayer->EaseOut(GfAnimLayer_Head, MotionState, 0.0f, event::Curve_EaseInOutQuadratic, 0);
		}

		if (PrevWeight <= 0.0f and Weight > 0.0f)
		{
			WeightPlayer->EaseIn(GfAnimLayer_Head, MotionState, 0.0f, 1.0f, 1.0f, event::Curve_EaseInOutQuadratic, 0);
		}

		if (Weight > 0.0f)
		{
			WeightPlayer->SetEaseWeight(MotionState, Weight, 0);
		}
	}
}

void event::CharaTargetMotionPlayer::SetEnable(bool bInEnable, float InDuration, bool bInNeckOnly)
{
	if (bInEnable)
	{
		if (Flags.Test(event::CharaTarMotionPlayerFlag_Target))
		{
			State = event::CharaTargetMotionPlayerState_Change;
		}
		else
		{
			State = event::CharaTargetMotionPlayerState_FadeIn;
		}

		Duration = InDuration;
		bNeckOnly = bInNeckOnly;
	}
	else
	{
		State = event::CharaTargetMotionPlayerState_FadeOut;
		Duration = InDuration;
	}
}

void event::CharaTargetMotionPlayer::SetTargetPosition(const mm::Vec3& InPosition)
{
	EndTargetPosition = InPosition;
}
