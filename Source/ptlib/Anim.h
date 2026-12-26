#pragma once

#include "ptlib.h"

MM_NAMESPACE(ptlib)

struct AnimKeyFrame
{
	const void* StartPtr;
	const void* EndPtr;
	float Alpha;
	uint32 StartRandSeed;
	uint32 EndRandSeed;
};

struct AnimRandomStream
{
	uint16 StartTime = UINT16_MAX;
	uint16 EndTime = UINT16_MAX;
	uint32 StartRandSeed = UINT32_MAX;
	uint32 EndRandSeed = UINT32_MAX;
};

class Anim : public mm::NoInstance
{
public:
	template <typename TType>
	static float GetValue(const ptlib::AnimKeyFrame& InKeyFrame, uint32 InOffset)
	{
		float StartValue = *mm::Mem::Offset<TType>(InKeyFrame.StartPtr, InOffset);
		float EndValue = *mm::Mem::Offset<TType>(InKeyFrame.EndPtr, InOffset);

		return mm::Math::Lerp(StartValue, EndValue, InKeyFrame.Alpha);
	}

	static void SetupKeyFrameRand(ptlib::AnimKeyFrame& InOutKeyFrame, uint32 InCount, ptlib::AnimRandomStream& InRandStream, uint32& InOutRandSeed)
	{
		uint16 StartTime = mm::Math::Trunc(*mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, -4));
		uint16 EndTime = mm::Math::Trunc(*mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, -4));

		if (InRandStream.StartTime != StartTime)
		{
			InRandStream.StartTime = StartTime;

			if (InRandStream.EndTime == StartTime)
			{
				InRandStream.StartRandSeed = InRandStream.EndRandSeed;
			}
			else
			{
				InRandStream.StartRandSeed = ptlib::Rand(InOutRandSeed);

				for (uint32 i = 1; i < InCount; ++i)
				{
					ptlib::Rand(InOutRandSeed);
				}
			}
		}

		if (InRandStream.EndTime != EndTime)
		{
			InRandStream.EndTime = EndTime;
			InRandStream.EndRandSeed = ptlib::Rand(InOutRandSeed);

			for (uint32 i = 1; i < InCount; ++i)
			{
				ptlib::Rand(InOutRandSeed);
			}
		}

		InOutKeyFrame.StartRandSeed = InRandStream.StartRandSeed;
		InOutKeyFrame.EndRandSeed = InRandStream.EndRandSeed;
	}

	static float GetRandFloat(ptlib::AnimKeyFrame& InOutKeyFrame, uint32 InOffset)
	{
		float StartValueBase = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset);
		float StartValueVariance = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 4);
		float StartValue = StartValueBase + StartValueVariance * ptlib::RandUnitBall(InOutKeyFrame.StartRandSeed);
		float EndValueBase = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset);
		float EndValueVariance = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 4);
		float EndValue = EndValueBase + EndValueVariance * ptlib::RandUnitBall(InOutKeyFrame.EndRandSeed);

		return mm::Math::Lerp(StartValue, EndValue, InOutKeyFrame.Alpha);
	}

	static mm::Vec2 GetRandVec2(ptlib::AnimKeyFrame& InOutKeyFrame, uint32 InOffset)
	{
		mm::Vec2 StartValueBase;
		mm::Vec2 StartValueVariance;
		mm::Vec2 StartValue;

		StartValueBase.X = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset);
		StartValueBase.Y = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 4);
		StartValueVariance.X = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 8);
		StartValueVariance.Y = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 12);
		StartValue.X = StartValueBase.X + StartValueVariance.X * ptlib::RandUnitBall(InOutKeyFrame.StartRandSeed);
		StartValue.Y = StartValueBase.Y + StartValueVariance.Y * ptlib::RandUnitBall(InOutKeyFrame.StartRandSeed);

		mm::Vec2 EndValueBase;
		mm::Vec2 EndValueVariance;
		mm::Vec2 EndValue;

		EndValueBase.X = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset);
		EndValueBase.Y = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 4);
		EndValueVariance.X = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 8);
		EndValueVariance.Y = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 12);
		EndValue.X = EndValueBase.X + EndValueVariance.X * ptlib::RandUnitBall(InOutKeyFrame.EndRandSeed);
		EndValue.Y = EndValueBase.Y + EndValueVariance.Y * ptlib::RandUnitBall(InOutKeyFrame.EndRandSeed);

		return mm::Vec2::Lerp(StartValue, EndValue, InOutKeyFrame.Alpha);
	}

	static mm::Vec3 GetRandVec3(ptlib::AnimKeyFrame& InOutKeyFrame, uint32 InOffset)
	{
		mm::Vec3 StartValueBase;
		mm::Vec3 StartValueVariance;
		mm::Vec3 StartValue;

		StartValueBase.X = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset);
		StartValueBase.Y = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 4);
		StartValueBase.Z = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 8);
		StartValueVariance.X = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 12);
		StartValueVariance.Y = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 16);
		StartValueVariance.Z = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 20);
		StartValue.X = StartValueBase.X + StartValueVariance.X * ptlib::RandUnitBall(InOutKeyFrame.StartRandSeed);
		StartValue.Y = StartValueBase.Y + StartValueVariance.Y * ptlib::RandUnitBall(InOutKeyFrame.StartRandSeed);
		StartValue.Z = StartValueBase.Z + StartValueVariance.Z * ptlib::RandUnitBall(InOutKeyFrame.StartRandSeed);

		mm::Vec3 EndValueBase;
		mm::Vec3 EndValueVariance;
		mm::Vec3 EndValue;

		EndValueBase.X = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset);
		EndValueBase.Y = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 4);
		EndValueBase.Z = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 8);
		EndValueVariance.X = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 12);
		EndValueVariance.Y = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 16);
		EndValueVariance.Z = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 20);
		EndValue.X = EndValueBase.X + EndValueVariance.X * ptlib::RandUnitBall(InOutKeyFrame.EndRandSeed);
		EndValue.Y = EndValueBase.Y + EndValueVariance.Y * ptlib::RandUnitBall(InOutKeyFrame.EndRandSeed);
		EndValue.Z = EndValueBase.Z + EndValueVariance.Z * ptlib::RandUnitBall(InOutKeyFrame.EndRandSeed);

		return mm::Vec3::Lerp(StartValue, EndValue, InOutKeyFrame.Alpha);
	}

	static mm::Col3 GetRandCol3(ptlib::AnimKeyFrame& InOutKeyFrame, uint32 InOffset)
	{
		mm::Vec3 StartValueMin;
		mm::Vec3 StartValueMax;
		mm::Col3 StartColor;

		StartValueMin.X = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset);
		StartValueMin.Y = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 4);
		StartValueMin.Z = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 8);
		StartValueMax.X = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 12);
		StartValueMax.Y = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 16);
		StartValueMax.Z = *mm::Mem::Offset<float>(InOutKeyFrame.StartPtr, InOffset + 20);
		StartColor = ColorFromHSVRange(StartValueMin, StartValueMax, InOutKeyFrame.StartRandSeed);

		mm::Vec3 EndValueMin;
		mm::Vec3 EndValueMax;
		mm::Col3 EndColor;

		EndValueMin.X = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset);
		EndValueMin.Y = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 4);
		EndValueMin.Z = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 8);
		EndValueMax.X = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 12);
		EndValueMax.Y = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 16);
		EndValueMax.Z = *mm::Mem::Offset<float>(InOutKeyFrame.EndPtr, InOffset + 20);
		EndColor = ColorFromHSVRange(EndValueMin, EndValueMax, InOutKeyFrame.EndRandSeed);

		return mm::Col3::Lerp(StartColor, EndColor, InOutKeyFrame.Alpha);
	}

	static mm::Col3 ColorFromHSVRange(const mm::Vec3& InMin, const mm::Vec3& InMax, uint32& InOutRandSeed)
	{
		float HueMin = InMin.X;
		float SatMin = InMin.Y;
		float ValMin = InMin.Z;
		float HueMax = InMax.X;
		float SatMax = InMax.Y;
		float ValMax = InMax.Z;

		if (mm::Math::Abs(HueMin - HueMax) > 0.5f)
		{
			if (HueMax < HueMin)
			{
				HueMax += 1.0f;
			}
			else
			{
				HueMin += 1.0f;
			}
		}

		float Hue = HueMin + (HueMax - HueMin) * mm::Math::Abs(ptlib::RandUnitBall(InOutRandSeed));
		float Sat = SatMin + (SatMax - SatMin) * mm::Math::Abs(ptlib::RandUnitBall(InOutRandSeed));
		float Val = ValMin + (ValMax - ValMin) * mm::Math::Abs(ptlib::RandUnitBall(InOutRandSeed));

		if (Hue > 1.0f)
		{
			Hue -= 1.0f;
		}

		mm::Col3 Color(Val);

		if (Sat > MM_SMALL_FLOAT)
		{
			Hue = mm::Math::Clamp(Hue * 6.0f, 0.0f, 5.9861f);

			int32 Slice = mm::Math::Floor(Hue);
			float S0 = 1.0f - Sat;
			float S1 = 1.0f - (Sat * (Hue - Slice));
			float S2 = 1.0f - (Sat * (1.0f - (Hue - Slice)));

			switch (Slice)
			{
				case 0:
					Color.G *= S2;
					Color.B *= S0;
					break;
				case 1:
					Color.R *= S1;
					Color.B *= S0;
					break;
				case 2:
					Color.R *= S0;
					Color.B *= S2;
					break;
				case 3:
					Color.R *= S0;
					Color.G *= S1;
					break;
				case 4:
					Color.R *= S2;
					Color.G *= S0;
					break;
				case 5:
					Color.G *= S0;
					Color.B *= S1;
					break;
			}
		}

		return Color;
	}
};

MM_NAMESPACE_END()
