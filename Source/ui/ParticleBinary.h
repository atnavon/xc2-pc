#pragma once

#include "ui.h"

MM_NAMESPACE(ui)
MM_NAMESPACE(bin)

inline constexpr uint32 UIP_MAGIC = ' PIU';

struct ParticleData
{
	uint32 Magic;
	uint32 Version;
	uint32 ParamDataOffset;
};

struct ParticleParamData
{
	uint32 ParamCount;
};

enum ParticleParamType : uint32
{
	ParticleParamType_None,
	ParticleParamType_StartScale,
	ParticleParamType_EndScale,
	ParticleParamType_StartRotation,
	ParticleParamType_EndRotation,
	ParticleParamType_StartRed,
	ParticleParamType_StartGreen,
	ParticleParamType_StartBlue,
	ParticleParamType_StartAlpha,
	ParticleParamType_EndRed,
	ParticleParamType_EndGreen,
	ParticleParamType_EndBlue,
	ParticleParamType_EndAlpha,
	ParticleParamType_Duration,
	ParticleParamType_Life,
	ParticleParamType_EmitCount,
	ParticleParamType_EmitAngle,
	ParticleParamType_EmitSpeed,
	ParticleParamType_EmitSpreadX,
	ParticleParamType_EmitSpreadY,
	ParticleParamType_AccelerationX,
	ParticleParamType_AccelerationY,
	ParticleParamType_LinearImpulse,
	ParticleParamType_AngularImpulse,
};

struct ParticleParam
{
	ParticleParamType Type;
	float Value1;
	float Value2;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
