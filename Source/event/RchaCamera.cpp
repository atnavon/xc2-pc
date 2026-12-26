#include "RchaCamera.h"

event::RchaCamera::RchaCamera()
{
	for (uint32 i = 0; i < event::RchaCameraTrack_COUNT; ++i)
	{
		TrackIndices[i] = NO_INDEX;
	}
}

event::RchaCamera::~RchaCamera()
{
}

static constexpr const char* TrackNames[] =
{
	"cam/translate_x",
	"cam/translate_y",
	"cam/translate_z",
	"cam/rotate_x",
	"cam/rotate_y",
	"cam/rotate_z",
	"cam/rotate_order",
	"camAtr/translate_x",
	"camAtr/translate_y",
	"camAtr/translate_z",
	"camAtr/Dof",
	"camAtr/DofDistance",
	"camAtr/DofRange",
	"camAtr/DofPixel",
	"camAtr/DofLens",
	"camAtr/DofStrength",
	"camAtr/DofBlend",
	"camAtr/DofPixelLv",
	"camAtr/DofHlv",
	"camAtr/MBlur",
	"camAtr/MBlur_Str",
	"camAtr/MBlur_Sub",
	"camAtr/SM_Vis",
	"camAtr/Clock",
	"camAtr/ClockHour",
	"camAtr/Wtr",
	"camAtr/WtrType",
	"camAtr/WtrFade",
	"camAtr/CamLGT",
	"camAtr/NearFar",
};

bool event::RchaCamera::Initialize(const void* InBinData)
{
	event::RchaNode::Initialize(InBinData);

	bAnyTracks = false;

	for (uint32 i = 0; i < Tracks.GetSize(); ++i)
	{
		event::RchaTrack& Track = Tracks[i];

		for (uint32 j = 0; j < event::RchaCameraTrack_COUNT; ++j)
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

float event::RchaCamera::GetValue(event::RchaCameraTrack InTrack, float InFrame, float InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValue(TrackIndex, InFrame, InFlags);
}

int32 event::RchaCamera::GetValueInt(event::RchaCameraTrack InTrack, float InFrame, int32 InDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return InDefaultValue;
	}

	return GetTrackValueInt(TrackIndex, InFrame, InFlags);
}

bool event::RchaCamera::GetValueBool(event::RchaCameraTrack InTrack, float InFrame, bool bInDefaultValue, event::RchaNodeSampleFlags InFlags) const
{
	uint32 TrackIndex = TrackIndices[InTrack];

	if (TrackIndex == NO_INDEX)
	{
		return bInDefaultValue;
	}

	return GetTrackValue(TrackIndex, mm::Math::Floor(InFrame), InFlags) > 0.9f;
}

mm::Vec3 event::RchaCamera::GetPosition(float InFrame) const
{
	mm::Vec3 Position;

	Position.X = GetValue(event::RchaCameraTrack_TranslateX, InFrame, 0.0f);
	Position.Y = GetValue(event::RchaCameraTrack_TranslateY, InFrame, 0.0f);
	Position.Z = GetValue(event::RchaCameraTrack_TranslateZ, InFrame, 0.0f);

	return Position;
}

mm::Vec3 event::RchaCamera::GetRotation(float InFrame) const
{
	mm::Vec3 Rotation;

	Rotation.X = GetValue(event::RchaCameraTrack_RotateX, InFrame, 0.0f, event::RchaNodeSampleFlag_RotationAxis);
	Rotation.Y = GetValue(event::RchaCameraTrack_RotateY, InFrame, 0.0f, event::RchaNodeSampleFlag_RotationAxis);
	Rotation.Z = GetValue(event::RchaCameraTrack_RotateZ, InFrame, 0.0f, event::RchaNodeSampleFlag_RotationAxis);

	return Rotation;
}

mm::Mat44 event::RchaCamera::GetRotationMatrix(float InFrame) const
{
	float FrameLow = mm::Math::Floor(InFrame);

	if (InFrame != FrameLow)
	{
		mm::Quat Rotation = mm::Quat::RotationMatrix(GetRotationMatrix(FrameLow));
		mm::Quat NextRotation = mm::Quat::RotationMatrix(GetRotationMatrix(FrameLow + 1.0f));

		return mm::Mat44::Rotation(mm::Quat::SlerpShortest(Rotation, NextRotation, InFrame - FrameLow));
	}

	mm::Vec3 Rotation = GetRotation(FrameLow);
	mm::Mat44 RotationMatrixX = mm::Mat44::Pitch(Rotation.X);
	mm::Mat44 RotationMatrixY = mm::Mat44::Yaw(Rotation.Y);
	mm::Mat44 RotationMatrixZ = mm::Mat44::Roll(Rotation.Z);
	mm::Mat44 RotationMatrix;

	switch (GetRotationOrder(FrameLow))
	{
		case 0:
			RotationMatrix = mm::Mat44::Mul(RotationMatrixX, mm::Mat44::Mul(RotationMatrixY, RotationMatrixZ));
			break;
		case 1:
			RotationMatrix = mm::Mat44::Mul(RotationMatrixY, mm::Mat44::Mul(RotationMatrixZ, RotationMatrixX));
			break;
		case 2:
			RotationMatrix = mm::Mat44::Mul(RotationMatrixZ, mm::Mat44::Mul(RotationMatrixX, RotationMatrixY));
			break;
		case 3:
			RotationMatrix = mm::Mat44::Mul(RotationMatrixX, mm::Mat44::Mul(RotationMatrixZ, RotationMatrixY));
			break;
		case 4:
			RotationMatrix = mm::Mat44::Mul(RotationMatrixY, mm::Mat44::Mul(RotationMatrixX, RotationMatrixZ));
			break;
		case 5:
			RotationMatrix = mm::Mat44::Mul(RotationMatrixZ, mm::Mat44::Mul(RotationMatrixY, RotationMatrixX));
			break;
		default:
			MM_UNREACHABLE();
	}

	return RotationMatrix;
}

uint32 event::RchaCamera::GetRotationOrder(float InFrame) const
{
	return GetValueInt(event::RchaCameraTrack_RotateOrder, InFrame, 0);
}

float event::RchaCamera::GetFov(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_Fov, InFrame, 30.0f);
}

