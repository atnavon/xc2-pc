#include "cloud.h"

void cloud::ClampNoise1(mm::Vec3& InNoisePos)
{
	InNoisePos.X = mm::Math::Fmod(InNoisePos.X, 1.0f);
	InNoisePos.Y = mm::Math::Fmod(InNoisePos.Y, 1.0f);
	InNoisePos.Z = mm::Math::Fmod(InNoisePos.Z, 1.0f);
}

void cloud::ClampNoise2(mm::Vec3& InNoisePos)
{
	InNoisePos.X = mm::Math::Fmod(InNoisePos.X, 256.0f);
	InNoisePos.Y = mm::Math::Fmod(InNoisePos.Y, 256.0f);

	if (InNoisePos.Z <= -4352.0f)
	{
		InNoisePos.Z -= -4352.0f;
	}
	else if (InNoisePos.Z >= 4352.0f)
	{
		InNoisePos.Z += -4352.0f;
	}
}
