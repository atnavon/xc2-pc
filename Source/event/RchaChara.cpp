#include "RchaChara.h"

event::RchaChara::RchaChara()
{
	for (uint32 i = 0; i < event::RchaCharaTrack_COUNT; ++i)
	{
		TrackIndices[i] = NO_INDEX;
	}
}

event::RchaChara::~RchaChara()
{
}

static constexpr const char* TrackNames[] =
{
	"dmy",
	"ptExAnm/DynamicsBlend",
	"ptExAnm/WeaponDisp",
	"ptExAnm/WeaponMount",
	"ptExAnm/WeaponBattle",
	"ptExAnm/WeaponSpMot",
	"ptExAnm/WeaponTranslateX",
	"ptExAnm/WeaponTranslateY",
	"ptExAnm/WeaponTranslateZ",
	"ptExAnm/WeaponRotateX",
	"ptExAnm/WeaponRotateY",
	"ptExAnm/WeaponRotateZ",
	"ptExAnm/WeaponScale",
	"ptExAnm/FootEffectL",
	"ptExAnm/FootEffectR",
	"ptExAnm/AO_actionid",
	"ptExAnm/AO_facePrisetType",
	"ptExAnm/AO_eyeType",
	"ptExAnm/AO_translate_x",
	"ptExAnm/AO_translate_y",
	"ptExAnm/AO_translate_z",
	"ptExAnm/AO_rotate_x",
	"ptExAnm/AO_rotate_y",
	"ptExAnm/AO_rotate_z",
	"ptExAnm/AO_scale",
	"ptExAnm/AOTGT_enable",
	"ptExAnm/AOTGT_translate_x",
	"ptExAnm/AOTGT_translate_y",
	"ptExAnm/AOTGT_translate_z",
};

bool event::RchaChara::Initialize(const void* InBinData)
{
	event::RchaNode::Initialize(InBinData);

	bAnyTracks = false;

	for (uint32 i = 0; i < Tracks.GetSize(); ++i)
	{
		event::RchaTrack& Track = Tracks[i];

		for (uint32 j = 0; j < event::RchaCharaTrack_COUNT; ++j)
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

float event::RchaChara::GetValue(event::RchaCharaTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValue(TrackIndex, InFrame, InFlags);
}

int32 event::RchaChara::GetValueInt(event::RchaCharaTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValueInt(TrackIndex, InFrame, InFlags);
}

float event::RchaChara::GetDynamicsBlendWeight(float InFrame) const
{
	return GetValue(event::RchaCharaTrack_DynamicsBlend, InFrame, 0.0f);
}

int32 event::RchaChara::GetWeaponDisp(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_WeaponDisp, InFrame, 0);
}

int32 event::RchaChara::GetWeaponMount(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_WeaponMount, InFrame, 0);
}

int32 event::RchaChara::GetWeaponBattle(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_WeaponBattle, InFrame, 0);
}

bool event::RchaChara::IsWeaponAnimation(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_WeaponAnimation, InFrame, 0) != 0;
}

mm::Vec3 event::RchaChara::GetWeaponPosition(float InFrame) const
{
	return GetTrackVector(&TrackIndices[event::RchaCharaTrack_WeaponTranslateX], HoldFrame(InFrame, event::RchaHoldFlag_WeaponPosition), event::RchaNodeSampleFlag_None);
}

mm::Quat event::RchaChara::GetWeaponRotation(float InFrame) const
{
	return GetTrackRotation(&TrackIndices[event::RchaCharaTrack_WeaponRotateX], HoldFrame(InFrame, event::RchaHoldFlag_WeaponRotation));
}

float event::RchaChara::GetWeaponScale(float InFrame) const
{
	return GetValue(event::RchaCharaTrack_WeaponScale, InFrame, 1.0f);
}

int32 event::RchaChara::GetFootEffectLeft(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_FootEffectL, InFrame, 0);
}

int32 event::RchaChara::GetFootEffectRight(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_FootEffectR, InFrame, 0);
}

int32 event::RchaChara::GetActionType(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_ActionType, InFrame, 0);
}

mm::Vec3 event::RchaChara::GetObjectPosition(float InFrame) const
{
	return GetTrackVector(&TrackIndices[event::RchaCharaTrack_TranslateX], HoldFrame(InFrame, event::RchaHoldFlag_Position), event::RchaNodeSampleFlag_None);
}

mm::Quat event::RchaChara::GetObjectRotation(float InFrame) const
{
	return GetTrackRotation(&TrackIndices[event::RchaCharaTrack_RotateX], HoldFrame(InFrame, event::RchaHoldFlag_Rotation));
}

float event::RchaChara::GetObjectScale(float InFrame) const
{
	return GetValue(event::RchaCharaTrack_Scale, InFrame, 1.0f);
}

bool event::RchaChara::IsTarget(float InFrame) const
{
	return GetValueInt(event::RchaCharaTrack_Target, InFrame, 0) == 1;
}

mm::Vec3 event::RchaChara::GetTarget(float InFrame) const
{
	return GetTrackVector(&TrackIndices[event::RchaCharaTrack_TargetTranslateX], HoldFrame(InFrame, event::RchaHoldFlag_Target), event::RchaNodeSampleFlag_None);
}

int32 event::RchaChara::GetPartDisp(const char* InName, float InFrame) const
{
	mm::Str64 TrackName = mm::Str64::Concat("ptVisAnm/", InName);
	uint32 NameHash = HashString(TrackName);
	uint32 TrackIndex = NO_INDEX;

	for (uint32 i = 0; i < Tracks.GetSize(); ++i)
	{
		const event::RchaTrack& Track = Tracks[i];

		if (Track.NameHash == NameHash)
		{
			TrackIndex = i;

			break;
		}
	}

	if (TrackIndex == NO_INDEX)
	{
		return 0;
	}

	return GetTrackValueInt(TrackIndex, InFrame, event::RchaNodeSampleFlag_None);
}
