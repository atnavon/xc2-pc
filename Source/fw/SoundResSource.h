#pragma once

#include "fw.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(fw)

enum SoundResSourceType : uint32
{
	SoundResSourceType_Simple,
	SoundResSourceType_Complex,
};

struct SoundResSourceData
{
	const char* PackName;
	uint32 SourceId;
};

struct SoundResSourceBase
{
	const char* Name;
	fw::SoundResSourceType Type;
};

struct SoundResSourceSimple : fw::SoundResSourceBase
{
	fw::SoundResSourceData Data;
};

struct SoundResSourceComplexPermutation
{
	fw::SoundResSourceData Data;
	mm::BinaryArray<int> VariableValues;
};

struct SoundResSourceComplex : fw::SoundResSourceBase
{
	mm::BinaryArray<const char*> VariableNames;
	mm::BinaryArray<fw::SoundResSourceComplexPermutation> Permutations;
};

class SoundResSource : public mm::NoCopy
{
public:
	static fw::SoundResSource* Import(const void* InBinData);

	explicit SoundResSource(mm::BinarySerialize);
	~SoundResSource();
	const mm::BinaryArray<fw::SoundResSourceSimple>& GetSimpleSources() const;
	const mm::BinaryArray<fw::SoundResSourceComplex>& GetComplexSources() const;

private:
	mm::BinaryArray<fw::SoundResSourceSimple> SimpleSources;
	mm::BinaryArray<fw::SoundResSourceComplex> ComplexSources;
};

MM_NAMESPACE_END()
