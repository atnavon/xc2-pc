#pragma once

#include "ml.h"

#include "DrMdoCtl.h"

#include "mm/Bitmap.h"

MM_NAMESPACE(ml)

enum DrMdoCtlMatFlag : uint8
{
	DrMdoCtlMatFlag_Ready,
	DrMdoCtlMatFlag_Streaming,
	DrMdoCtlMatFlag_ForceHighResTextures,
	DrMdoCtlMatFlag_WriteStencil,
	DrMdoCtlMatFlag_TexturesStreamed,
	DrMdoCtlMatFlag_FlagWave,
	DrMdoCtlMatFlag_BaseMap,
	DrMdoCtlMatFlag_DepthPrepassForced,
	DrMdoCtlMatFlag_DepthPrepass,
	DrMdoCtlMatFlag_CameraOverlapFadeEnable,
	DrMdoCtlMatFlag_NoGpuClip,
	DrMdoCtlMatFlag_ForceMidResTextures,
	DrMdoCtlMatFlag_NoOcclusionQuery,
	DrMdoCtlMatFlag_AlphaDepth,
	DrMdoCtlMatFlag_ExpressDraw,
	DrMdoCtlMatFlag_RenderListCreated,
	DrMdoCtlMatFlag_SceneReset,
	DrMdoCtlMatFlag_Static,
	DrMdoCtlMatFlag_NodesReset,
	DrMdoCtlMatFlag_OldMatricesValid,
	DrMdoCtlMatFlag_NoVolumeClip,
	DrMdoCtlMatFlag_CameraOverlapClipEnable,
	DrMdoCtlMatFlag_CameraOverlapClip,
	DrMdoCtlMatFlag_Opacity,
	DrMdoCtlMatFlag_Alpha,
	DrMdoCtlMatFlag_Refraction,
	DrMdoCtlMatFlag_GBufferLast,
	DrMdoCtlMatFlag_OpacityAlpha,
	DrMdoCtlMatFlag_Thickness,
	DrMdoCtlMatFlag_PendingAlphaEven,
	DrMdoCtlMatFlag_PendingAlphaOdd,
	DrMdoCtlMatFlag_NoDoubleBufferAlpha,
	DrMdoCtlMatFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoCtlMatFlag, DrMdoCtlMatFlags);

enum DrMdoCtlMatUpdateFlag : uint8
{
	DrMdoCtlMatUpdateFlag_BoundsMoved,
	DrMdoCtlMatUpdateFlag_ClipOcclusion,
	DrMdoCtlMatUpdateFlag_VolumeOcclusion,
	DrMdoCtlMatUpdateFlag_MatricesUpdated,
	DrMdoCtlMatUpdateFlag_VolumeClip,
	DrMdoCtlMatUpdateFlag_ShadowRenderList,
	DrMdoCtlMatUpdateFlag_ShadowTwoSided,
	DrMdoCtlMatUpdateFlag_CameraOverlapAlpha,
	DrMdoCtlMatUpdateFlag_OldRenderStale,
	DrMdoCtlMatUpdateFlag_FlagWave,
	DrMdoCtlMatUpdateFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoCtlMatUpdateFlag, DrMdoCtlMatUpdateFlags);

class DrMdoCtlMat : public ml::DrMdoCtl
{
public:
	static uint32 GetMaterialUniformVariableSize(ml::bin::DrMdoTechniqueVariableType InType, uint32 InCount);
	static uint32 GetMpfMaterialUniformBlockSize();
	static uint32 GetStaticUniformBlockSize();
	static uint32 GetFogUniformBlockSize();
	static uint32 GetToonUniformBlockSize();
	static uint32 GetToon2UniformBlockSize();
	static uint32 GetLightUniformBlockSize();
	static uint32 GetMpfUniformBlockSize();
	static uint32 GetDitherUniformBlockSize();
	static uint32 GetNodesUniformBlockSize(uint32 InNodeCount);
	static uint32 GetModelUniformBlockSize();
	static uint32 GetVolumeFadeUniformBlockSize();
	static uint32 GetRimBloomUniformBlockSize();
	static uint32 GetFlagWaveUniformBlockSize();
	static uint32 GetInstanceSize();
	static uint32 GetAnimNodeSize();
	static uint32 GetInstanceMoveSize();
	static uint32 GetMpfInstanceSize();
	static uint32 GetMpfBillboardInstanceSize();
	static uint32 GetMpfStreamOutSize();
	static uint32 GetMpfStreamOutWithVertexNormalsSize();

