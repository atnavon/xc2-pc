#pragma once

#include "ptlib.h"

MM_NAMESPACE(ptlib)

class NoiseUtil : public mm::NoInstance
{
public:
	static mm::Vec3 Noise3D(const mm::Vec3& InPosition, float InInputFrequency, float InOutputAmplitude, uint32 InOctaveCount);
	static float Noise(float InX, float InY, float InZ);
};

MM_NAMESPACE_END()
