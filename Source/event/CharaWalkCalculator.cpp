#include "CharaWalkCalculator.h"

#include "CharaCommon.h"

event::CharaWalkCalculator::CharaWalkCalculator()
{
}

event::CharaWalkCalculator::~CharaWalkCalculator()
{
}

void event::CharaWalkCalculator::Setup(event::CharaWalkType InType, const mm::Vec3& InStartPosition, const mm::Vec3& InEndPosition)
{
	Flags.Clear();
	Flags.Set(event::CharaWalkCalculatorFlag_Active);

	switch (InType)
	{
		case event::CharaWalkType_Walk:
		case event::CharaWalkType_WalkSync:
			Flags.Set(event::CharaWalkCalculatorFlag_BlendIn);
			Flags.Set(event::CharaWalkCalculatorFlag_BlendOut);
			break;
		case event::CharaWalkType_WalkStart:
			Flags.Set(event::CharaWalkCalculatorFlag_BlendIn);
			break;
		case event::CharaWalkType_WalkEnd:
			Flags.Set(event::CharaWalkCalculatorFlag_BlendOut);
			break;
		case event::CharaWalkType_Run:
		case event::CharaWalkType_RunSync:
			Flags.Set(event::CharaWalkCalculatorFlag_Run);
			Flags.Set(event::CharaWalkCalculatorFlag_BlendIn);
			Flags.Set(event::CharaWalkCalculatorFlag_BlendOut);
			break;
		case event::CharaWalkType_RunStart:
			Flags.Set(event::CharaWalkCalculatorFlag_Run);
			Flags.Set(event::CharaWalkCalculatorFlag_BlendIn);
			break;
		case event::CharaWalkType_RunEnd:
			Flags.Set(event::CharaWalkCalculatorFlag_Run);
			Flags.Set(event::CharaWalkCalculatorFlag_BlendOut);
			break;
	}

	StartPosition = InStartPosition;
	EndPosition = InEndPosition;
	Direction = mm::Vec3::Normalize(InEndPosition - InStartPosition, Distance);
	BlendDuration = GetBlendDuration(Flags.Test(event::CharaWalkCalculatorFlag_Run));
	Position = InStartPosition;
	Time = 0.0f;
	Speed = 0.0f;
	bEnd = false;

	CalcDuration(mm::Vec3::LengthXZ(InEndPosition - InStartPosition));
}

void event::CharaWalkCalculator::Clear()
{
	Flags.Clear();
	bEnd = false;
}

void event::CharaWalkCalculator::Update(float InDeltaTime)
{
	if (not Flags.Test(event::CharaWalkCalculatorFlag_Active))
	{
		return;
	}

	UpdatePosition();
	UpdateSpeed();

	if (Time >= Duration)
	{
		bEnd = true;
	}

	Time = mm::Math::Min(Time + InDeltaTime, Duration);
}

void event::CharaWalkCalculator::CalcDuration(float InDistance)
{
	bool bRun = Flags.Test(event::CharaWalkCalculatorFlag_Run);
	bool bBlendIn = Flags.Test(event::CharaWalkCalculatorFlag_BlendIn);
	bool bBlendOut = Flags.Test(event::CharaWalkCalculatorFlag_BlendOut);
	float BlendInDistance = 0.0f;
	float BlendOutDistance = 0.0f;

	if (bBlendIn)
	{
		BlendInDistance = GetAccelerationDistance(bRun, BlendDuration);
	}

	if (bBlendOut)
	{
		BlendOutDistance = GetDecelerationDistance(bRun, BlendDuration);
	}

	Duration = 0.0f;

	if ((BlendInDistance + BlendOutDistance) < InDistance)
	{
		if (bBlendIn)
		{
			InDistance -= BlendInDistance;

			Duration += BlendDuration;
		}

		if (bBlendOut)
		{
			InDistance -= BlendOutDistance;

			Duration += BlendDuration;
		}

		Duration += InDistance / GetTopSpeed(bRun);
	}
	else
	{
		float BlendFactor = 1.0f;

		if (bBlendIn and bBlendOut)
		{
			BlendFactor = 2.0f;
		}

		Duration = BlendDuration * BlendFactor;

		for (uint32 i = 0; i <= GetBlendDuration(bRun); ++i)
		{
			if ((GetAccelerationDistance(bRun, i) * BlendFactor) >= InDistance)
			{
				Duration = (i * BlendFactor) - 1.0f;

				break;
			}
		}
	}
}