	explicit DrMdoCtlMat(uint8 InViewIndex);
	virtual ~DrMdoCtlMat() override;
	void InitializeNomMaterial(const ml::bin::DrMdoMaterialData* InBinMaterialData, const ml::bin::DrMdoGeometryData* InBinGeometryData, const ml::bin::DrMdoModelData* InBinModelData, const ml::bin::DrMdoTextureData* InBinTextureData);
	void InitializeSeamBaseMaterial(const ml::bin::DrMdoMaterialData* InBinMaterialData, const ml::bin::DrMdoGeometryData* InBinGeometryData, const ml::bin::DrMdoModelData* InBinModelData, const void* InBinShaderData, const ml::bin::DrMdoTextureData* InBinTextureData, uint32 InTextureCount);
	void InitializeSeamInstMaterial(const ml::bin::DrMdoMaterialData* InBinMaterialData, const ml::bin::DrMdoModelData* InBinModelData, const void* InBinShaderData, const ml::bin::DrMdoTextureData* InBinTextureData, uint32 InTextureCount);
	void InitializeSeamMpfMaterial(const ml::bin::DrMdoMpfMaterialData* InBinMaterialData, const ml::bin::DrMdoGeometryData* InBinGeometryData, const ml::bin::DrMdoModelData* InBinModelData, const ml::bin::DrMdoTextureData* InBinTextureData);
	void FinalizeNomMaterial();
	void FinalizeSeamBaseMaterial(ml::DrMdoCtlMatWork* InWork);
	void FinalizeSeamInstMaterial(ml::DrMdoCtlMatWork* InWork);
	void FinalizeSeamMpfMaterial(ml::DrMdoCtlMatWork* InWork);
	void SetupMaterialResource(bool bInStreaming);
	void InitUserParamWork(mm::PackedBufferBuilder& InBuilder);
	void InitTimersWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder);
	void InitDisplayListDirtyWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder);
	void InitFurShaderWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder);
	void InitFlagWaveWork(const void* InBase, uint32 InOffset, mm::PackedBufferBuilder& InBuilder);
	void InitMaterialsUniformBlockArray(grlib::BufferArray2* InUniformBlockArray, const void* InBinData, const ml::bin::DrMdoTechnique* InBinTechniques, const ml::bin::DrMdoMaterial* InBinMaterials, uint32 InMaterialCount);
	void InitMpfMaterialsUniformBlockArray(grlib::BufferArray2* InUniformBlockArray, uint32 InMaterialCount);
	void InitNodesUniformBlock(grlib::Buffer3* InUniformBlock, uint32 InNodeCount);
	void InitModelUniformBlock(grlib::Buffer3* InUniformBlock);
	void InitMorphBufferArray(grlib::BufferArray1* InBufferArray, ml::DrMdoGeometryData* InGeometryData);
	void InitVolumeFadeUniformBlockArray(grlib::BufferArray2* InUniformBlockArray, uint32 InVolumeFadeCount);
	void InitRimBloomUniformBlock(grlib::Buffer2* InUniformBlock);
	void UpdateAlpha();
	void UpdateTextureStreaming();
	void UpdateTimers(const mm::Bitmap32* InMaterialRenderBitmap);
	void UpdateFirstCallbacks();
	void UpdateCallbacks(const mm::Bitmap32& InMaterialRenderBitmap);
	void UpdateBillboard();
	void UpdateFlagWave();
	void Callback_ViewMatrix(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex);
	void Callback_InvViewMatrix(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex);
	void Callback_Time(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex);
	void Callback_Time3(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex);
	void Callback_WaterFog(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex);
	void Callback_FurShader(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InMaterialIndex, uint32 InFirstWorkValueIndex);
	void Callback_OutlineVal(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex);
	void Callback_ToonId(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex);
	void Callback_BaseColor(uint32 InMaterialIndex, uint32 InIndex);
	void Callback_BaseVal(uint32 InMaterialIndex, uint32 InIndex);
	void Callback_AccRgb(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex);
	void Callback_AccVal(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex);
	void Callback_AccMulRgb(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex);
	void Callback_AccMulVal(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InFirstWorkValueIndex, uint32 InIndex);
	const void* GetBinData() const;
	uint32 GetVolumeFadeCount() const;
	ml::DrMdoVolumeFadeData* GetVolumeFadeData() const;
	ml::DrMdoRimBloomData* GetRimBloomData() const;

