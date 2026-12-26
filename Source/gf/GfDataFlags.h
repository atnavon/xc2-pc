#pragma once

#include "gf.h"

#include "GfFlags.h"
#include "GfSingleton.h"

MM_NAMESPACE(gf)

class GfDataFlags : public GfSingleton<GfDataFlags>
{
public:
	static void Clear();
	static void SetSize(uint32 InSize, uint32 InIndex, uint32 InValue);
	static void SetSize(GfFlagsData& InFlagsData, uint32 InSize, uint32 InIndex, uint32 InValue);
	static void Set(GfFlag1 InFlag, uint8 InValue);
	static void Set(GfFlag1 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag1 InFlag, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag1 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlag2 InFlag, uint8 InValue);
	static void Set(GfFlag2 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag2 InFlag, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag2 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlag4 InFlag, uint8 InValue);
	static void Set(GfFlag4 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag4 InFlag, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag4 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlag8 InFlag, uint8 InValue);
	static void Set(GfFlag8 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag8 InFlag, uint8 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag8 InFlag, uint32 InIndex, uint8 InValue);
	static void Set(GfFlag16 InFlag, uint16 InValue);
	static void Set(GfFlag16 InFlag, uint32 InIndex, uint16 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag16 InFlag, uint16 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag16 InFlag, uint32 InIndex, uint16 InValue);
	static void Set(GfFlag32 InFlag, uint32 InValue);
	static void Set(GfFlag32 InFlag, uint32 InIndex, uint32 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InValue);
	static void Set(GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InIndex, uint32 InValue);
	static uint32 GetSize(uint32 InSize, uint32 InIndex);
	static uint32 GetSize(const GfFlagsData& InFlagsData, uint32 InSize, uint32 InIndex);
	static uint8 Get(GfFlag1 InFlag);
	static uint8 Get(GfFlag1 InFlag, uint32 InIndex);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag1 InFlag);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag1 InFlag, uint32 InIndex);
	static uint8 Get(GfFlag2 InFlag);
	static uint8 Get(GfFlag2 InFlag, uint32 InIndex);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag2 InFlag);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag2 InFlag, uint32 InIndex);
	static uint8 Get(GfFlag4 InFlag);
	static uint8 Get(GfFlag4 InFlag, uint32 InIndex);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag4 InFlag);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag4 InFlag, uint32 InIndex);
	static uint8 Get(GfFlag8 InFlag);
	static uint8 Get(GfFlag8 InFlag, uint32 InIndex);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag8 InFlag);
	static uint8 Get(const GfFlagsData& InFlagsData, GfFlag8 InFlag, uint32 InIndex);
	static uint16 Get(GfFlag16 InFlag);
	static uint16 Get(GfFlag16 InFlag, uint32 InIndex);
	static uint16 Get(const GfFlagsData& InFlagsData, GfFlag16 InFlag);
	static uint16 Get(const GfFlagsData& InFlagsData, GfFlag16 InFlag, uint32 InIndex);
	static uint32 Get(GfFlag32 InFlag);
	static uint32 Get(GfFlag32 InFlag, uint32 InIndex);
	static uint32 Get(const GfFlagsData& InFlagsData, GfFlag32 InFlag);
	static uint32 Get(const GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InIndex);
	static void Add(GfFlag2 InFlag, int32 InValue);
	static void Add(GfFlag2 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag2 InFlag, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag2 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlag4 InFlag, int32 InValue);
	static void Add(GfFlag4 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag4 InFlag, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag4 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlag8 InFlag, int32 InValue);
	static void Add(GfFlag8 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag8 InFlag, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag8 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlag16 InFlag, int32 InValue);
	static void Add(GfFlag16 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag16 InFlag, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag16 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlag32 InFlag, int32 InValue);
	static void Add(GfFlag32 InFlag, uint32 InIndex, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag32 InFlag, int32 InValue);
	static void Add(GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InIndex, int32 InValue);

	GfDataFlags();
	virtual ~GfDataFlags() override;
};

MM_NAMESPACE_END()