bool event::RchaCamera::IsEnableDepthOfField(float InFrame) const
{
	return GetValueBool(event::RchaCameraTrack_DepthOfField, InFrame, false);
}

float event::RchaCamera::GetDepthOfFieldDistance(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_DepthOfFieldDistance, InFrame, 20.0f);
}

float event::RchaCamera::GetDepthOfFieldRange(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_DepthOfFieldRange, InFrame, 40.0f);
}

float event::RchaCamera::GetDepthOfFieldPixelRatio(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_DepthOfFieldPixel, InFrame, 5.0f);
}

float event::RchaCamera::GetDepthOfFieldAperture(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_DepthOfFieldLens, InFrame, 0.6f);
}

float event::RchaCamera::GetDepthOfFieldStrength(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_DepthOfFieldStrength, InFrame, 4.0f);
}

float event::RchaCamera::GetDepthOfFieldBlend(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_DepthOfFieldBlend, InFrame, 1.0f);
}

int32 event::RchaCamera::GetDepthOfFieldScaleLevel(float InFrame) const
{
	return GetValueInt(event::RchaCameraTrack_DepthOfFieldPixelLv, InFrame, 0);
}

bool event::RchaCamera::IsDepthOfFieldHighQuality(float InFrame) const
{
	return GetValueBool(event::RchaCameraTrack_DepthOfFieldHlv, InFrame, false);
}

bool event::RchaCamera::IsEnableMotionBlur(float InFrame) const
{
	return GetValueBool(event::RchaCameraTrack_MotionBlur, InFrame, false);
}

float event::RchaCamera::GetMotionBlurStrength(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_MotionBlurStrength, InFrame, 0.5f);
}

float event::RchaCamera::GetMotionBlurThreshold(float InFrame) const
{
	return GetValue(event::RchaCameraTrack_MotionBlurThreshold, InFrame, 0.1f);
}

bool event::RchaCamera::IsEnableTime(float InFrame) const
{
	return GetValueBool(event::RchaCameraTrack_Clock, InFrame, false);
}

float event::RchaCamera::GetTime(float InFrame) const
{
	return mm::Math::Clamp(GetValue(event::RchaCameraTrack_ClockHour, InFrame, 0.0f), 0.0f, 24.0f);
}

bool event::RchaCamera::IsEnableWeather(float InFrame) const
{
	return GetValueBool(event::RchaCameraTrack_Weather, InFrame, false);
}

uint32 event::RchaCamera::GetWeatherIndex(float InFrame) const
{
	return GetValueInt(event::RchaCameraTrack_WeatherType, InFrame, 0);
}

uint32 event::RchaCamera::GetWeatherFadeDuration(float InFrame) const
{
	return GetValueInt(event::RchaCameraTrack_WeatherFade, InFrame, 0);
}

uint32 event::RchaCamera::GetNearFarId(float InFrame) const
{
	return GetValueInt(event::RchaCameraTrack_NearFar, InFrame, 0);
}
