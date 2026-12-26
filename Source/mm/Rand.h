#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class ThreadRand : public mm::NoInstance
{
public:
	static void Seed(uint64 InSeed);
	static bool Bool();
	static int32 Int(int32 InMax);
	static int32 Int(int32 InMin, int32 InMax);
	static int32 IntExc(int32 InMax);
	static int32 IntExc(int32 InMin, int32 InMax);
	static uint32 UInt(uint32 InMax);
	static uint32 UInt(uint32 InMin, uint32 InMax);
	static uint32 UIntExc(uint32 InMax);
	static uint32 UIntExc(uint32 InMin, uint32 InMax);
	static float Float();
	static float Float(float InMax);
	static float Float(float InMin, float InMax);
};

class Rand
{
public:
	void Seed(uint64 InSeed);
	bool Bool();
	int32 Int(int32 InMax);
	int32 Int(int32 InMin, int32 InMax);
	int32 IntExc(int32 InMax);
	int32 IntExc(int32 InMin, int32 InMax);
	uint32 UInt(uint32 InMax);
	uint32 UInt(uint32 InMin, uint32 InMax);
	uint32 UIntExc(uint32 InMax);
	uint32 UIntExc(uint32 InMin, uint32 InMax);
	float Float();
	float Float(float InMax);
	float Float(float InMin, float InMax);

private:
	uint64 State[4] = { 0x6A09E667F3BCC909ULL, 0xBB67AE8584CAA73BULL, 0x3C6EF372FE94F82BULL, 0xA54FF53A5F1D36F1ULL };
};

MM_NAMESPACE_END()
