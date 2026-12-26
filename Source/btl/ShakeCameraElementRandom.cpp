#include "ShakeCameraElementRandom.h"

#include "Utility.h"

btl::ShakeCameraElementRandom::ShakeCameraElementRandom(const btl::ShakeCameraRandomParams& InParams)
	: btl::ShakeCameraElement(InParams)
{
	FadeInDuration = InParams.FadeInDuration;
	Duration = InParams.Duration;
	FadeOutDuration = InParams.FadeOutDuration;
	bUpDown = InParams.bUpDown;
}

btl::ShakeCameraElementRandom::~ShakeCameraElementRandom()
{
}

bool btl::ShakeCameraElementRandom::Update(float InDeltaTime)
{
	bool bShakeEnd = ProgressShakeCounter(InDeltaTime);

	Elapsed += InDeltaTime;

	if (FadeState == 0)
	{
		if (Elapsed >= FadeInDuration)
		{
			Elapsed -= FadeInDuration;
			FadeState = 1;
		}
	}

	if (FadeState == 1)
	{
		if (Duration >= 0.0f and Elapsed >= Duration)
		{
			Elapsed -= Duration;
			FadeState = 2;
		}
	}

	if (FadeState == 2)
	{
		if (Elapsed >= FadeOutDuration)
		{
			return true;
		}
	}

	if (bReady and not bShakeEnd)
	{
		return false;
	}

	mm::Vec3 RandomDir;

	if (bUpDown)
	{
		RandomDir = mm::Vec3::UnitY;

		if (EndDir.Y > 0.0f or (EndDir.Y == 0.0f and mm::ThreadRand::Bool()))
		{
			RandomDir.Y = -RandomDir.Y;
		}
	}
	else
	{
		RandomDir = btl::Utility::RandomVector();
	}

	if (Type == btl::ShakeCameraType_Translation)
	{
		StartDir = bReady ? EndDir : mm::Vec3::Zero;
		EndDir = RandomDir * ShakeStrength * mm::ThreadRand::Float(0.75f, 1.0f);
	}
	else if (Type == btl::ShakeCameraType_Rotation)
	{
		StartDir = bReady ? EndDir : mm::Vec3::UnitZ;
		EndDir = btl::Utility::GetTurnDirectionAngle(mm::Vec3::UnitZ, RandomDir, ShakeStrength * mm::ThreadRand::Float(0.75f, 1.0f), true);
	}

	bReady = true;

	return false;
}

void btl::ShakeCameraElementRandom::CalcShift(const mm::Vec3& InEye, const mm::Vec3& InAt, mm::Vec3& OutEyeShift, mm::Vec3& OutAtShift)
{
	if (not bReady)
	{
		OutEyeShift = mm::Vec3::Zero;
		OutAtShift = mm::Vec3::Zero;

		return;
	}

	float FadeAlpha = 1.0f;

	switch (FadeState)
	{
		case 0:
			FadeAlpha = mm::Math::Min(Elapsed / FadeInDuration, 1.0f);
			break;
		case 2:
			FadeAlpha = mm::Math::Max(1.0f - (Elapsed / FadeOutDuration), 0.0f);
			break;
	}

	float ShakeAlpha = ShakeElapsed / ShakeDuration;

	if (Type == btl::ShakeCameraType_Translation)
	{
		mm::Vec3 Offset = mm::Vec3::Lerp(StartDir, EndDir, ShakeAlpha) * FadeAlpha;

		OutAtShift = Offset;
		OutEyeShift = Offset;
	}
	else if (Type == btl::ShakeCameraType_Rotation)
	{
		OutEyeShift = mm::Vec3::Zero;

		float LookDistance;
		mm::Vec3 LookDir = mm::Vec3::Normalize(InAt - InEye, LookDistance);
		float Angle = btl::Utility::CalcAngle(StartDir, EndDir, false);

		mm::Vec3 Offset = btl::Utility::GetTurnDirectionAngle(StartDir, EndDir, Angle * ShakeAlpha, true) * LookDistance;

		OutAtShift = mm::Quat::Rotate(mm::Quat::NormalNormal(mm::Vec3::UnitZ, LookDir), Offset) * FadeAlpha;
	}
}

void btl::ShakeCameraElementRandom::StopEternalShake()
{
	if (Duration < 0.0f)
	{
		Duration = 0.0f;
	}
}
