#pragma once

#include "ptlib.h"

MM_NAMESPACE(ptlib)
MM_NAMESPACE(bin)

inline constexpr uint32 EFB_MAGIC = '0bfe';
inline constexpr uint32 EMITTER_RESOURCE_MAX = 4;

enum FxFileType : uint8
{
	FxFileType_Effect = 0x1,
	FxFileType_TexturePack = 0x50,
	FxFileType_ModelPack = 0x51,
	FxFileType_EffectPack = 0x61,
};

enum EmitterParticleOrder : uint8
{
	EmitterParticleOrder_Normal = 0,
	EmitterParticleOrder_Reversed = 1,
};

struct EmitterGroup
{
	uint32 Delay;
	uint16 Life;
	uint8 Priority;
	EmitterParticleOrder Order;
	int32 ParentGroupOffset;
	int32 ArgOffset;
};

struct FxHeader
{
	uint32 Magic;
	uint32 Version;
	FxFileType FileType;
	bool bLoop;
	bool bCamAxis;
	uint8 NameLength;
	uint32 NextOffset;
	uint32 DataOffset;
	const char Name[48];
	FxHeader* PackHeader;
	EmitterGroup EmitterGroups[];
};

enum EmitterType : uint8
{
	EmitterType_Particle = 0,
	EmitterType_Trail = 1,
	EmitterType_Model = 4,
	EmitterType_Light = 5,
	EmitterType_WeaponTrail = 9,
	EmitterType_Blur = 12,
	EmitterType_ScreenBlur = 13,
};

enum EmitterLoadState : uint8
{
	EmitterLoadState_Unloaded,
	EmitterLoadState_Loaded,
	EmitterLoadState_Freed,
};

enum FollowType : uint8
{
	FollowType_None = 0,
	FollowType_Parent = 1,
};

enum AxisType : uint16
{
	AxisType_World = 0,
	AxisType_Parent = 2,
	AxisType_ScreenSpace = 6,
	AxisType_Billboard = 8,
	AxisType_Camera = 10,
	AxisType_GroundBillboard = 11,
	AxisType_Ground = 12,
	AxisType_CasterPoint = 611,
};

enum RangeType : uint8
{
	RangeType_Sphere = 0,
	RangeType_Box = 1,
	RangeType_Torus = 2,
	RangeType_Cylinder = 3,
	RangeType_Circle = 4,
	RangeType_HalfSphere = 5,
	RangeType_Point = 6,
};

enum GoalType : uint8
{
	GoalType_Complex = 0,
	GoalType_Simple = 1,
};

enum RotationType : uint8
{
	RotationType_Billboard = 0,
	RotationType_BillboardUp = 1,
	RotationType_Point = 2,
	RotationType_XYZ = 4,
	RotationType_XZY = 5,
	RotationType_ZYX = 6,
	RotationType_YXZ = 7,
	RotationType_FitXZY = 8,
	RotationType_FitDir = 9,
	RotationType_Dir = 12,
	RotationType_Ground = 13,
};

enum RotationAnimType : uint8
{
	RotationAnimType_Set = 0,
	RotationAnimType_Add = 1,
	RotationAnimType_AddWithRandomInvert = 2,
};

enum PivotType : uint8
{
	PivotType_None = 0,
	PivotType_Scale = 1,
};

enum ScaleType : uint8
{
	ScaleType_None = 0,
	ScaleType_XYZ = 1,
	ScaleType_XXZ = 2,
	ScaleType_XYY = 3,
	ScaleType_XYX = 4,
};

enum FlipType : uint8
{
	FlipType_None = 0,
	FlipType_Always = 1,
	FlipType_Random = 2,
};

enum TextureAnimType : uint8
{
	TextureAnimType_Set = 0,
	TextureAnimType_Add = 1,
};

enum ColorType : uint8
{
	ColorType_Single = 0,
	ColorType_Dual = 1,
};

enum RenderType : uint8
{
	RenderType_Separate = 0,
	RenderType_Main = 1,
};

enum DeadType : uint8
{
	DeadType_Hint = 0,
	DeadType_Free = 1,
	DeadType_Stop = 2,
};

enum AlphaType : uint8
{
	AlphaType_None = 0,
	AlphaType_Add = 1,
	AlphaType_Blend = 2,
	AlphaType_Subtract = 3,
	AlphaType_AddBloom = 4,
	AlphaType_BlendBloom = 5,
	AlphaType_AddAlpha = 6,
	AlphaType_Blend2 = 7,
	AlphaType_ModulateAdd = 8,
	AlphaType_ModulateSubtract = 9,
	AlphaType_AddAlpha2 = 10,
	AlphaType_Blend3 = 11,
	AlphaType_ModulateAdd2 = 12,
	AlphaType_Screen = 13,
};