protected:
	static constexpr uint32 MODEL_LOD_MAX = 4;

	const ml::bin::DrMdoCtlMatData* BinData = nullptr;
	ml::DrMdoCtlMatFlags MatFlags;
	ml::DrMdoCtlMatWork* Work = nullptr;
	ml::DrShdModelShaderParamTable* ActiveShaderParamTable = nullptr;
	mm::Mat44 WorldMatrix = mm::Mat44::Identity;
	float Speed = 1.0f;
	float Alpha = 1.0f;
	float PendingAlpha_Dbl[2] = {};
	float ScreenShare = 0.0f;
	uint16 NodeCount = 0;
	uint16 RenderNodeCount = 0;
	float CameraOverlapRemaining = 0.0f;
	float CameraOverlapAlphaFactor = 0.0f;
	mm::Mat44* NodeMatrices_Dbl[2] = {};
	mm::Vec3 BoundsMax = mm::Vec3(0.5f);
	mm::Vec3 BoundsMin = mm::Vec3(-0.5f);
	mm::Vec3 BoundsCenter = mm::Vec3::Zero;
	mm::Vec3 BoundsSize = mm::Vec3::One;
	float BoundsRadius = 0.0f;
	float ModelScale = 1.0f;
	uint32 OcclusionQuerySamplesPassed = 0;
	bool bGpuRender = false;
	int8 GpuRenderPersistFrameCounter = 0;
	ml::DrMdoCtlMatUpdateFlags UpdateFlags;
	void* MatWorkBuffer = nullptr;
	void* ShaderWorkBuffer = nullptr;
};

