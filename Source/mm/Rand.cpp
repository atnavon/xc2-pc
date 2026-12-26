#include "Rand.h"

static thread_local mm::Rand ThreadRandInstance;

static uint64 Splitmix64(uint64& InOutSeed)
{
	InOutSeed += 0x9E3779B97F4A7C15ULL;

	uint64 Result = InOutSeed;

	Result = (Result ^ (Result >> 30)) * 0xBF58476D1CE4E5B9ULL;
	Result = (Result ^ (Result >> 27)) * 0x94D049BB133111EBULL;
	Result = Result ^ (Result >> 31);

	return Result;
}

static void Xoshiro256Seed(uint64* S, uint64 InSeed)
{
	S[0] = Splitmix64(InSeed);
	S[1] = Splitmix64(InSeed);
	S[2] = Splitmix64(InSeed);
	S[3] = Splitmix64(InSeed);
}

static uint64 Xoshiro256Next(uint64* S)
{
	const uint64 Result = mm::Bit::Rotl(S[1] * 5, 7) * 9;
	const uint64 T = S[1] << 17;

	S[2] ^= S[0];
	S[3] ^= S[1];
	S[1] ^= S[2];
	S[0] ^= S[3];
	S[2] ^= T;
	S[3] = mm::Bit::Rotl(S[3], 45);

	return Result;
}

void mm::ThreadRand::Seed(uint64 InSeed)
{
	ThreadRandInstance.Seed(InSeed);
}

bool mm::ThreadRand::Bool()
{
	return ThreadRandInstance.Bool();
}

int32 mm::ThreadRand::Int(int32 InMax)
{
	return ThreadRandInstance.Int(InMax);
}

int32 mm::ThreadRand::Int(int32 InMin, int32 InMax)
{
	return ThreadRandInstance.Int(InMin, InMax);
}

int32 mm::ThreadRand::IntExc(int32 InMax)
{
	return ThreadRandInstance.IntExc(InMax);
}

int32 mm::ThreadRand::IntExc(int32 InMin, int32 InMax)
{
	return ThreadRandInstance.IntExc(InMin, InMax);
}

uint32 mm::ThreadRand::UInt(uint32 InMax)
{
	return ThreadRandInstance.UInt(InMax);
}

uint32 mm::ThreadRand::UInt(uint32 InMin, uint32 InMax)
{
	return ThreadRandInstance.UInt(InMin, InMax);
}

uint32 mm::ThreadRand::UIntExc(uint32 InMax)
{
	return ThreadRandInstance.UIntExc(InMax);
}

uint32 mm::ThreadRand::UIntExc(uint32 InMin, uint32 InMax)
{
	return ThreadRandInstance.UIntExc(InMin, InMax);
}

float mm::ThreadRand::Float()
{
	return ThreadRandInstance.Float();
}

float mm::ThreadRand::Float(float InMax)
{
	return ThreadRandInstance.Float(InMax);
}

float mm::ThreadRand::Float(float InMin, float InMax)
{
	return ThreadRandInstance.Float(InMin, InMax);
}

void mm::Rand::Seed(uint64 InSeed)
{
	Xoshiro256Seed(State, InSeed);
}

bool mm::Rand::Bool()
{
	return (Xoshiro256Next(State) >> 63) != 0;
}

int32 mm::Rand::Int(int32 InMax)
{
	if (InMax > 0)
	{
		return Int(0, InMax);
	}
	else if (InMax < 0)
	{
		return Int(InMax, 0);
	}
	else
	{
		return 0;
	}
}

int32 mm::Rand::Int(int32 InMin, int32 InMax)
{
	if (InMax > InMin)
	{
		return InMin + (((Xoshiro256Next(State) >> 32) * ((uint64)InMax - (uint64)InMin + 1)) >> 32);
	}
	else
	{
		return InMin;
	}
}

int32 mm::Rand::IntExc(int32 InMax)
{
	if (InMax > 0)
	{
		return Int(InMax - 1);
	}
	else if (InMax < 0)
	{
		return Int(InMax + 1);
	}
	else
	{
		return 0;
	}
}

int32 mm::Rand::IntExc(int32 InMin, int32 InMax)
{
	if (InMax > InMin)
	{
		return Int(InMin, InMax - 1);
	}
	else
	{
		return InMin;
	}
}

uint32 mm::Rand::UInt(uint32 InMax)
{
	return UInt(0, InMax);
}

uint32 mm::Rand::UInt(uint32 InMin, uint32 InMax)
{
	if (InMax > InMin)
	{
		return InMin + (((Xoshiro256Next(State) >> 32) * ((uint64)InMax - (uint64)InMin + 1)) >> 32);
	}
	else
	{
		return InMin;
	}
}

uint32 mm::Rand::UIntExc(uint32 InMax)
{
	if (InMax > 0)
	{
		return UInt(InMax - 1);
	}
	else
	{
		return 0;
	}
}

uint32 mm::Rand::UIntExc(uint32 InMin, uint32 InMax)
{
	if (InMax > InMin)
	{
		return UInt(InMin, InMax - 1);
	}
	else
	{
		return InMin;
	}
}

float mm::Rand::Float()
{
	static constexpr float INV_2_POW_24 = 1.0f / (1U << 24);

	return (Xoshiro256Next(State) >> 40) * INV_2_POW_24;
}

float mm::Rand::Float(float InMax)
{
	return Float() * InMax;
}

float mm::Rand::Float(float InMin, float InMax)
{
	if (InMax > InMin)
	{
		return mm::Math::Lerp(InMin, InMax, Float());
	}
	else
	{
		return InMin;
	}
}
