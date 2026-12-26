#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

struct DrEnvVolumePackData
{
	uint32 Magic;
	uint32 Version;
	uint32 VolumeCount;
	uint32 VolumesOffset;
	uint32 NodeCount;
	uint32 NodesOffset;
	uint32 PostParamDataOffset;
};

struct DrEnvVolumeTreeNode
{
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 ChildNodeIndicesOffset;
	uint32 VolumeIndicesOffset;
	uint16 ChildNodeCount;
	uint16 VolumeCount;
};

enum DrEnvVolumeShapeType : uint16
{
	DrEnvVolumeShapeType_Box,
	DrEnvVolumeShapeType_Sphere,
	DrEnvVolumeShapeType_Cylinder,
	DrEnvVolumeShapeType_BoxNoRot,
	DrEnvVolumeShapeType_CylinderNoRot,
};

enum DrEnvVolumeFlags : uint16
{
	DrEnvVolumeFlag_None = 0x0,
	DrEnvVolumeFlag_Bgm = 0x2,
	DrEnvVolumeFlag_Room = 0x4,
};

struct DrEnvVolume
{
	uint32 ShapeOffset;
	DrEnvVolumeShapeType ShapeType;
	DrEnvVolumeFlags Flags;
	uint16 PrimaryPriority;
	uint16 SecondaryPriority;
	uint16 PartId;
	uint16 BgmId;
	uint8 LayerId;
	uint8 ReverbId;
	uint8 CaveId;
	uint16 AreaId;
	uint16 PostParamId;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrEnvVolumeBox
{
	DirectX::XMFLOAT3X4 Rotation;
	DirectX::XMFLOAT3 Center;
	float OuterRadius;
	DirectX::XMFLOAT3 Size;
};

struct DrEnvVolumeSphere
{
	DirectX::XMFLOAT3 Center;
	float Radius;
};

struct DrEnvVolumeCylinder
{
	DirectX::XMFLOAT3X4 Rotation;
	DirectX::XMFLOAT3 Center;
	float OuterRadius;
	float Radius;
	float HalfHeight;
};

struct DrEnvVolumeBoxNoRot
{
	DirectX::XMFLOAT3 Center;
	float OuterRadius;
	DirectX::XMFLOAT3 Size;
};

struct DrEnvVolumeCylinderNoRot
{
	DirectX::XMFLOAT3 Center;
	float Radius;
	float HalfHeight;
};

struct DrEnvPostParamData
{
	uint32 GroupCount;
	uint32 GroupsOffset;
	uint32 TimeIntervalCount;
	uint32 TimeIntervalsOffset;
	uint32 ParamBlockCount;
	uint32 ParamBlocksOffset;
	uint32 CloudSkyCount;
	uint32 CloudSkiesOffset;
	uint32 CloudPlaneCount;
	uint32 CloudPlanesOffset;
	uint32 CloudGroupCount;
	uint32 CloudGroupsOffset;
	uint32 CloudModelCount;
	uint32 CloudModelsOffset;
	uint32 CloudDataVersion;
	uint32 CloudPlaneSideCount;
	uint32 CloudPlanesSideOffset;
};

struct DrEnvPostParamGroup
{
	uint32 AreaId;
	uint32 FirstTimeIntervalIndex;
	uint32 TimeIntervalCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrEnvPostParamTimeIntervalFlags : uint32
{
	DrEnvPostParamTimeIntervalFlag_None = 0x0,
	DrEnvPostParamTimeIntervalFlag_Indoor = 0x1,
	DrEnvPostParamTimeIntervalFlag_CloudPlane = 0x2,
	DrEnvPostParamTimeIntervalFlag_ColorFilterDepthBlend = 0x4,
	DrEnvPostParamTimeIntervalFlag_CloudSky = 0x8,
	DrEnvPostParamTimeIntervalFlag_CloudModel = 0x10,
	DrEnvPostParamTimeIntervalFlag_CloudPlaneSide = 0x20,
};

struct DrEnvPostParamTimeInterval
{
	uint32 ParamBlockIndex;
	uint32 WeatherBitmap;
	DrEnvPostParamTimeIntervalFlags Flags;
	uint16 LightZoneId;
	MM_UNUSED_FIELD(uint16);
	uint16 DayTimeStartMinutes;
	uint16 BlendDayTimeMinutes;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint16);
	int16 ColorFilterIdNear;
	MM_UNUSED_FIELD(uint32);
	int16 ColorFilterIdFar;
	uint16 WindId;
	MM_UNUSED_FIELD(uint32);
	uint16 CloudId;
	MM_UNUSED_FIELD(uint16);
	uint16 RainFadeDuration;
	MM_UNUSED_FIELD(uint16);
};

enum DrEnvPostParamBlockFlags : uint32
{
	DrEnvPostParamBlockFlag_None = 0x0,
	DrEnvPostParamBlockFlag_DepthOfField = 0x1,
	DrEnvPostParamBlockFlag_DepthOfFieldHighQuality = 0x2,
	DrEnvPostParamBlockFlag_DepthOfFieldAutoFocus = 0x4,
};

struct DrEnvPostParamBlock
{
	float TonemapStrengthMax;
	float TonemapStrengthMin;
	float TonemapScale;
	float DEPRECATED_TonemapScaleLast;
	float TonemapBloomStrengthMax;
	float TonemapBloomStrengthMin;
	float TonemapBloomScale;
	float DEPRECATED_TonemapBloomScaleLast;
	float TonemapHistogramLow;
	float TonemapHistogramHigh;
	MM_UNUSED_FIELD(float);
	float DEPRECATED_BloomBorderThreshold;
	float DEPRECATED_BloomBorderStrength;
	float DEPRECATED_BloomBorderThreshold2;
	float DEPRECATED_BloomBorderStrength2;
	float DEPRECATED_BloomBorderMax;
	float DEPRECATED_BloomWeight[5];
	float DEPRECATED_BloomSaturation[5];
	float DEPRECATED_BloomBlurStrength[5];
	float DEPRECATED_BloomBlurOffset[5];
	float DEPRECATED_BloomBlurDeviation[5];
	float DEPRECATED_BloomEmissiveStrength;
	uint32 DEPRECATED_BloomBlurKernelSize;
	float DEPRECATED_BloomLensSub;
	float DEPRECATED_BloomLensMul;
	uint32 DEPRECATED_BloomLensMax;
	float DEPRECATED_BloomLensRot;
	float DEPRECATED_BloomLensWeight;
	float DEPRECATED_BloomLensDecay;
	float DEPRECATED_BloomLensStrength;
	float DEPRECATED_BloomLensParamMax;
	float DEPRECATED_BloomLensUVDecay;
	float GodRayWeight;
	float GodRayDecay;
	float GodRayStrength;
	float TSSAORadius;
	float TSSAOIntensityMul;
	float TSSAOIntensityPow;
	float TSSAOOutputStrength;
	float TSSAOPostBlurStrength;
	float DEPRECATED_TSSAOLuminanceCorrection;
	float DepthOfFieldPixelRatio;
	float DepthOfFieldDistance;
	float DepthOfFieldRange;
	float DepthOfFieldStrength;
	float DepthOfFieldAperture;
	float DepthOfFieldBlend;
	uint32 DepthOfFieldScaleLevel;
	uint32 DepthOfFieldFocusIndex;
	float DepthOfFieldFocusRatio;
	float DepthOfFieldFocusMin;
	float ColorFilterDepthBlendNear;
	float ColorFilterDepthBlendFar;
	float ColorFilterDepthBlendFalloff;
	float ColorFilterDepthBlendStrength;
	float DEPRECATED_ShadowMapLightRange[3];
	float DEPRECATED_ShadowMapLightOffset[3];
	float ShadowMapAngle;
	float DEPRECATED_ShadowMapTargetSize[3];
	float ShadowMapTileSize[3];
	float ShadowMapDepthBias[3];
	float RainStrengthMax;
	float RainDarkness;
	float RainSpeed;
	float RainPitch;
	float RainYaw;
	DirectX::XMFLOAT4 RainLayerColor[3];
	float RainLayerRange[3];
	float RainLayerFrequencyHor[3];
	float RainLayerFrequencyVert[3];
	float RainLayerRotation[3];
	float RainLayerSpeed[3];
	float RainWindStrength;
	DrEnvPostParamBlockFlags Flags;
};

struct DrEnvCloudGroup_V1
{
	float Height[2];
	uint16 SkyIndex[2];
	uint16 PlaneIndex[2];
	uint16 ModelIndex[2];
};

struct DrEnvCloudGroup_V2 : DrEnvCloudGroup_V1
{
	uint16 SidePlaneIndex[2];
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrEnvCloudSky_V1
{
	DirectX::XMFLOAT3 Color1;
	DirectX::XMFLOAT3 Color2;
	float Height;
	float Curvature;
	DirectX::XMFLOAT3 DetailScrollSpeed;
	float DetailNoiseFactor;
	float DetailNoiseThreshold;
	float DetailFrequency;
	float SideScrollSpeed;
	float UpScrollSpeed;
	float Roundness;
	float Roughness;
	float NoiseFactor;
	float NoiseThreshold;
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(float);
};

struct DrEnvCloudSky_V2 : DrEnvCloudSky_V1
{
	float ScrollRotation;
};

struct DrEnvCloudPlane_V1
{
	DirectX::XMFLOAT3 Color1;
	DirectX::XMFLOAT3 Color2;
	float Scale;
	float SideScrollSpeed;
	float UpScrollSpeed;
	float Roundness;
	float Frequency;
	float NoiseFactor;
	float NoiseThreshold;
	float Flatness;
	float Roughness;
	float Brightness;
	float Specular;
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(float);
	float InnerRange;
	float InnerFrequency;
	MM_UNUSED_FIELD(float);
	float LayerStart;
	float LayerEnd;
	float LayerFrequency;
	float LayerRoundness;
	float LayerRoughness;
	float LayerSideScrollSpeed;
	float LayerUpScrollSpeed;
	MM_UNUSED_FIELD(float);
};

struct DrEnvCloudPlane_V2 : DrEnvCloudPlane_V1
{
	float ScrollRotation;
	float HoleRadius;
	DirectX::XMFLOAT2 HolePos;
	DirectX::XMFLOAT3 HoleFogColor;
	float HoleFogDensity;
	float HoleFogRange;
};

struct DrEnvCloudPlaneSide : DrEnvCloudPlane_V1
{
	float ScrollRotation;
	float Max;
	float Min;
	float FadeDistance;
};

struct DrEnvCloudModel
{
	DirectX::XMFLOAT3 Color1;
	DirectX::XMFLOAT3 Color2;
	float SideScrollSpeed;
	float UpScrollSpeed;
	float HeightFogRange;
	float HeightFogDensity;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
