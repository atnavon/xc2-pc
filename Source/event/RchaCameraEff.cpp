#include "RchaCameraEff.h"

event::RchaCameraEff::RchaCameraEff()
{
	for (uint32 i = 0; i < event::RchaCameraEffTrack_COUNT; ++i)
	{
		TrackIndices[i] = NO_INDEX;
	}
}

event::RchaCameraEff::~RchaCameraEff()
{
}

static constexpr const char* TrackNames[] =
{
	"camAtr/ColFilter",
	"camAtr/ColFilterNear",
	"camAtr/ColFilterFar",
	"camAtr/ColFilterFr",
};

bool event::RchaCameraEff::Initialize(const void* InBinData)
{
	event::RchaNode::Initialize(InBinData);

	bAnyTracks = false;

	for (uint32 i = 0; i < Tracks.GetSize(); ++i)
	{
		event::RchaTrack& Track = Tracks[i];

		for (uint32 j = 0; j < event::RchaCameraEffTrack_COUNT; ++j)
		{
			if (Track.NameHash == HashString(TrackNames[j]))
			{
				Track.Name = TrackNames[j];
				TrackIndices[j] = i;
				bAnyTracks = true;

				break;
			}
		}
	}

	return bAnyTracks;
}

float event::RchaCameraEff::GetValue(event::RchaCameraEffTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValue(TrackIndex, InFrame, InFlags);
}

int32 event::RchaCameraEff::GetValueInt(event::RchaCameraEffTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValueInt(TrackIndex, InFrame, InFlags);
}

bool event::RchaCameraEff::GetValueBool(event::RchaCameraEffTrack InTrack, float InFrame, bool bInDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return bInDefaultValue;
	}

	return GetTrackValue(TrackIndex, InFrame, InFlags) > 0.9f;
}

uint32 event::RchaCameraEff::GetColorFilter(float InFrame) const
{
	return GetValueInt(event::RchaCameraEffTrack_ColorFilter, InFrame, 0);
}

uint32 event::RchaCameraEff::GetColorFilterNearId(float InFrame) const
{
	return GetValueInt(event::RchaCameraEffTrack_ColorFilterNearId, InFrame, 0);
}

uint32 event::RchaCameraEff::GetColorFilterFarId(float InFrame) const
{
	return GetValueInt(event::RchaCameraEffTrack_ColorFilterFarId, InFrame, 0);
}

float event::RchaCameraEff::GetColorFilterDuration(float InFrame) const
{
	return GetValue(event::RchaCameraEffTrack_ColorFilterDuration, InFrame, 0.0f);
}