struct DrMdoCtlMatWork
{
	const ml::bin::DrMdoModelData* BinModelData = nullptr;
	uint32 ModelCount = 0;
	const ml::bin::DrMdoModel* BinModels = nullptr;
	const ml::bin::DrMdoMaterialData* BinMaterialData = nullptr;
	uint32 MaterialCount = 0;
	ml::DrMdoMaterial* Materials = nullptr;
	const ml::bin::DrMdoMaterial* BinMaterials = nullptr;
	const ml::bin::DrMdoMaterialAnimData* BinMaterialAnimData = nullptr;
	const ml::bin::DrMdoMaterialAnimGroup* BinMaterialAnimGroups = nullptr;
	const ml::bin::DrMdoMaterialAnim* BinMaterialAnims = nullptr;
	const ml::bin::DrMdoMaterialAnimChannel* BinMaterialAnimChannels = nullptr;
	const ml::bin::DrMdoMaterialAnimKeyFrame* BinMaterialAnimKeyFrames = nullptr;
	const ml::bin::DrMdoTechnique* BinTechniques = nullptr;
	const ml::bin::DrMdoMpfMaterialData* BinMpfMaterialData = nullptr;
	uint32 MpfMaterialCount = 0;
	const ml::bin::DrMdoMpfMaterial* BinMpfMaterials = nullptr;
	const ml::bin::DrMdoMpfUniformBlock* BinMpfUniformBlocks = nullptr;
	const ml::bin::DrMdoGeometryData* BinGeometryData = nullptr;
	const ml::bin::DrMdoVolumeLight* BinVolumeLights = nullptr;
	ml::DrMdoGeometryData* GeometryData = nullptr;
	grlib::BufferArray2* MaterialUniformBlockArray = nullptr;
	grlib::Buffer3* NodesUniformBlock = nullptr;
	grlib::Buffer3* ModelUniformBlock = nullptr;
	grlib::BufferArray1* MorphBufferArray = nullptr;
	grlib::BufferArray2* VolumeFadeUniformBlockArray = nullptr;
	grlib::Buffer2* RimBloomUniformBlock = nullptr;
	uint32 TextureCount = 0;
	const ml::bin::DrMdoTextureData* BinTextureData = nullptr;
	grlib::Texture** Textures = nullptr;
	ml::DrMdoTextureData* TextureData = nullptr;
	ml::DrMdoSamplerData* SamplerData = nullptr;
	ml::DrMdoMpfSamplerData* MpfSamplers = nullptr;
	ml::DrShdModelShaderData* ShaderData = nullptr;
	ml::DrShdModelShaderParamTableData* ShaderParamTableData = nullptr;
	uint32 WorkValueCount = 0;
	const float* BinWorkValues = nullptr;
	float* WorkValues = nullptr;
	float* MaterialAnimChannelTimes = nullptr;
	mm::Bitmap32 MaterialRenderBitmap;
	const ml::bin::DrMdoMaterialCallbackData* BinCallbackData = nullptr;
	ml::DrMdoCtlMatWorkUserParamData* UserParamData = nullptr;
	ml::DrMdoCtlMatWorkTimerData* TimerData = nullptr;
	ml::DrMdoCtlMatWorkDisplayListDirtyData* DisplayListDirtyData = nullptr;
	ml::DrMdoCtlMatWorkFurShaderData* FurShaderData = nullptr;
	ml::DrMdoCtlMatWorkFlagWaveData* FlagWaveData = nullptr;
	ml::DrMdoVolumeFadeData* VolumeFadeData = nullptr;
	ml::DrMdoRimBloomData* RimBloomData = nullptr;
	ml::DrMdoBillboardData* BillboardData = nullptr;
	ml::DrMdoOcclusionData* OcclusionData = nullptr;
	ml::DrMdoPosNodeAnim* NodeAnimData = nullptr;
	ml::DrMdoPosBillboardData* InstanceBillboardData = nullptr;
	ml::DrMdoPosOcclusionData* InstanceOcclusionData = nullptr;
};

struct DrMdoCtlMatWorkUserParamData
{
	mm::Col3 Colors[4];
	float Values[4];
};

struct DrMdoCtlMatWorkTimerData
{
	const ml::bin::DrMdoMaterialTimerData* BinData = nullptr;
	const ml::bin::DrMdoMaterialTimer* BinTimers = nullptr;
	uint32 TimerCount = 0;
	uint32 Weather = 0;
	float WeatherFadeTime = 0.0f;
};

struct DrMdoCtlMatWorkDisplayListDirtyData
{
	uint32 ConditionCount = 0;
	const ml::bin::DrMdoMaterialDisplayListDirtyCondition* BinConditions = nullptr;
};

struct DrMdoCtlMatWorkFurShaderData
{
	ml::DrMdoCtlMatWorkFurShaderMaterial* Materials = nullptr;
	const uint16* BinMaterialIndices = nullptr;
	const ml::bin::DrMdoFurShaderMaterial* BinMaterials = nullptr;
};

struct DrMdoCtlMatWorkFurShaderMaterial
{
	uint32 PassMax;
	uint32 PassCount;
	float MaxDistance;
	float Length;
	float Offset;
	float Thickness;
};

struct DrMdoCtlMatWorkFlagWaveData
{
	const ml::bin::DrMdoFlagWaveMaterial* BinMaterials = nullptr;
	const uint16* BinMaterialIndices = nullptr;
	uint32 MaterialCount = 0;
	bool bReset = false;
	float* Times = nullptr;
	grlib::BufferArray3* UniformBlockArray = nullptr;
};

MM_NAMESPACE_END()
