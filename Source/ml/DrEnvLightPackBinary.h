#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

inline constexpr uint32 DLGT_MAGIC = 'TGLD';
inline constexpr uint32 DLGT_VERSION = 10008;

enum DrEnvLightPackFlags : uint32
{
	DrEnvLightPackFlag_None = 0x0,
	DrEnvLightPackFlag_DEPRECATED_LocalIBL = 0x80,
	DrEnvLightPackFlag_ClipList = 0x10000,
};

struct DrEnvLightPackData
{
	uint32 Magic;
	uint32 Version;
	uint32 LightDataOffset;
	uint32 LightInstanceDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 FogDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 TimeDataOffset;
	uint32 AnimDataOffset;
	uint32 ZoneDataOffset;
	DrEnvLightPackFlags Flags;
	uint32 ClipListOffset;
};

struct DrEnvLightData
{
	uint32 LightCount;
	uint32 LightsOffset;
	uint32 DEPRECATED_TexturesOffset;
	uint32 DEPRECATED_TextureCount;
	uint32 AmbientLightCount;
	uint32 DirectionalLightCount;
	uint32 PointLightCount;
	uint32 SpotLightCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 AnimDataOffset;
	uint32 DEPRECATED_LocalIBLLightCount;
};

enum DrEnvLightType : uint32
{
	DrEnvLightType_Ambient = 0,
	DrEnvLightType_Directional = 1,
	DrEnvLightType_Point = 2,
	DrEnvLightType_Spot = 3,
	DrEnvLightType_DEPRECATED_LocalIBL = 6,
};

enum DrEnvLightFlags : uint32
{
	DrEnvLightFlag_None = 0x0,
	DrEnvLightFlag_DistanceFade = 0x1,
	DrEnvLightFlag_Shadow = 0x4,
	DrEnvLightFlag_DEPRECATED_AmbMode = 0x10,
	DrEnvLightFlag_ViewSpace = 0x400,
	DrEnvLightFlag_Zone = 0x800,
	DrEnvLightFlag_CharShadow = 0x1000,
	DrEnvLightFlag_BaseMapShadow = 0x2000,
	DrEnvLightFlag_InstMapShadow = 0x4000,
	DrEnvLightFlag_DEPRECATED_InstSelMapShadow = 0x8000,
	DrEnvLightFlag_Anim = 0x10000,
	DrEnvLightFlag_AnimRotation = 0x20000,
	DrEnvLightFlag_AnimPosition = 0x40000,
	DrEnvLightFlag_DayTime = 0x2000000,
	DrEnvLightFlag_NoWeatherFade = 0x4000000,
	DrEnvLightFlag_Subtract = 0x10000000,
};

struct DrEnvLight
{
	uint32 ParamsOffset;
	DrEnvLightType Type;
	DrEnvLightFlags Flags;
	DirectX::XMFLOAT3 Color;
	float Intensity;
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(uint16);
	uint16 Group;
	float Falloff;
	uint16 AnimIndex;
	uint16 FirstAnimConstantIndex;
	uint16 TimeGroupIndex;
	uint16 ZoneGroupIndex;
};

struct DrEnvLightParamsAmbient
{
	float ShadowStrength;
};

struct DrEnvLightParamsDirectional
{
	MM_UNUSED_FIELD(uint8);
	MM_UNUSED_FIELD(uint8);
	uint16 ShadowType;
	float ShadowStrength;
};

struct DrEnvLightParamsPoint
{
	uint16 ShadowType;
	uint16 ShadowTexture;
	float ShadowStrength;
	float DEPRECATED_SpecularIntensity;
	MM_UNUSED_FIELD(float);
	float Specular;
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(float);
	float FalloffStart;
};

struct DrEnvLightParamsSpot
{
	uint16 ShadowType;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(float);
	float InnerAngleRatio;
	MM_UNUSED_FIELD(float);
	float Angle;
	float Specular;
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(float);
	float FalloffStart;
};

struct DrEnvLightInstanceData
{
	uint32 InstanceCount;
	uint32 InstancesOffset;
	uint32 TreeNodeCount;
	uint32 TreeNodesOffset;
};

struct DrEnvLightInstance
{
	DirectX::XMFLOAT4X4 Matrix;
	DirectX::XMFLOAT3 BoundsCenter;
	float Size;
	DirectX::XMFLOAT3 FadePosition;
	float FadeDistance;
	uint16 ClipListIndex;
	uint16 PartId;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrEnvLightTreeNode
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 ChildNodeIndicesOffset;
	uint32 LightIndicesOffset;
	uint16 ChildNodeCount;
	uint16 LightCount;
};

struct DrEnvFogData
{
	uint32 FogsOffset;
	uint32 FogCount;
};

enum DrEnvFogType : uint16
{
	DrEnvFogType_Global = 0,
};

enum DrEnvFogFlags : uint16
{
	DrEnvFogFlag_None = 0x0,
	DrEnvFogFlag_Anim = 0x1,
	DrEnvFogFlag_DayTime = 0x2,
	DrEnvFogFlag_Zone = 0x4,
	DrEnvFogFlag_NoWeatherFade = 0x400,
};

