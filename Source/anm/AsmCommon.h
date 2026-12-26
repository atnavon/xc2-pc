#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

enum AsmTransitionType : uint32
{
	AsmTransitionType_Continue,
	AsmTransitionType_Match,
	AsmTransitionType_Random,
	AsmTransitionType_Overlap,
};

struct AsmTransitionParams
{
	anm::AsmTransitionType Type;
	float StartTime;
	float Duration;
};

enum AsmBlendCurve : uint32
{
	AsmBlendCurve_Linear,
	AsmBlendCurve_Smooth,
};

enum AsmBlendMode : uint32
{
	AsmBlendMode_Fade,
	AsmBlendMode_Crossfade,
};

struct AsmBlendParams
{
	float Duration;
	anm::AsmBlendCurve Curve;
	anm::AsmBlendMode Mode;
};

inline constexpr uint32 NOTIFY_LAYER_MAX = 5;

enum AsmNotifyDataType : uint32
{
	AsmNotifyDataType_Int,
	AsmNotifyDataType_String,
	AsmNotifyDataType_Custom,
};

struct AsmNotify
{
	const char* Name;
	anm::AsmNotifyDataType DataType;
	union
	{
		int32 Int;
		const char* String;
		const void* Custom;
	} Data;
};

struct AsmFrameNotify
{
	float Time = 0.0f;
	anm::AsmNotify Notify;
};

MM_NAMESPACE_END()
