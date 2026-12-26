#pragma once

#include "ml.h"

MM_NAMESPACE(ml)
MM_NAMESPACE(bin)

enum DrMdoModelDataFlags : uint32
{
	DrMdoModelDataFlag_None = 0x0,
	DrMdoModelDataFlag_Map = 0x1,
	DrMdoModelDataFlag_Billboard = 0x2,
	DrMdoModelDataFlag_Occlusion = 0x4,
	DrMdoModelDataFlag_NodeAnim = 0x8,
	DrMdoModelDataFlag_LateAlpha = 0x10,
	DrMdoModelDataFlag_DEPRECATED_SmallShadow = 0x40,
	DrMdoModelDataFlag_EarlyAlpha = 0x80,
	DrMdoModelDataFlag_MorphParams = 0x400,
	DrMdoModelDataFlag_EtcParams = 0x800,
	DrMdoModelDataFlag_ShaderParams = 0x1000,
	DrMdoModelDataFlag_VolumeFade = 0x2000,
	DrMdoModelDataFlag_RimBloom = 0x4000,
	DrMdoModelDataFlag_Nodes = 0x8000,
	DrMdoModelDataFlag_Light = 0x10000,
	DrMdoModelDataFlag_Lod = 0x20000,
	DrMdoModelDataFlag_AlphaTable = 0x40000,
	DrMdoModelDataFlag_ParticleMesh = 0x80000,
	DrMdoModelDataFlag_CloudBackAlpha = 0x100000,
};

struct DrMdoModelData
{
	DrMdoModelDataFlags Flags;
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	uint32 ModelsOffset;
	uint32 ModelCount;
	uint32 ClipGroupDataOffset;
	uint32 NodeDataOffset;
	uint32 LightDataOffset;
	uint32 VolumeLightsOffset;
	uint32 VolumeLightCount;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 RenderListBufferSize;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	uint32 MapType;
	uint32 PartsOffset;
	uint32 PartCount;
	uint32 DEPRECATED_PartMatricesOffset;
	uint32 DEPRECATED_PartMatrixCount;
	uint32 BillboardOcclusionDataOffset;
	uint32 NodeAnimDataOffset;
	uint32 SmallShadowDataOffset;
	uint32 MorphParamsDataOffset;
	uint32 EtcParamsDataOffset;
	uint32 ShaderParamDataOffset;
	uint32 LodDataOffset;
	uint32 AlphaTableDataOffset;
	uint32 VolumeFadeMeshCount;
};

enum DrMdoModelFlags : uint32
{
	DrMdoModelFlag_None = 0x0,
	DrMdoModelFlag_NodeAnim = 0x4,
	DrMdoModelFlag_ProximityFade = 0x8,
	DrMdoModelFlag_ClipGroup = 0x10,
	DrMdoModelFlag_InstanceMove = 0x20,
};