void event::CharaWalkCalculator::UpdatePosition()
{
	bool bRun = Flags.Test(event::CharaWalkCalculatorFlag_Run);
	bool bBlendIn = Flags.Test(event::CharaWalkCalculatorFlag_BlendIn);
	bool bBlendOut = Flags.Test(event::CharaWalkCalculatorFlag_BlendOut);
	float BlendInDuration = 0.0f;
	float BlendOutDuration = 0.0f;

	if (bBlendIn)
	{
		BlendInDuration = BlendDuration;
	}

	if (bBlendOut)
	{
		BlendOutDuration = BlendDuration;
	}

	float BlendInDistance = 0.0f;
	float KeepDistance = 0.0f;
	float BlendOutDistance = 0.0f;

	if ((BlendInDuration + BlendOutDuration) < Duration)
	{
		if (Time > BlendInDuration)
		{
			BlendInDistance = GetAccelerationDistance(bRun, BlendInDuration);

			if (Time > (Duration - BlendOutDuration))
			{
				KeepDistance = GetTopSpeed(bRun) * (Duration - BlendInDuration - BlendOutDuration);
				BlendOutDistance = GetDecelerationDistance(bRun, (Time - (Duration - BlendOutDuration)) - 1.0f);
			}
			else
			{
				float KeepTime = Time - BlendInDuration;

				KeepDistance = GetTopSpeed(bRun) * KeepTime;
			}
		}
		else
		{
			BlendInDistance = GetAccelerationDistance(bRun, Time);
		}
	}
	else
	{
		if (bBlendIn & not bBlendOut)
		{
			if (Time >= 0.0f)
			{
				BlendInDistance = GetAccelerationDistance(bRun, Time);
			}
		}
		else if (not bBlendIn and bBlendOut)
		{
			BlendOutDistance = GetDecelerationDistance(bRun, Time + (BlendDuration - Duration)) - GetDecelerationDistance(bRun, BlendDuration - Duration);
		}
		else if (bBlendIn and bBlendOut)
		{
			float HalfDuration = Duration * 0.5f;

			if (Time <= HalfDuration)
			{
				BlendInDistance = GetAccelerationDistance(bRun, Time);
			}
			else
			{
				BlendInDistance = GetAccelerationDistance(bRun, HalfDuration);
				BlendOutDistance = GetDecelerationDistance(bRun, ((Time - HalfDuration) + BlendDuration) - HalfDuration) - GetDecelerationDistance(bRun, BlendDuration - HalfDuration);
			}
		}
	}

	float TotalDistance = BlendInDistance + KeepDistance + BlendOutDistance;

	Position = StartPosition + Direction * mm::Math::Min(TotalDistance, Distance);
}

void event::CharaWalkCalculator::UpdateSpeed()
{
	bool bRun = Flags.Test(event::CharaWalkCalculatorFlag_Run);
	bool bBlendIn = Flags.Test(event::CharaWalkCalculatorFlag_BlendIn);
	bool bBlendOut = Flags.Test(event::CharaWalkCalculatorFlag_BlendOut);
	float BlendInDuration = 0.0f;
	float BlendOutDuration = 0.0f;

	if (bBlendIn)
	{
		BlendInDuration = BlendDuration;
	}

	if (bBlendOut)
	{
		BlendOutDuration = BlendDuration;
	}

	if ((BlendInDuration + BlendOutDuration) < Duration)
	{
		if (bBlendIn and Time <= BlendInDuration)
		{
			Speed = GetAccelerationSpeed(bRun, Time);
		}
		else if (bBlendOut and Time > (Duration - BlendOutDuration))
		{
			Speed = GetDecelerationSpeed(bRun, Time - (Duration - BlendOutDuration));
		}
		else
		{
			Speed = GetTopSpeed(bRun);
		}
	}
	else
	{
		if (bBlendIn and not bBlendOut)
		{
			Speed = GetAccelerationSpeed(bRun, Time);
		}
		else if (not bBlendIn and bBlendOut)
		{
			Speed = GetDecelerationSpeed(bRun, Time + (BlendDuration - Duration));
		}
		else if (bBlendIn and bBlendOut)
		{
			if (Time <= (Duration * 0.5f))
			{
				Speed = GetAccelerationSpeed(bRun, Time);
			}
			else
			{
				Speed = GetDecelerationSpeed(bRun, Time + (BlendDuration - Duration));
			}
		}
		else
		{
			Speed = GetTopSpeed(bRun);
		}
	}
}

