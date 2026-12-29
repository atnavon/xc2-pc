#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrMdoMaterialDataExtFlags : uint32
{
	DrMdoMaterialDataExtFlag_None = 0x0,
	DrMdoMaterialDataExtFlag_UserParams = 0x1,
	DrMdoMaterialDataExtFlag_DisplayListDirty = 0x2,
	DrMdoMaterialDataExtFlag_FurShaders = 0x4,
	DrMdoMaterialDataExtFlag_DEPRECATED_AvatarMap = 0x8,
	DrMdoMaterialDataExtFlag_ShaderParams = 0x20,
	DrMdoMaterialDataExtFlag_FlagWave = 0x40,
};

struct DrMdoMaterialData
{
	uint32 MaterialsOffset;
	uint32 MaterialCount;
	uint32 ShaderParamCount;
	uint32 MaterialAnimChannelCount;
	uint32 WorkValuesOffset;
	uint32 WorkValueCount;
	uint32 VariablesOffset;
	uint32 VariableCount;
	uint32 WorkCallbackDataOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 TechniquesOffset;
	uint32 TechniqueCount;
	MM_UNUSED_FIELD(uint32);
	uint32 TimerDataOffset;
	uint32 AlphaTestTextureCount;
	uint32 AlphaTestTexturesOffset;
	uint32 DEPRECATED_AvatarFlags;
	DrMdoMaterialDataExtFlags ExtFlags;
	MM_UNUSED_FIELD(uint32);
	uint32 DisplayListDirtyDataOffset;
	uint32 FurShaderDataOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 SamplerDataOffset;
	uint32 FlagWaveDataOffset;
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoMaterialFlags : uint32
{
	DrMdoMaterialFlag_None = 0x0,
	DrMdoMaterialFlag_DepthWrite = 0x1,
	DrMdoMaterialFlag_Masked = 0x4,
	DrMdoMaterialFlag_MaskTexture = 0x8,
	DrMdoMaterialFlag_Glow = 0x40,
	DrMdoMaterialFlag_LightAccum = 0x200,
	DrMdoMaterialFlag_Water = 0x400,
	DrMdoMaterialFlag_Dither = 0x800,
	DrMdoMaterialFlag_FlagWave = 0x2000,
	DrMdoMaterialFlag_Morph = 0x8000,
	DrMdoMaterialFlag_TextureAnim = 0x10000,
	DrMdoMaterialFlag_ColorAnim = 0x20000,
	DrMdoMaterialFlag_VariableAnim = 0x40000,
	DrMdoMaterialFlag_DEPRECATED_PlaneMatrixAnim = 0x80000,
	DrMdoMaterialFlag_Light = 0x200000,
	DrMdoMaterialFlag_Decal = 0x400000,
	DrMdoMaterialFlag_Glass = 0x800000,
	DrMdoMaterialFlag_AlwaysDepthWrite = 0x2000000,
	DrMdoMaterialFlag_Fur = 0x8000000,
	DrMdoMaterialFlag_DEPRECATED_AlphaDepthWrite = 0x80000000,
};

enum DrMdoMaterialRenderFlags : uint32
{
	DrMdoMaterialRenderFlag_None = 0x0,
	DrMdoMaterialRenderFlag_TimerColor = 0x1,
	DrMdoMaterialRenderFlag_TimerAlpha = 0x2,
	DrMdoMaterialRenderFlag_MaskTexture = 0x10,
	DrMdoMaterialRenderFlag_NoAlpha = 0x100,
	DrMdoMaterialRenderFlag_NoDepth = 0x200,
	DrMdoMaterialRenderFlag_SpecularColor = 0x800,
	DrMdoMaterialRenderFlag_Emissive = 0x1000,
	DrMdoMaterialRenderFlag_Bloom = 0x2000,
	DrMdoMaterialRenderFlag_Monitor = 0x4000,
	DrMdoMaterialRenderFlag_FurAlpha = 0x10000,
};

enum DrMdoMaterialGBufferWriteFlags : uint16
{
	DrMdoMaterialGBufferWriteFlag_None = 0x0,
	DrMdoMaterialGBufferWriteFlag_Color = 0x1,
	DrMdoMaterialGBufferWriteFlag_Normal = 0x2,
	DrMdoMaterialGBufferWriteFlag_Glossiness = 0x4,
	DrMdoMaterialGBufferWriteFlag_Metalness = 0x8,
	DrMdoMaterialGBufferWriteFlag_MaterialFlags = 0x10,
	DrMdoMaterialGBufferWriteFlag_Scattering = 0x20,
	DrMdoMaterialGBufferWriteFlag_AO = 0x40,
	DrMdoMaterialGBufferWriteFlag_NormalSign = 0x80,
};

enum DrMdoMaterialColorWriteMode : uint8
{
	DrMdoMaterialColorWriteMode_Opacity = 0,
	DrMdoMaterialColorWriteMode_Alpha = 1,
	DrMdoMaterialColorWriteMode_EmissiveBloom = 2,
	DrMdoMaterialColorWriteMode_Bloom = 3,
	DrMdoMaterialColorWriteMode_EmissiveVolume = 4,
	DrMdoMaterialColorWriteMode_Volume = 5,
	DrMdoMaterialColorWriteMode_GBufferBlend = 10,
	DrMdoMaterialColorWriteMode_GBufferDecal = 11,
};

enum DrMdoDepthMode : uint8
{
	DrMdoDepthMode_Disabled,
	DrMdoDepthMode_LessEqual,
	DrMdoDepthMode_Less,
	DrMdoDepthMode_Equal,
	DrMdoDepthMode_COUNT,
};

enum DrMdoStencilMode : uint8
{
	DrMdoStencilMode_Disabled,
	DrMdoStencilMode_Write,
	DrMdoStencilMode_TestEquals,
	DrMdoStencilMode_Clear,
	DrMdoStencilMode_Fill,
	DrMdoStencilMode_TestLodBlend,
	DrMdoStencilMode_TestFaceDetail,
	DrMdoStencilMode_WriteFaceDetail,
	DrMdoStencilMode_TestMotion,
	DrMdoStencilMode_COUNT,
};

enum DrMdoBlendMode : uint8
{
	DrMdoBlendMode_None,
	DrMdoBlendMode_AlphaBlend,
	DrMdoBlendMode_AlphaAdd,
	DrMdoBlendMode_Multiply,
	DrMdoBlendMode_MultiplyRcp,
	DrMdoBlendMode_Add,
	DrMdoBlendMode_InvBlend,
	DrMdoBlendMode_AlphaBlendSingleTarget,
	DrMdoBlendMode_COUNT,
};

enum DrMdoCullMode : uint8
{
	DrMdoCullMode_Back,
	DrMdoCullMode_Front,
	DrMdoCullMode_None,
	DrMdoCullMode_Both,
	DrMdoCullMode_COUNT,
};

enum DrMdoMaterialVariableType : uint8
{
};

struct DrMdoMaterialVariable
{
	DrMdoMaterialVariableType Type;
	uint8 Param;
	uint16 WorkValueIndex;
};

struct DrMdoMaterial
{
	uint32 NameOffset;
	DrMdoMaterialFlags Flags;
	DrMdoMaterialRenderFlags RenderFlags;
	DirectX::XMFLOAT3 Color;
	float Alpha;
	float AlphaTestRef;
	uint32 TexturesOffset;
	uint32 TextureCount;
	uint8 DepthWriteMode;
	DrMdoBlendMode BlendMode;
	DrMdoCullMode CullMode;
	MM_UNUSED_FIELD(uint8);
	uint8 StencilValue;
	DrMdoStencilMode StencilMode;
	DrMdoDepthMode DepthMode;
	DrMdoMaterialColorWriteMode ColorWriteMode;
	uint32 TextureAnimGroupIndex;
	uint32 ColorAnimGroupIndex;
	uint32 VariableAnimGroupIndex;
	uint32 DEPRECATED_PlaneMatrixAnimGroupIndex;
	uint32 FirstWorkValueIndex;
	uint32 FirstVariableIndex;
	uint32 VariableCount;
	uint32 TechniquesOffset;
	uint32 TechniqueCount;
	MM_UNUSED_FIELD(uint32);
	uint16 FirstCallbackIndex;
	uint16 CallbackCount;
	uint32 TexturesWithMaskOffset;
	MM_UNUSED_FIELD(uint16);
	uint16 MaskTextureIndex;
	uint16 TimeWorkValueIndex;
	MM_UNUSED_FIELD(uint8);
	uint8 DEPRECATED_SpProjTimeIndex;
	DrMdoMaterialGBufferWriteFlags GBufferWriteFlags;
	uint16 DEPRECATED_SpProjIndex;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoTechniqueType : uint16
{
	DrMdoTechniqueType_Opacity = 0,
	DrMdoTechniqueType_Alpha = 1,
	DrMdoTechniqueType_LightPrepass = 4,
	DrMdoTechniqueType_Masked = 6,
	DrMdoTechniqueType_GBufferLast = 7,
	DrMdoTechniqueType_Refraction = 8,
	DrMdoTechniqueType_GBufferBlend = 9,
};

enum DrMdoMaterialTechniqueFlags : uint16
{
	DrMdoMaterialTechniqueFlag_None = 0x0,
	DrMdoMaterialTechniqueFlag_WorkBuffer = 0x1,
};

struct DrMdoMaterialTechnique
{
	uint32 ShaderIndex;
	DrMdoTechniqueType Type;
	uint16 VariablesUniformBlockIndex;
	DrMdoMaterialTechniqueFlags Flags;
};

struct DrMdoMaterialTexture
{
	uint16 TextureIndex;
	uint16 MipmapSamplerIndex;
	uint16 SamplerIndex;
	MM_UNUSED_FIELD(uint16);
};

struct DrMdoMaterialSamplerData
{
	uint32 SamplerCount;
	uint32 SamplersOffset;
};

enum DrMdoMaterialSamplerFlags : uint16
{
	DrMdoMaterialSamplerFlag_None = 0x0,
	DrMdoMaterialSamplerFlag_RepeatU = 0x1,
	DrMdoMaterialSamplerFlag_RepeatV = 0x2,
	DrMdoMaterialSamplerFlag_MirrorU = 0x4,
	DrMdoMaterialSamplerFlag_MirrorV = 0x8,
	DrMdoMaterialSamplerFlag_Point = 0x10,
	DrMdoMaterialSamplerFlag_Clamp3D = 0x20,
	DrMdoMaterialSamplerFlag_NoMipmap = 0x40,
	DrMdoMaterialSamplerFlag_Repeat3D = 0x80,
};

struct DrMdoMaterialSampler
{
	DrMdoMaterialSamplerFlags Flags;
	float LodBias;
};

struct DrMdoMaterialTimerData
{
	uint32 TimerCount;
	uint32 TimersOffset;
};

struct DrMdoMaterialTimer
{
	MM_UNUSED_FIELD(uint32);
	uint32 MaterialIndex;
	uint32 FirstWorkValueIndex;
	uint32 WeatherCount;
	uint32 WeathersOffset;
};

struct DrMdoMaterialTimerWeather
{
	uint32 WeatherBitmap;
	uint32 IntervalCount;
	uint32 IntervalsOffset;
};

struct DrMdoMaterialTimerInterval
{
	float Value;
	float BlendDayTime;
	float StartDayTime;
};

struct DrMdoMaterialCallbackData
{
	uint32 CallbacksOffset;
	uint32 CallbackCount;
	uint32 MaterialIndicesOffset;
	uint32 MaterialIndexCount;
	uint32 FirstCallbacksOffset;
	uint32 FirstCallbackCount;
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoMaterialCallbackType : uint16
{
	DrMdoMaterialCallbackType_MatxView,
	DrMdoMaterialCallbackType_EmissiveTime,
	DrMdoMaterialCallbackType_RgbTime,
	DrMdoMaterialCallbackType_RTime,
	DrMdoMaterialCallbackType_AccRgb1,
	DrMdoMaterialCallbackType_AccRgb2,
	DrMdoMaterialCallbackType_AccRgb3,
	DrMdoMaterialCallbackType_AccRgb4,
	DrMdoMaterialCallbackType_AccMulRgb1,
	DrMdoMaterialCallbackType_AccMulRgb2,
	DrMdoMaterialCallbackType_AccMulRgb3,
	DrMdoMaterialCallbackType_AccMulRgb4,
	DrMdoMaterialCallbackType_AccVal1,
	DrMdoMaterialCallbackType_AccVal2,
	DrMdoMaterialCallbackType_AccVal3,
	DrMdoMaterialCallbackType_AccVal4,
	DrMdoMaterialCallbackType_AccMulVal1,
	DrMdoMaterialCallbackType_AccMulVal2,
	DrMdoMaterialCallbackType_AccMulVal3,
	DrMdoMaterialCallbackType_AccMulVal4,
	DrMdoMaterialCallbackType_WaterFog,
	DrMdoMaterialCallbackType_MatxInvView,
	DrMdoMaterialCallbackType_FurShader,
	DrMdoMaterialCallbackType_DEPRECATED_CalcBloom,
	DrMdoMaterialCallbackType_DEPRECATED_CalcColor,
	DrMdoMaterialCallbackType_OutLineVal,
	DrMdoMaterialCallbackType_ToonId,
	DrMdoMaterialCallbackType_VolumeTest,
	DrMdoMaterialCallbackType_BaseColor,
	DrMdoMaterialCallbackType_BaseVal,
	DrMdoMaterialCallbackType_DEPRECATED_TransVal,
	DrMdoMaterialCallbackType_DEPRECATED_CalcPrjView,
	DrMdoMaterialCallbackType_DEPRECATED_CalcPrjChgView,
	DrMdoMaterialCallbackType_DEPRECATED_CalcPrjDefCall,
	DrMdoMaterialCallbackType_DEPRECATED_CalcPrjAlpha,
};

enum DrMdoMaterialFirstCallbackType : uint16
{
	DrMdoMaterialFirstCallbackType_TransVal,
};

struct DrMdoMaterialCallback
{
	uint16 Type;
	uint16 Value;
};

struct DrMdoMaterialFirstCallback
{
	uint32 MaterialIndex;
	uint16 CallbackCount;
	uint16 FirstCallbackIndex;
};

struct DrMdoMaterialDisplayListDirtyData
{
	uint32 ConditionCount;
	uint32 ConditionsOffset;
};

enum DrMdoMaterialDisplayListDirtyFlags : uint32
{
	DrMdoMaterialDisplayListDirtyFlag_None = 0x0,
	DrMdoMaterialDisplayListDirtyFlag_View1Enable = 0x1,
	DrMdoMaterialDisplayListDirtyFlag_View2Enable = 0x2,
	DrMdoMaterialDisplayListDirtyFlag_View3Enable = 0x4,
	DrMdoMaterialDisplayListDirtyFlag_View4Enable = 0x8,
	DrMdoMaterialDisplayListDirtyFlag_RefractionEnable = 0x10,
	DrMdoMaterialDisplayListDirtyFlag_ShadowScaleChange = 0x20,
	DrMdoMaterialDisplayListDirtyFlag_RenderScaleChange = 0x40,
	DrMdoMaterialDisplayListDirtyFlag_RenderScaleEnable = 0x80,
	DrMdoMaterialDisplayListDirtyFlag_MovieTexture1Enable = 0x100,
	DrMdoMaterialDisplayListDirtyFlag_MovieTexture2Enable = 0x200,
	DrMdoMaterialDisplayListDirtyFlag_MovieTexture3Enable = 0x400,
	DrMdoMaterialDisplayListDirtyFlag_MovieTexture4Enable = 0x800,
};

struct DrMdoMaterialDisplayListDirtyCondition
{
	DrMdoMaterialDisplayListDirtyFlags Flags;
	uint16 MaterialIndex;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoFurShaderData
{
	uint32 MaterialIndicesOffset;
	uint32 MaterialsOffset;
	uint32 MaterialCount;
};

struct DrMdoFurShaderMaterial
{
	uint32 PassMax;
	float MaxDistance;
	float Length;
	float Offset;
	float Thickness;
};

struct DrMdoFlagWaveData
{
	uint32 MaterialIndicesOffset;
	uint32 MaterialsOffset;
	uint32 MaterialCount;
};

struct DrMdoFlagWaveMaterial
{
	float Speed;
	float Frequency;
	float Phase;
	float Strength;
	DirectX::XMFLOAT3 Direction;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoTechnique
{
	uint32 VertexInputsOffset;
	uint16 VertexInputCount;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 VariablesOffset;
	uint32 VariableCount;
	uint32 TexturesOffset;
	uint32 TextureCount;
	uint32 BuffersOffset;
	uint32 BufferCount;
	uint32 MaterialTextureCount;
	uint16 FirstTextureParamIndex;
	uint16 FirstGlobalParamIndex;
	MM_UNUSED_FIELD(uint32);
	uint32 ImagesOffset;
	uint32 ImageCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoTechniqueBufferType : uint16
{
	DrMdoTechniqueBufferType_Static = 0,
	DrMdoTechniqueBufferType_Material = 1,
	DrMdoTechniqueBufferType_Light = 2,
	DrMdoTechniqueBufferType_Model = 3,
	DrMdoTechniqueBufferType_Bone = 4,
	DrMdoTechniqueBufferType_ModelOld = 5,
	DrMdoTechniqueBufferType_BoneOld = 6,
	DrMdoTechniqueBufferType_DEPRECATED_AvatarChar = 8,
	DrMdoTechniqueBufferType_DEPRECATED_AvatarDoll = 9,
	DrMdoTechniqueBufferType_Billboard = 10,
	DrMdoTechniqueBufferType_Occlusion = 11,
	DrMdoTechniqueBufferType_NodeAnim = 12,
	DrMdoTechniqueBufferType_Fog = 13,
	DrMdoTechniqueBufferType_Toon = 17,
	DrMdoTechniqueBufferType_VolumeTexCalc = 18,
	DrMdoTechniqueBufferType_GlobalIBL = 19,
	DrMdoTechniqueBufferType_ClusterParam = 20,
	DrMdoTechniqueBufferType_ClusterPointList = 21,
	DrMdoTechniqueBufferType_ClusterSpotList = 22,
	DrMdoTechniqueBufferType_ClusterIndexList = 23,
	DrMdoTechniqueBufferType_ClusterAddressList = 24,
	DrMdoTechniqueBufferType_RimBloom = 25,
	DrMdoTechniqueBufferType_FlagWave = 27,
	DrMdoTechniqueBufferType_FlagWaveOld = 28,
	DrMdoTechniqueBufferType_MovePos = 29,
	DrMdoTechniqueBufferType_Toon2 = 30,
};

struct DrMdoTechniqueBuffer
{
	DrMdoTechniqueBufferType Type;
	int8 Location;
	bool bStorageBuffer;
};

enum DrMdoTechniqueTextureType : uint16
{
	DrMdoTechniqueTextureType_ColorTex,
	DrMdoTechniqueTextureType_NormalTex,
	DrMdoTechniqueTextureType_LightTex,
	DrMdoTechniqueTextureType_DepthTex,
	DrMdoTechniqueTextureType_DEPRECATED_RefTex,
	DrMdoTechniqueTextureType_ShadowMap,
	DrMdoTechniqueTextureType_DEPRECATED_AvatarFaceMap1,
	DrMdoTechniqueTextureType_Capture1,
	DrMdoTechniqueTextureType_Capture2,
	DrMdoTechniqueTextureType_Capture3,
	DrMdoTechniqueTextureType_DEPRECATED_Capture4,
	DrMdoTechniqueTextureType_RefractionMap,
	DrMdoTechniqueTextureType_ColorDepTex,
	DrMdoTechniqueTextureType_DEPRECATED_AvatarFaceMap2,
	DrMdoTechniqueTextureType_DEPRECATED_AvatarEyeTex,
	DrMdoTechniqueTextureType_CaptureMain,
	DrMdoTechniqueTextureType_BaseColorTex,
	DrMdoTechniqueTextureType_SpecularIBLTex,
	DrMdoTechniqueTextureType_AmbBRDFTex,
	DrMdoTechniqueTextureType_ScreenCapTex,
	DrMdoTechniqueTextureType_ToonGradTex,
	DrMdoTechniqueTextureType_ToonRimTex,
	DrMdoTechniqueTextureType_DitherTex,
	DrMdoTechniqueTextureType_DEPRECATED_RefLightTex,
	DrMdoTechniqueTextureType_VolumeTex00,
	DrMdoTechniqueTextureType_VolumeTex01,
	DrMdoTechniqueTextureType_DEPRECATED_GlobalIBLIndexTex,
	DrMdoTechniqueTextureType_BackFaceDepthTex,
	DrMdoTechniqueTextureType_DownDepthTex,
	DrMdoTechniqueTextureType_DEPRECATED_ClusterIdxListTex,
	DrMdoTechniqueTextureType_VelocityTex,
	DrMdoTechniqueTextureType_RefractionAfterTex,
	DrMdoTechniqueTextureType_Movie0,
	DrMdoTechniqueTextureType_Movie1,
	DrMdoTechniqueTextureType_Movie2,
	DrMdoTechniqueTextureType_Movie3,
	DrMdoTechniqueTextureType_DiffuseIBL,
	DrMdoTechniqueTextureType_DownBaseColorTex,
	DrMdoTechniqueTextureType_AOTex,
	DrMdoTechniqueTextureType_OrientationTex,
	DrMdoTechniqueTextureType_FlagWaveTex0,
	DrMdoTechniqueTextureType_FlagWaveTex1,
	DrMdoTechniqueTextureType_EtcTex,
	DrMdoTechniqueTextureType_ToonDarkGradTex,
	DrMdoTechniqueTextureType_StencilTex,
	DrMdoTechniqueTextureType_DitherCalcTex,
};

struct DrMdoTechniqueTexture
{
	DrMdoTechniqueTextureType Type;
};

enum DrMdoTechniqueImageType : uint16
{
	DrMdoTechniqueImageType_BaseColor,
	DrMdoTechniqueImageType_Etc,
	DrMdoTechniqueImageType_Normal,
	DrMdoTechniqueImageType_Velocity,
	DrMdoTechniqueImageType_ZBuff,
};

struct DrMdoTechniqueImage
{
	DrMdoTechniqueImageType Type;
};

struct DrMdoFetchInput
{
	uint16 Type;
	uint16 Offset;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint16);
};

enum DrMdoTechniqueVariableType : uint16
{
	DrMdoTechniqueVariableType_DepthRatio,
	DrMdoTechniqueVariableType_TexMatrix,
	DrMdoTechniqueVariableType_WorkFloat4,
	DrMdoTechniqueVariableType_WorkColor,
	DrMdoTechniqueVariableType_ProjectionMat,
	DrMdoTechniqueVariableType_AlphaInfo,
	DrMdoTechniqueVariableType_MatColor,
	DrMdoTechniqueVariableType_NomProjectionMat,
	DrMdoTechniqueVariableType_DollTexWork,
	DrMdoTechniqueVariableType_AvatarMapWork,
};

struct DrMdoTechniqueVariable
{
	DrMdoTechniqueVariableType Type;
	uint16 FirstWorkValueIndex;
	MM_UNUSED_FIELD(uint16);
	uint16 ValueCount;
};

struct DrMdoMaterialAnimData
{
	uint32 GroupCount;
	uint32 GroupsOffset;
	uint32 AnimCount;
	uint32 AnimsOffset;
	uint32 ChannelCount;
	uint32 ChannelsOffset;
	uint32 KeyFrameCount;
	uint32 KeyFramesOffset;
	uint32 DEPRECATED_PlaneMatrixCount;
	uint32 DEPRECATED_PlaneMatrices;
};

struct DrMdoMaterialAnimGroup
{
	uint16 FirstAnimIndex;
	uint16 AnimCount;
};

struct DrMdoMaterialAnim
{
	MM_UNUSED_FIELD(uint16);
	uint16 FirstChannelIndex;
	uint16 ChannelCount;
	uint16 FirstWorkValueIndex;
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoMaterialAnimChannelType : uint16
{
	DrMdoMaterialAnimChannelType_UV_Scr_U,
	DrMdoMaterialAnimChannelType_UV_Scr_V,
	DrMdoMaterialAnimChannelType_UV_Trans_U,
	DrMdoMaterialAnimChannelType_UV_Trans_V,
	DrMdoMaterialAnimChannelType_UV_Rot,
	DrMdoMaterialAnimChannelType_WorkFloat1,
	DrMdoMaterialAnimChannelType_MatAlpha,
	DrMdoMaterialAnimChannelType_MatColorR,
	DrMdoMaterialAnimChannelType_MatColorG,
	DrMdoMaterialAnimChannelType_MatColorB,
};

enum DrMdoMaterialAnimChannelFlags : uint32
{
	DrMdoMaterialAnimChannelFlag_None = 0x0,
	DrMdoMaterialAnimChannelFlag_FirstKeyFrameMask = 0x1FFFFFFF,
	DrMdoMaterialAnimChannelFlag_EtcParamInverted = 0x20000000,
	DrMdoMaterialAnimChannelFlag_EtcParam = 0x40000000,
	DrMdoMaterialAnimChannelFlag_DayTime = 0x80000000,
};

struct DrMdoMaterialAnimChannel
{
	DrMdoMaterialAnimChannelFlags Flags;
	uint32 EtcParamIndexOrKeyFrameCount;
	DrMdoMaterialAnimChannelType Type;
	uint16 FirstWorkValueIndex;
	uint16 TimeMin;
	uint16 TimeMax;
};

enum DrMdoMaterialAnimKeyFrameFlags : uint16
{
	DrMdoMaterialAnimKeyFrameFlag_None = 0x0,
	DrMdoMaterialAnimKeyFrameFlag_NoInterpolation = 0x1,
};

struct DrMdoMaterialAnimKeyFrame
{
	float SlopeOut;
	float SlopeIn;
	float Value;
	uint16 Time;
	DrMdoMaterialAnimKeyFrameFlags Flags;
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
