#pragma once

#include "anm.h"

#include "mm/BinaryArray.h"

MM_NAMESPACE(anm)

struct ExtraTrackRange
{
	float Min;
	float Max;
};

class ExtraTrackSlot : public mm::NoCopy
{
public:
	const char* GetName() const;
	uint32 GetTrackCount() const;
	uint16 GetExtraTrackIndex(const char* InName) const;
	const mm::BinaryArray<const char*>& GetTrackNames() const;
	const mm::BinaryArray<float>& GetTrackValues() const;
	const mm::BinaryArray<anm::ExtraTrackRange>& GetTrackRanges() const;

private:
	const char* Name;
	mm::BinaryArray<const char*> TrackNames;
	mm::BinaryArray<float> TrackValues;
	mm::BinaryArray<anm::ExtraTrackRange> TrackRanges;
};

MM_NAMESPACE_END()