struct DrEnvFog
{
	DirectX::XMFLOAT3 Color;
	DirectX::XMFLOAT3 HorizonColor;
	DirectX::XMFLOAT3 SunColor;
	float Near;
	float Far;
	float Density;
	float Falloff;
	float HorizonFalloff;
	float SunFalloff;
	float GodRayStrength;
	float GodRayFalloff;
	uint16 AnimIndex;
	uint16 TimeGroupIndex;
	DrEnvFogFlags Flags;
	DrEnvFogType Type;
	uint16 ZoneGroupIndex;
	float SkyIntensity;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrEnvAnimData
{
	uint32 AnimationCount;
	uint32 AnimationsOffset;
	uint32 ChannelCount;
	uint32 ChannelsOffset;
	uint32 KeyFrameCount;
	uint32 KeyFramesOffset;
	uint32 DEPRECATED_IntKeyFrameCount;
	uint32 DEPRECATED_IntKeyFramesOffset;
	uint32 ConstantCount;
	uint32 ConstantsOffset;
};

struct DrEnvAnim
{
	uint16 FirstChannelIndex;
	uint16 ChannelCount;
	uint16 FirstPositionChannelIndex;
	uint16 PositionChannelCount;
	float TimeMin;
	float TimeMax;
};

enum DrEnvAnimChannelTypeLight : uint16
{
	DrEnvAnimChannelTypeLight_ColorR,
	DrEnvAnimChannelTypeLight_ColorG,
	DrEnvAnimChannelTypeLight_ColorB,
	DrEnvAnimChannelTypeLight_Intensity,
	DrEnvAnimChannelTypeLight_DEPRECATED_SpecularIntensity,
	DrEnvAnimChannelTypeLight_Angle,
	DrEnvAnimChannelTypeLight_DEPRECATED_TextureOnOff,
	DrEnvAnimChannelTypeLight_DEPRECATED_TextureOffsetX,
	DrEnvAnimChannelTypeLight_DEPRECATED_TextureOffsetY,
	DrEnvAnimChannelTypeLight_Size,
	DrEnvAnimChannelTypeLight_RotationZ,
	DrEnvAnimChannelTypeLight_RotationY,
	DrEnvAnimChannelTypeLight_RotationX,
};

enum DrEnvAnimChannelTypeFog : uint16
{
	DrEnvAnimChannelTypeFog_ColorR,
	DrEnvAnimChannelTypeFog_ColorG,
	DrEnvAnimChannelTypeFog_ColorB,
	DrEnvAnimChannelTypeFog_HorizonColorR,
	DrEnvAnimChannelTypeFog_HorizonColorG,
	DrEnvAnimChannelTypeFog_HorizonColorB,
	DrEnvAnimChannelTypeFog_Near,
	DrEnvAnimChannelTypeFog_Far,
	DrEnvAnimChannelTypeFog_Density,
	DrEnvAnimChannelTypeFog_Falloff,
	DrEnvAnimChannelTypeFog_SunColorR,
	DrEnvAnimChannelTypeFog_SunColorG,
	DrEnvAnimChannelTypeFog_SunColorB,
};

enum DrEnvAnimChannelTypePosition : uint16
{
	DrEnvAnimChannelTypePosition_X,
	DrEnvAnimChannelTypePosition_Y,
	DrEnvAnimChannelTypePosition_Z,
};

struct DrEnvAnimChannel
{
	uint32 FirstKeyFrameIndex;
	float TimeMin;
	float TimeMax;
	uint16 Type;
	uint16 KeyFrameCount;
};

struct DrEnvAnimKeyFrame
{
	float SlopeOut;
	float SlopeIn;
	float Value;
	uint32 Time;
};

struct DrEnvTimeData
{
	uint32 GroupCount;
	uint32 GroupsOffset;
};

struct DrEnvTimeGroup
{
	uint32 WeatherBitmap;
	uint32 WeatherCount;
	uint32 WeathersOffset;
};

struct DrEnvTimeWeather
{
	uint32 WeatherBitmap;
	uint32 IntervalCount;
	uint32 IntervalsOffset;
};

struct DrEnvTimeIntervalLight
{
	DirectX::XMFLOAT3 Color;
	float Intensity;
	float ShadowStrength;
	float BlendTime;
	float StartTime;
};

struct DrEnvTimeIntervalFog
{
	DirectX::XMFLOAT3 Color;
	DirectX::XMFLOAT3 HorizonColor;
	DirectX::XMFLOAT3 SunColor;
	float Near;
	float Far;
	float HorizonFalloff;
	float SunFalloff;
	float GodRayStrength;
	float GodRayFalloff;
	float BlendTime;
	float StartTime;
	float Density;
	float SkyIntensity;
};

struct DrEnvZoneData
{
	uint32 GroupCount;
	uint32 GroupsOffset;
};

struct DrEnvZoneGroup
{
	uint32 AlternativeCount;
	uint32 AlternativesOffset;
	uint16 ZoneId;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrEnvZoneAlternative
{
	uint16 ZoneId;
	uint16 Index;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