enum FogType : uint8
{
	FogType_None = 0,
	FogType_Enable = 1,
};

enum EmitterArgFlags : uint8
{
	EmitterArgFlag_None = 0x0,
	EmitterArgFlag_SoftTypeMask = 0x3,
	EmitterArgFlag_IgnoreSun = 0x4,
	EmitterArgFlag_OcclusionQuery = 0x8,
	EmitterArgFlag_CloudColor = 0x10,
	EmitterArgFlag_NoFresnel = 0x20,
};

enum TimeType : uint8
{
	TimeType_None = 0,
	TimeType_Emitter = 1,
	TimeType_Particle = 2,
};

struct EmitterSpeedData
{
	float Speed;
	float SpeedVariance;
	uint16 BurstAnimOffset;
	uint16 EmitterAnimOffset;
	uint16 ParticleAnimOffset;
};

struct EmitterGravityData
{
	uint16 Begin;
	uint16 End;
	TimeType TimeType;
	DirectX::XMFLOAT3 Direction;
	float Strength;
	float StrengthVariance;
};

struct EmitterNewtonData
{
	uint16 Begin;
	uint16 End;
	TimeType TimeType;
	AxisType AxisType;
	DirectX::XMFLOAT3 Position;
	float DistanceMin;
	float Strength;
	float StrengthExp;
};

struct EmitterWindData
{
	uint16 Begin;
	uint16 End;
	TimeType TimeType;
	AxisType AxisType;
	uint16 FadeIn;
	uint16 FadeOut;
	DirectX::XMFLOAT3 Direction;
	float Strength;
};

struct EmitterNoiseData
{
	uint16 Begin;
	uint16 End;
	TimeType TimeType;
	uint16 OctaveCount;
	uint16 FadeIn;
	uint16 FadeOut;
	float Frequency;
	float Amplitude;
};

struct EmitterVortexData
{
	uint16 Begin;
	uint16 End;
	TimeType TimeType;
	AxisType AxisType;
	uint16 FadeIn;
	uint16 FadeOut;
	float Strength;
	float Falloff;
};

#define EM_PARAM_P_BLOOM_ALPHA_THRESHOLD 0
#define EM_PARAM_P_DEPTH_BIAS 1
#define EM_PARAM_P_DIR_LIGHT 2
#define EM_PARAM_P_SOFT_DEPTH_SCALE 3
#define EM_PARAM_P_OPACITY 4
#define EM_PARAM_P_BRIGHTNESS 5
#define EM_PARAM_P_BLOOM 6
#define EM_PARAM_P_SOFT_DEPTH_CLAMP 7
#define EM_PARAM_P_FLD_HEIGHT 8
#define EM_PARAM_P_FLD_OFFSET 9

#define EM_PARAM_L_FALLOFF_START 0
#define EM_PARAM_L_FALLOFF 1
#define EM_PARAM_L_ANGLE_INNER 2
#define EM_PARAM_L_ANGLE 3
#define EM_PARAM_L_TYPE 4
#define EM_PARAM_L_SUBTRACT 5

