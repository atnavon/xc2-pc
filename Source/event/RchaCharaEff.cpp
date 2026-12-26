#include "RchaCharaEff.h"

event::RchaCharaEff::RchaCharaEff()
{
	for (uint32 i = 0; i < event::RchaCharaEffTrack_COUNT; ++i)
	{
		TrackIndices[i] = NO_INDEX;
	}
}

event::RchaCharaEff::~RchaCharaEff()
{
}

static constexpr const char* TrackNames[] =
{
	"chrEff/VolumeFade",
	"chrEff/VolumeFadeId",
	"chrEff/VolumeFadeUVWScaleX",
	"chrEff/VolumeFadeUVWScaleY",
	"chrEff/VolumeFadeUVWScaleZ",
	"chrEff/VolumeFadeCenterPosX",
	"chrEff/VolumeFadeCenterPosY",
	"chrEff/VolumeFadeCenterPosZ",
	"chrEff/VolumeFadeDistance",
	"chrEff/VolumeFadeDirectivity",
	"chrEff/VolumeFadeMeshNo",
	"chrEff/VolumeFadeRatio",
	"chrEff/RimBloom",
	"chrEff/RimBloomId",
	"chrEff/AfterImage",
	"chrEff/AfterImageId1",
	"chrEff/AfterImageId2",
	"chrEff/AfterImageCaptureFrame",
	"chrEff/AfterImageExistFrame",
	"chrEff/AfterImageFadeOutFrame",
};

bool event::RchaCharaEff::Initialize(const void* InBinData)
{
	event::RchaNode::Initialize(InBinData);

	bAnyTracks = false;

	for (uint32 i = 0; i < Tracks.GetSize(); ++i)
	{
		event::RchaTrack& Track = Tracks[i];

		for (uint32 j = 0; j < event::RchaCharaEffTrack_COUNT; ++j)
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

float event::RchaCharaEff::GetValue(event::RchaCharaEffTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValue(TrackIndex, InFrame, InFlags);
}

int32 event::RchaCharaEff::GetValueInt(event::RchaCharaEffTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValueInt(TrackIndex, InFrame, InFlags);
}

uint32 event::RchaCharaEff::GetVolumeFade(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_VolumeFade, InFrame, 0);
}

uint32 event::RchaCharaEff::GetVolumeFadeId(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_VolumeFadeId, InFrame, 0);
}

mm::Vec3 event::RchaCharaEff::GetVolumeFadeScale(float InFrame) const
{
	mm::Vec3 Position;

	Position.X = GetValue(event::RchaCharaEffTrack_VolumeFadeUVWScaleX, InFrame, 0.0f);
	Position.Y = GetValue(event::RchaCharaEffTrack_VolumeFadeUVWScaleY, InFrame, 0.0f);
	Position.Z = GetValue(event::RchaCharaEffTrack_VolumeFadeUVWScaleZ, InFrame, 0.0f);

	return Position;
}

mm::Vec3 event::RchaCharaEff::GetVolumeFadeCenter(float InFrame) const
{
	mm::Vec3 Position;

	Position.X = GetValue(event::RchaCharaEffTrack_VolumeFadeCenterPosX, InFrame, 0.0f);
	Position.Y = GetValue(event::RchaCharaEffTrack_VolumeFadeCenterPosY, InFrame, 0.0f);
	Position.Z = GetValue(event::RchaCharaEffTrack_VolumeFadeCenterPosZ, InFrame, 0.0f);

	return Position;
}

float event::RchaCharaEff::GetVolumeFadeDistance(float InFrame) const
{
	return GetValue(event::RchaCharaEffTrack_VolumeFadeDistance, InFrame, 0);
}

float event::RchaCharaEff::GetVolumeFadeDirectivity(float InFrame) const
{
	return GetValue(event::RchaCharaEffTrack_VolumeFadeDirectivity, InFrame, 0);
}

int32 event::RchaCharaEff::GetVolumeFadeMeshIndex(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_VolumeFadeMeshIndex, InFrame, 0);
}

float event::RchaCharaEff::GetVolumeFadeRatio(float InFrame) const
{
	return GetValue(event::RchaCharaEffTrack_VolumeFadeRatio, InFrame, 0);
}

uint32 event::RchaCharaEff::GetRimBloom(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_RimBloom, InFrame, 0);
}

uint32 event::RchaCharaEff::GetRimBloomId(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_RimBloomId, InFrame, 0);
}

uint32 event::RchaCharaEff::GetAfterImage(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_AfterImage, InFrame, 0);
}

uint32 event::RchaCharaEff::GetAfterImageStartId(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_AfterImageId1, InFrame, 0);
}

uint32 event::RchaCharaEff::GetAfterImageEndId(float InFrame) const
{
	return GetValueInt(event::RchaCharaEffTrack_AfterImageId2, InFrame, 0);
}

float event::RchaCharaEff::GetAfterImageCaptureFrame(float InFrame) const
{
	return GetValue(event::RchaCharaEffTrack_AfterImageCaptureFrame, InFrame, 30.0f);
}

float event::RchaCharaEff::GetAfterImageExistFrame(float InFrame) const
{
	return GetValue(event::RchaCharaEffTrack_AfterImageExistFrame, InFrame, 15.0f);
}

float event::RchaCharaEff::GetAfterImageFadeOutFrame(float InFrame) const
{
	return GetValue(event::RchaCharaEffTrack_AfterImageFadeOutFrame, InFrame, 0.7f);
}