float event::CharaWalkCalculator::GetTime() const
{
	return Time;
}

float event::CharaWalkCalculator::GetDuration() const
{
	return Duration;
}

float event::CharaWalkCalculator::GetBlendDuration(bool bInRun) const
{
	if (bInRun)
	{
		return RUN_BLEND_DURATION;
	}
	else
	{
		return WALK_BLEND_DURATION;
	}
}

float event::CharaWalkCalculator::GetTopSpeed(bool bInRun) const
{
	if (bInRun)
	{
		return RUN_TOP_SPEED;
	}
	else
	{
		return WALK_TOP_SPEED;
	}
}

float event::CharaWalkCalculator::GetAccelerationSpeed(bool bInRun, float InTime) const
{
	return (GetTopSpeed(bInRun) * InTime) / GetBlendDuration(bInRun);
}

float event::CharaWalkCalculator::GetDecelerationSpeed(bool bInRun, float InTime) const
{
	return (GetTopSpeed(bInRun) * (GetBlendDuration(bInRun) - InTime)) / GetBlendDuration(bInRun);
}

float event::CharaWalkCalculator::GetAccelerationDistance(bool bInRun, float InTime) const
{
	static float WalkDistances[WALK_BLEND_DURATION + 1];
	static float RunDistances[RUN_BLEND_DURATION + 1];
	static bool bCalculated = false;

	if (not bCalculated)
	{
		float WalkDistance = 0.0f;

		for (uint32 i = 0; i <= WALK_BLEND_DURATION; ++i)
		{
			WalkDistance += GetAccelerationSpeed(false, i);

			WalkDistances[i] = WalkDistance;
		}

		float RunDistance = 0.0f;

		for (uint32 i = 0; i <= RUN_BLEND_DURATION; ++i)
		{
			RunDistance += GetAccelerationSpeed(true, i);

			RunDistances[i] = RunDistance;
		}

		bCalculated = true;
	}

	if (InTime < 0.0f)
	{
		return 0.0f;
	}

	const float* Distances = bInRun ? RunDistances : WalkDistances;
	uint32 LastIndex = bInRun ? RUN_BLEND_DURATION : WALK_BLEND_DURATION;
	uint32 Index = mm::Math::Min((uint32)mm::Math::Trunc(InTime), LastIndex);

	return mm::Math::Lerp(Distances[Index], Distances[mm::Math::Min(Index + 1, LastIndex)], mm::Math::Frac(InTime));
}

float event::CharaWalkCalculator::GetDecelerationDistance(bool bInRun, float InTime) const
{
	static float WalkDistances[WALK_BLEND_DURATION + 1];
	static float RunDistances[RUN_BLEND_DURATION + 1];
	static bool bCalculated = false;

	if (not bCalculated)
	{
		float WalkDistance = 0.0f;

		for (uint32 i = 0; i <= WALK_BLEND_DURATION; ++i)
		{
			WalkDistance += GetDecelerationSpeed(false, i);

			WalkDistances[i] = WalkDistance;
		}

		float RunDistance = 0.0f;

		for (uint32 i = 0; i <= RUN_BLEND_DURATION; ++i)
		{
			RunDistance += GetDecelerationSpeed(true, i);

			RunDistances[i] = RunDistance;
		}

		bCalculated = true;
	}

	if (InTime < 0.0f)
	{
		return GetTopSpeed(bInRun) * mm::Math::Max(InTime + 1.0f, 0.0f);
	}

	const float* Distances = bInRun ? RunDistances : WalkDistances;
	uint32 LastIndex = bInRun ? RUN_BLEND_DURATION : WALK_BLEND_DURATION;
	uint32 Index = mm::Math::Min((uint32)mm::Math::Trunc(InTime), LastIndex);

	return mm::Math::Lerp(Distances[Index], Distances[mm::Math::Min(Index + 1, LastIndex)], mm::Math::Frac(InTime));
}

const mm::Vec3& event::CharaWalkCalculator::GetPosition() const
{
	return Position;
}

float event::CharaWalkCalculator::GetSpeed() const
{
	return Speed;
}

bool event::CharaWalkCalculator::IsEnd() const
{
	return bEnd;
}
