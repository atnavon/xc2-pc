#pragma once

#include "ml.h"

#include "DrMdoCtlMatBinary.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrMdoCtlNomData : DrMdoCtlMatData
{
	MM_UNUSED_FIELD(uint32);
	uint32 StreamingDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 CloudDataOffset;
	uint32 LightDataOffset;
};

struct DrMdoCtlNomLightData
{
	MM_UNUSED_FIELD(uint32);
	uint32 LightCount;
	uint32 LightsOffset;
	uint32 MatricesOffset;
};

enum DrMdoCtlNomLightFlags : uint16
{
	DrMdoCtlNomLightFlag_None = 0x0,
	DrMdoCtlNomLightFlag_Subtract = 0x2,
};

enum DrMdoCtlNomLightType : uint16
{
	DrMdoCtlNomLightType_Point,
	DrMdoCtlNomLightType_Spot,
};

struct DrMdoCtlNomLight
{
	MM_UNUSED_FIELD(uint32);
	DrMdoCtlNomLightFlags Flags;
	DrMdoCtlNomLightType Type;
	DirectX::XMFLOAT3 Color;
	float Intensity;
	float Specular;
	float FalloffStart;
	float Falloff;
	float InnerAngleRatio;
	float Angle;
	float Size;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
