#include "RchaEffect.h"

event::RchaEffect::RchaEffect()
{
	for (uint32 i = 0; i < event::RchaEffectTrack_COUNT; ++i)
	{
		TrackIndices[i] = NO_INDEX;
	}
}

event::RchaEffect::~RchaEffect()
{
}

static constexpr const char* TrackNames[] =
{
	"eff/translate_x",
	"eff/translate_y",
	"eff/translate_z",
	"eff/rotate_x",
	"eff/rotate_y",
	"eff/rotate_z",
	"eff/scale_x",
	"eff/scale_y",
	"eff/scale_z",
	"effAtr/translate_x",
	"effAtr/translate_y",
	"effAtr/translate_z",
	"effAtr/rotate_x",
	"effAtr/rotate_y",
	"effAtr/rotate_z",
	"effAtr/scale_x",
	"effAtr/scale_y",
	"effAtr/scale_z",
	"effAtr/end",
	"effAtr/kill",
};

bool event::RchaEffect::Initialize(const void* InBinData)
{
	event::RchaNode::Initialize(InBinData);

	bAnyTracks = false;

	for (uint32 i = 0; i < Tracks.GetSize(); ++i)
	{
		event::RchaTrack& Track = Tracks[i];

		for (uint32 j = 0; j < event::RchaEffectTrack_COUNT; ++j)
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

float event::RchaEffect::GetValue(event::RchaEffectTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValue(TrackIndex, InFrame, InFlags);
}

int32 event::RchaEffect::GetValueInt(event::RchaEffectTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValueInt(TrackIndex, InFrame, InFlags);
}

bool event::RchaEffect::GetValueBool(event::RchaEffectTrack InTrack, float InFrame, bool bInDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return bInDefaultValue;
	}

	return GetTrackValue(TrackIndex, mm::Math::Floor(InFrame), InFlags) > 0.8f;
}

mm::Vec3 event::RchaEffect::GetPosition(float InFrame) const
{
	return GetTrackVector(&TrackIndices[event::RchaEffectTrack_TranslateX], HoldFrame(InFrame, event::RchaHoldFlag_Position), event::RchaNodeSampleFlag_None);
}

mm::Vec3 event::RchaEffect::GetRotation(float InFrame) const
{
	const uint32* RotationTracks = &TrackIndices[event::RchaEffectTrack_RotateX];

	InFrame = HoldFrame(InFrame, event::RchaHoldFlag_Rotation);

	if (InFrame == mm::Math::Floor(InFrame))
	{
		return GetTrackVector(RotationTracks, InFrame, event::RchaNodeSampleFlag_RotationAxis);
	}

	return mm::Quat::ToYawPitchRoll(GetTrackRotation(RotationTracks, InFrame));
}

mm::Vec3 event::RchaEffect::GetScale(float InFrame) const
{
	mm::Vec3 Scale;

	Scale.X = GetValue(event::RchaEffectTrack_ScaleX, InFrame, 0.0f);
	Scale.Y = GetValue(event::RchaEffectTrack_ScaleY, InFrame, 0.0f);
	Scale.Z = GetValue(event::RchaEffectTrack_ScaleZ, InFrame, 0.0f);

	return Scale;
}

mm::Col4 event::RchaEffect::GetColor(float InFrame) const
{
	mm::Col4 Color;

	Color.R = GetValue(event::RchaEffectTrack_Red, InFrame, 0.0f);
	Color.G = GetValue(event::RchaEffectTrack_Green, InFrame, 0.0f);
	Color.B = GetValue(event::RchaEffectTrack_Blue, InFrame, 0.0f);
	Color.A = GetValue(event::RchaEffectTrack_Alpha, InFrame, 0.0f);

	return Color;
}

float event::RchaEffect::GetSpeed(float InFrame) const
{
	return GetValue(event::RchaEffectTrack_Speed, InFrame, 0.0f);
}

int32 event::RchaEffect::GetSkip(float InFrame) const
{
	return GetValueInt(event::RchaEffectTrack_ProgressStart, InFrame, 0);
}

bool event::RchaEffect::IsKill(float InFrame) const
{
	return GetValueBool(event::RchaEffectTrack_Kill, InFrame, false);
}

bool event::RchaEffect::IsEnd(float InFrame) const
{
	return GetValueBool(event::RchaEffectTrack_End, InFrame, false);
}

bool event::RchaEffect::IsGenerate(float InFrame) const
{
	return GetValueBool(event::RchaEffectTrack_Generate, InFrame, false);
}