struct DrMdoModel
{
	uint32 MeshesOffset;
	uint32 MeshCount;
	DrMdoModelFlags Flags;
	DirectX::XMFLOAT3 BoundsMax;
	DirectX::XMFLOAT3 BoundsMin;
	float BoundsRadius;
	uint16 OcclusionVolumeCount;
	uint16 FirstOcclusionVolumeIndex;
	uint16 NodeAnimIndex;
	uint16 ClipGroupIndex;
	float ProximityFadeDistance;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoMeshFlags : uint32
{
	DrMdoMeshFlag_None = 0x0,
	DrMdoMeshFlag_Occlusion = 0x4,
	DrMdoMeshFlag_Bloom = 0x8,
	DrMdoMeshFlag_Billboard = 0x10,
	DrMdoMeshFlag_Volume = 0x20,
	DrMdoMeshFlag_Part = 0x100,
	DrMdoMeshFlag_BillboardAlphaTest = 0x200,
	DrMdoMeshFlag_DepthIndexBuffer = 0x2000,
	DrMdoMeshFlag_Depth = 0x4000,
	DrMdoMeshFlag_DepthPrepass = 0x8000,
	DrMdoMeshFlag_NoForcedDepthPrepass = 0x10000,
	DrMdoMeshFlag_NodeAnim = 0x20000,
	DrMdoMeshFlag_GBufferBlend = 0x40000,
	DrMdoMeshFlag_LateAlpha = 0x80000,
	DrMdoMeshFlag_BillboardUpright = 0x100000,
	DrMdoMeshFlag_EarlyAlpha = 0x400000,
	DrMdoMeshFlag_ToonOutline = 0x800000,
	DrMdoMeshFlag_Morph = 0x1000000,
	DrMdoMeshFlag_FullscreenShadow = 0x2000000,
	DrMdoMeshFlag_CloudBackAlpha = 0x4000000,
	DrMdoMeshFlag_InstanceMove = 0x8000000,
};

enum DrMdoMeshRenderFlags : uint32
{
	DrMdoMeshRenderFlag_None = 0x0,
	DrMdoMeshRenderFlag_Opacity = 0x1,
	DrMdoMeshRenderFlag_Alpha = 0x2,
	DrMdoMeshRenderFlag_Refraction = 0x4,
	DrMdoMeshRenderFlag_GBufferLast = 0x8,
	DrMdoMeshRenderFlag_LightPrepass = 0x20,
	DrMdoMeshRenderFlag_SpAlpha = 0x40,
	DrMdoMeshRenderFlag_OpacityAlpha = 0x2000,
	DrMdoMeshRenderFlag_Shadow = 0x4000,
	DrMdoMeshRenderFlag_Thickness = 0x8000,
};

struct DrMdoMesh
{
	DrMdoMeshFlags Flags;
	DrMdoMeshRenderFlags RenderFlags;
	uint16 VertexBufferIndex;
	uint16 IndexBufferIndex;
	uint16 DepthIndexBufferIndex;
	uint16 MaterialIndex;
	MM_UNUSED_FIELD(uint16);
	uint16 OcclusionIndex;
	uint16 BillboardIndex;
	uint16 PartIndex;
	MM_UNUSED_FIELD(uint16);
	uint16 VolumePosIndex;
	uint16 DEPRECATED_ShadowMotionType;
	uint16 LodLevelIndex;
	uint16 AlphaTableIndex;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoNodeData
{
	uint32 RenderNodeCount;
	uint32 NodeCount;
	uint32 NodesOffset;
	uint32 MatricesOffset;
	uint32 ConstraintsOffset;
	uint32 BoundsOffset;
};

enum DrMdoNodeFlags : uint16
{
	DrMdoNodeFlag_None = 0x0,
	DrMdoNodeFlag_FixedOffsetConstraint = 0x1,
	DrMdoNodeFlag_BoundsOffset = 0x2,
	DrMdoNodeFlag_DistanceConstraint = 0x4,
	DrMdoNodeFlag_NoCameraOverlap = 0x8,
};

struct DrMdoNode
{
	uint32 NameOffset;
	float BoundsRadius;
	DrMdoNodeFlags Flags;
	uint8 ConstraintIndex;
	uint8 ParentNodeIndex;
	uint32 BoundsIndex;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoNodeBounds
{
	DirectX::XMFLOAT3 Center;
	MM_UNUSED_FIELD(float);
	DirectX::XMFLOAT3 Size;
	MM_UNUSED_FIELD(float);
};

struct DrMdoNodeConstraint
{
	DirectX::XMFLOAT3 FixedOffset;
	float MaxDistance;
};

struct DrMdoClipGroupData
{
	uint32 GroupsOffset;
	uint32 GroupCount;
	uint32 VolumeGroupIndicesOffset;
	uint32 VolumeGroupIndicesCount;
};

struct DrMdoClipGroup
{
	uint16 FirstVolumeGroupIndex;
	uint16 VolumeGroupCount;
};

enum DrMdoModelPartFlags : uint32
{
	DrMdoModelPartFlag_None = 0x0,
	DrMdoModelPartFlag_DEPRECATED_CustomMatrix = 0x2,
	DrMdoModelPartFlag_StartDispOff = 0x8,
	DrMdoModelPartFlag_HideOnCameraOverlap = 0x10,
	DrMdoModelPartFlag_VolumeFadeMeshMask = 0x700000,
};

struct DrMdoModelPart
{
	uint32 NameOffset;
	uint32 BoneNameOffset;
	DrMdoModelPartFlags Flags;
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoShaderParamData
{
	uint32 ParamCount;
	uint32 ParamsOffset;
};

struct DrMdoShaderParam
{
	uint32 DeclarationNameOffset;
	MM_UNUSED_FIELD(uint32);
	uint32 ValueMax;
	uint32 ShaderIndicesOffset;
	uint32 ShaderCount;
};

enum DrMdoMorphParamsDataFlags : uint32
{
	DrMdoMorphParamsDataFlag_None = 0x0,
	DrMdoMorphParamsDataFlag_BlendOld = 0x1,
};

struct DrMdoMorphParamsData
{
	uint32 ParamsOffset;
	uint32 ParamCount;
	DrMdoMorphParamsDataFlags Flags;
};

enum DrMdoMorphParamType : uint16
{
	DrMdoMorphParamType_EtcParam = 7,
};

struct DrMdoMorphParam
{
	uint32 NameOffset;
	uint32 EtcParamNameOffset;
	DrMdoMorphParamType Type;
	uint16 EtcParamIndex;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoLodDataFlags : uint32
{
	DrMdoLodDataFlag_None = 0x0,
	DrMdoLodDataFlag_DefaultHighDetail = 0x1,
};

struct DrMdoLodData
{
	uint32 Flags;
	uint32 LevelsOffset;
	uint32 LevelCount;
	uint32 GroupsOffset;
	uint32 GroupCount;
};

struct DrMdoLodGroup
{
	uint16 FirstLevelIndex;
	uint16 LevelCount;
};

enum DrMdoLodLevelCalcMode : uint8
{
	DrMdoLodLevelCalcMode_Position = 0,
	DrMdoLodLevelCalcMode_ScreenSize = 1,
	DrMdoLodLevelCalcMode_AutoScreenSize = 2,
};

struct DrMdoLodLevel
{
	DirectX::XMFLOAT3 Position;
	MM_UNUSED_FIELD(uint32);
	float Threshold;
	MM_UNUSED_FIELD(uint8);
	uint8 Quality;
	DrMdoLodLevelCalcMode CalcMode;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoEtcParamsDataFlags : uint32
{
	DrMdoEtcParamsDataFlag_None = 0x0,
	DrMdoEtcParamsDataFlag_CallbacksParamIndex = 0x1,
};

struct DrMdoEtcParamsData
{
	uint32 ParamsOffset;
	uint32 ParamCount;
	uint32 CallbacksOffset;
	uint32 CallbackCount;
	uint32 ValuesOffset;
	DrMdoEtcParamsDataFlags Flags;
};

struct DrMdoEtcParam
{
	uint32 NameOffset;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoEtcParamCallbackType : uint16
{
	DrMdoEtcParamCallbackType_PartDisp,
	DrMdoEtcParamCallbackType_PartVolumeFade,
};

struct DrMdoEtcParamCallback
{
	DrMdoEtcParamCallbackType Type;
	uint16 ParamIndex;
	uint32 PartIndex;
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoAlphaTableData
{
	uint32 EntriesOffset;
	uint32 EntryCount;
};

struct DrMdoAlphaTableEntry
{
	uint16 PartIndexPlusOne;
	uint16 LodLevel;
};

struct DrMdoLightData
{
	uint32 LightCount;
	uint32 LightsOffset;
	uint32 CallbackCount;
	uint32 CallbacksOffset;
};

struct DrMdoLight
{
	uint16 NodeIndex;
	uint16 CallbackCount;
	uint16 FirstCallbackIndex;
	MM_UNUSED_FIELD(uint16);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
	MM_UNUSED_FIELD(uint32);
};

enum DrMdoLightCallbackType : uint8
{
	DrMdoLightCallbackType_Red,
	DrMdoLightCallbackType_Green,
	DrMdoLightCallbackType_Blue,
	DrMdoLightCallbackType_Intensity,
};

struct DrMdoLightCallback
{
	uint16 EtcParamIndex;
	DrMdoLightCallbackType Type;
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoVolumeLight
{
	DirectX::XMFLOAT3 Position;
	MM_UNUSED_FIELD(uint32);
};

struct DrMdoBillboardOcclusionData
{
	uint32 BillboardGroupsOffset;
	uint32 GroupCount;
	uint32 BillboardsOffset;
	uint32 BillboardCount;
	uint32 OcclusionVolumesOffset;
	uint32 OcclusionVolumeCount;
};

struct DrMdoBillboardGroup
{
	uint32 FirstBillboardIndex;
	uint32 BillboardCount;
};

enum DrMdoBillboardFlags : uint16
{
	DrMdoBillboardFlag_None = 0x0,
	DrMdoBillboardFlag_Node = 0x1,
};

struct DrMdoBillboard
{
	DirectX::XMFLOAT3 Center;
	uint16 NodeIndex;
	DrMdoBillboardFlags Flags;
};

enum DrMdoOcclusionBoxFlags : uint32
{
	DrMdoOcclusionBoxFlag_None = 0x0,
	DrMdoOcclusionBoxFlag_Node = 0x10000,
	DrMdoOcclusionBoxFlag_AngleFade = 0x20000,
};

struct DrMdoOcclusionVolume
{
	DirectX::XMFLOAT4X4 Matrix;
	DrMdoOcclusionBoxFlags Flags;
	MM_UNUSED_FIELD(uint32);
	uint32 NodeIndex;
	float ViewDistance;
	float CosViewAngleMin;
	float ViewAngleMin;
	MM_UNUSED_FIELD(float);
	MM_UNUSED_FIELD(float);
};

MM_NAMESPACE_END()
MM_NAMESPACE_END()