struct EmitterArg
{
	EmitterType Type;
	EmitterLoadState LoadState;
	uint16 StartPointNameOffset;
	uint16 GoalPointNameOffset;
	MM_UNUSED_FIELD(uint16);
	FollowType FollowPositionType;
	FollowType FollowRotationType;
	FollowType FollowScaleType;
	uint32 RandSeed;
	AxisType StartAxisType;
	RangeType StartRangeType;
	DirectX::XMFLOAT3 StartPosition;
	uint16 StartAnimOffset;
	DirectX::XMFLOAT3 StartSize;
	DirectX::XMFLOAT3 StartRotation;
	float StartSpread;
	AxisType GoalAxisType;
	RangeType GoalRangeType;
	GoalType GoalType;
	DirectX::XMFLOAT3 GoalPosition;
	uint16 GoalAnimOffset;
	DirectX::XMFLOAT3 GoalSize;
	DirectX::XMFLOAT3 GoalRotation;
	float GoalSpread;
	float BurstDistanceMax;
	uint16 BurstAnimOffset;
	uint8 Importance;
	MM_UNUSED_FIELD(uint8);
	uint16 BurstParticleCount;
	uint16 BurstParticleCountVariance;
	uint16 BurstInterval;
	uint16 BurstIntervalVariance;
	uint16 SpeedDataOffset;
	uint16 GravityDataOffset;
	uint16 NewtonDataOffset;
	uint16 VortexDataOffset;
	uint16 WindDataOffset;
	uint16 NoiseDataOffset;
	uint16 AnimationLife;
	uint16 Life;
	uint16 LifeVariance;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint8);
	FlipType FlipXType;
	FlipType FlipYType;
	FlipType FlipZType;
	ScaleType ScaleType;
	uint8 ClipType;
	float Size;
	float SizeVariance;
	uint16 ScaleBurstAnimOffset;
	uint16 ScaleEmitterAnimOffset;
	uint16 ScaleParticleAnimOffset;
	DirectX::XMFLOAT3 Scale;
	DirectX::XMFLOAT3 ScaleVariance;
	RotationType RotationType;
	RotationAnimType RotationAnimType;
	uint16 RotationAnimOffset;
	DirectX::XMFLOAT3 Rotation;
	DirectX::XMFLOAT3 RotationVariance;
	PivotType PivotType;
	uint16 PivotAnimOffset;
	DirectX::XMFLOAT3 Pivot;
	DirectX::XMFLOAT3 PivotVariance;
	RenderType RenderType;
	DeadType DeadType;
	uint8 DeadLife;
	uint32 ShaderType;
	AlphaType AlphaType;
	FogType FogType;
	uint8 EmitBatchCount;
	uint8 DirLightMin;
	EmitterArgFlags Flags;
	uint8 ColorIndex;
	float FadeInStart;
	float FadeInEnd;
	float FadeOutStart;
	float FadeOutEnd;
	float Params[10];
	uint8 ResourceCount;
	uint16 ResourcesOffset;
	uint8 ResourceIndices[4];
	uint8 Texture1Index;
	uint8 Texture1AddressU;
	uint8 Texture1AddressV;
	uint8 Texture1AddressW;
	TextureAnimType Texture1UvAnimType;
	uint16 Texture1UvAnimOffset;
	DirectX::XMFLOAT3 Texture1UvOffset;
	DirectX::XMFLOAT3 Texture1UvOffsetVariance;
	DirectX::XMFLOAT3 Texture1UvScale;
	DirectX::XMFLOAT3 Texture1UvScaleVariance;
	float Texture1UvRotation;
	float Texture1UvRotationVariance;
	uint8 Texture2Index;
	uint8 Texture2AddressU;
	uint8 Texture2AddressV;
	TextureAnimType Texture2UvAnimType;
	uint16 Texture2UvAnimOffset;
	uint16 Texture2UserParamAnimOffset;
	DirectX::XMFLOAT2 Texture2UvOffset;
	DirectX::XMFLOAT2 Texture2UvOffsetVariance;
	DirectX::XMFLOAT2 Texture2UvScale;
	DirectX::XMFLOAT2 Texture2UvScaleVariance;
	float Texture2UvRotation;
	float Texture2UvRotationVariance;
	DirectX::XMFLOAT2 Texture2UserParams;
	uint8 Texture3Index;
	uint8 Texture3AddressU;
	uint8 Texture3AddressV;
	TextureAnimType Texture3UvAnimType;
	uint16 Texture3UvAnimOffset;
	uint16 Texture3UserParamAnimOffset;
	DirectX::XMFLOAT2 Texture3UvOffset;
	DirectX::XMFLOAT2 Texture3UvOffsetVariance;
	DirectX::XMFLOAT2 Texture3UvScale;
	DirectX::XMFLOAT2 Texture3UvScaleVariance;
	float Texture3UvRotation;
	float Texture3UvRotationVariance;
	DirectX::XMFLOAT2 Texture3UserParams;
	ColorType ColorType;
	float Brightness;
	float BrightnessVariance;
	uint16 ColorBurstAnimOffset;
	uint16 ColorEmitterAnimOffset;
	uint16 ColorParticleAnimOffset;
	uint16 AlphaBurstAnimOffset;
	uint16 AlphaEmitterAnimOffset;
	uint16 AlphaParticleAnimOffset;
	DirectX::XMFLOAT3 Color1HSVMin;
	DirectX::XMFLOAT3 Color1HSVMax;
	DirectX::XMFLOAT3 Color2HSVMin;
	DirectX::XMFLOAT3 Color2HSVMax;
	float Alpha;
	float AlphaVariance;
	uint32 DataStart[];
};

union EmitterArgRes
{
	uint32 Key;
	void* Data;
};

enum TextureSwizzle : uint32
{
	TextureSwizzle_None = 0,
	TextureSwizzle_RRRR = 4,
	TextureSwizzle_RRRI = 5,
	TextureSwizzle_IIIR = 6,
};

struct Texture
{
	uint32 Key;
	TextureSwizzle Swizzle;
	uint32 DataSize;
	uint32 DataOffset;
};

struct TextureData
{
	uint32 Count;
	Texture Textures[];
};

struct Model
{
	uint32 Key;
	MM_UNUSED_FIELD(uint32);
	uint32 DataSize;
	uint32 DataOffset;
};

struct ModelData
{
	uint32 Count;
	Model Models[];
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
