#include "ExtraTrackSlot.h"

const char* anm::ExtraTrackSlot::GetName() const
{
	return Name;
}

uint32 anm::ExtraTrackSlot::GetTrackCount() const
{
	return TrackValues.GetSize();
}

uint16 anm::ExtraTrackSlot::GetExtraTrackIndex(const char* InName) const
{
	uint32 Index = TrackNames.BinarySearch([InName](const char* IterName)
	{
		return mm::String::Compare(IterName, InName);
	});

	return mm::IndexCast<uint16>(Index);
}

const mm::BinaryArray<const char*>& anm::ExtraTrackSlot::GetTrackNames() const
{
	return TrackNames;
}

const mm::BinaryArray<float>& anm::ExtraTrackSlot::GetTrackValues() const
{
	return TrackValues;
}

const mm::BinaryArray<anm::ExtraTrackRange>& anm::ExtraTrackSlot::GetTrackRanges() const
{
	return TrackRanges;
}
