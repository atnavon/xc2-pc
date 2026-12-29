#pragma once

#include "ml.h"

#include "DrMdoCtlAnim.h"

MM_NAMESPACE(ml)

enum DrMdoRenderPass : uint16
{
	DrMdoRenderPass_Opacity,
	DrMdoRenderPass_GBufferLast,
	DrMdoRenderPass_Refraction,
	DrMdoRenderPass_LightPrepass,
	DrMdoRenderPass_Alpha,
	DrMdoRenderPass_SpAlpha,
	DrMdoRenderPass_Shadow,
	DrMdoRenderPass_Thickness,
	DrMdoRenderPass_COUNT,
};

enum DrMdoWeightsPass : uint16
{
	DrMdoWeightsPass_Opacity,
	DrMdoWeightsPass_Alpha,
	DrMdoWeightsPass_Refraction,
	DrMdoWeightsPass_GBufferLast,
	DrMdoWeightsPass_LightPrepass,
	DrMdoWeightsPass_Thickness,
	DrMdoWeightsPass_DepthPrepass,
	DrMdoWeightsPass_COUNT,
};

enum DrMdoMaterialDepthStencilMode : uint32
{
	DrMdoMaterialDepthStencilMode_None,
	DrMdoMaterialDepthStencilMode_OpacityTest,
	DrMdoMaterialDepthStencilMode_OpacityWrite,
	DrMdoMaterialDepthStencilMode_OpacityWriteLodBlendMask,
	DrMdoMaterialDepthStencilMode_OpacityTestLodBlend,
	DrMdoMaterialDepthStencilMode_OpacityTestInvLodBlend,
	DrMdoMaterialDepthStencilMode_GBufferLastTestLodBlend,
	DrMdoMaterialDepthStencilMode_GBufferLastTestInvLodBlend,
	DrMdoMaterialDepthStencilMode_Material,
	DrMdoMaterialDepthStencilMode_ThicknessFirst,
	DrMdoMaterialDepthStencilMode_ThicknessFirstLodBlendMask,
	DrMdoMaterialDepthStencilMode_ThicknessSecond,
	DrMdoMaterialDepthStencilMode_ThicknessSecondLodBlendMask,
};

enum DrMdoRenderFlag : uint8
{
	DrMdoRenderFlag_Opacity,
	DrMdoRenderFlag_GBufferLast,
	DrMdoRenderFlag_Refraction,
	DrMdoRenderFlag_LightPrepass,
	DrMdoRenderFlag_Alpha,
	DrMdoRenderFlag_SpAlpha,
	DrMdoRenderFlag_Thickness,
	DrMdoRenderFlag_RenderList,
	DrMdoRenderFlag_Glass,
	DrMdoRenderFlag_SpGlass,
	DrMdoRenderFlag_GBufferBlend,
	DrMdoRenderFlag_ShadowMapTable1,
	DrMdoRenderFlag_ShadowMapTable2,
	DrMdoRenderFlag_ShadowMapTable3,
	DrMdoRenderFlag_Bloom,
	DrMdoRenderFlag_AlphaBloom,
	DrMdoRenderFlag_Volume,
	DrMdoRenderFlag_FullscreenShadow,
	DrMdoRenderFlag_Monitor,
	DrMdoRenderFlag_DepthPrepass,
	DrMdoRenderFlag_DepthPrepassSeparate,
	DrMdoRenderFlag_DepthPrepassForced,
	DrMdoRenderFlag_MaskedDepthWrite,
	DrMdoRenderFlag_AlphaDepth,
	DrMdoRenderFlag_LateAlpha,
	DrMdoRenderFlag_EarlyAlpha,
	DrMdoRenderFlag_CloudBackAlpha,
	DrMdoRenderFlag_ShadowOnly,
	DrMdoRenderFlag_DepthInvDither,
	DrMdoRenderFlag_CharShadow,
	DrMdoRenderFlag_COUNT,
};

MM_ENUM_BITMAP(DrMdoRenderFlag, DrMdoRenderFlags);

enum DrMdoRenderDepthPassType : uint32
{
	DrMdoRenderDepthPassType_None,
	DrMdoRenderDepthPassType_Depth,
	DrMdoRenderDepthPassType_ThicknessFirst,
	DrMdoRenderDepthPassType_ThicknessSecond,
};

enum DrMdoRenderShadowType : uint32
{
	DrMdoRenderShadowType_D,
	DrMdoRenderShadowType_DTA,
	DrMdoRenderShadowType_DTR,
	DrMdoRenderShadowType_I,
	DrMdoRenderShadowType_ITA,
	DrMdoRenderShadowType_ITR,
	DrMdoRenderShadowType_M,
	DrMdoRenderShadowType_MTA,
	DrMdoRenderShadowType_MTR,
	DrMdoRenderShadowType_IM,
	DrMdoRenderShadowType_IMTA,
	DrMdoRenderShadowType_IMTR,
	DrMdoRenderShadowType_FW,
	DrMdoRenderShadowType_FW_TA,
	DrMdoRenderShadowType_FW_TR,
};

enum DrMdoRenderInstanceDepthStencilMode : uint32
{
	DrMdoRenderInstanceDepthStencilMode_None,
	DrMdoRenderInstanceDepthStencilMode_Equal,
	DrMdoRenderInstanceDepthStencilMode_EqualLodBlend,
};

struct DrMdoMaterialRenderState
{
	ml::DrAPDepthTest DepthTest;
	ml::DrAPDepthWrite DepthWrite;
	ml::DrAPStencilMode StencilMode;
	ml::DrAPBlend BlendMode;
	uint8 StencilValue;
	ml::bin::DrMdoMaterialColorWriteMode ColorWriteMode;
};

class DrMdoCtlRender : public ml::DrMdoCtlAnim
{
public:
	explicit DrMdoCtlRender(uint8 InViewIndex);
	virtual ~DrMdoCtlRender() override;
	void PushRenderList(ml::DrMdoRenderListItem*& InOutHead, ml::DrMdoRenderListItem*& InOutTail, uint16 InMeshIndex);
	bool IterRenderList(const ml::DrMdoRenderListItem*& InOutItem);
	void UpdateRender();
	void BeginRenderPass(ml::DrMdoRenderPass InPass);
	void BeginDepthPass();
	void SetActiveShader(uint16 InShaderIndex);
	void SetActiveMaterial(uint16 InMaterialIndex);
	void SetupMeshRender(const ml::bin::DrMdoMesh* InBinMesh, uint32 InVolumeFadeMeshIndex);
	void SetupShaderRender(const ml::bin::DrMdoMesh* InBinMesh, const ml::bin::DrMdoMaterial* InBinMaterial, const ml::bin::DrMdoTechnique* InBinTechnique, uint32 InMaterialUniformBlockIndex, uint32 InVolumeFadeMeshIndex);
	void SetupMaterialRender(const ml::bin::DrMdoMaterial* InBinMaterial);
	void SetupDepthRender(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InMaterialIndex, uint32 InBillboardGroupIndex, ml::DrMdoRenderDepthPassType InPassType, ml::DrShdDataDepthPassType InDepthType);
	void SetupShadowRender(const ml::bin::DrMdoMaterial* InBinMaterial, uint32 InMaterialIndex, ml::DrMdoRenderShadowType InShadowType);
	void SetupMpfRender(const ml::bin::DrMdoMpfMaterial* InBinMaterial, ml::DrMdoMpfSamplerData& InSamplerData, bool bInFade, ml::DrShdDataMpfType InMpfType);
	void QueryMaterialRenderState(ml::DrMdoMaterialRenderState& OutState, const ml::bin::DrMdoMaterial* InBinMaterial, ml::DrMdoMaterialDepthStencilMode InDepthStencilMode);
	void SetupMaterialDepthStencil(const ml::bin::DrMdoMaterial* InBinMaterial, ml::DrMdoMaterialDepthStencilMode InDepthStencilMode);
	void SetupMaterialPrepassDepthStencil(const ml::bin::DrMdoMaterial* InBinMaterial, ml::DrMdoMaterialDepthStencilMode InDepthStencilMode);
	void BindMeshToonOutline(const ml::bin::DrMdoMesh* InBinMesh);
	void BindMeshMorph(const ml::bin::DrMdoMesh* InBinMesh);
	void BindMeshNodeAnim(const ml::bin::DrMdoMesh* InBinMesh);
	void BindMeshBillboard(const ml::bin::DrMdoMesh* InBinMesh);
	void BindMeshInstanceBillboard(const ml::bin::DrMdoMesh* InBinMesh);
	void BindMeshOcclusion(const ml::bin::DrMdoMesh* InBinMesh);
	void BindMeshInstanceOcclusion(const ml::bin::DrMdoMesh* InBinMesh);
	void BindMeshInstanceMove(const ml::bin::DrMdoMesh* InBinMesh, uint32 InEtcBufferIndex, uint32 InFirstInstanceIndex, uint32 InInstanceCount);
	void DrawMesh(const ml::bin::DrMdoMesh* InBinMesh, bool bInDepthIndexBuffer);
	void DrawMeshInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceCount, bool bInDepthIndexBuffer);
	void ClearActiveRenderState();
	void ClearActiveSeamRenderState();
	void UpdateMaterialUniformBlocks(const mm::Bitmap32& InMaterialRenderBitmap);
	void UpdateMaterialUniformBlock(const ml::bin::DrMdoMaterial* InBinMaterial, const ml::DrMdoMaterial& InMaterial);
	void UpdateMpfMaterialUniformBlocks();
	void UpdateVertexWeights(ml::DrMdoWeightsPass InPass, uint32 InLodDispBitmap, bool bInOldData);
	void WaitBeginVertexWeights();
	void WaitEndVertexWeights();
	void RenderMesh(const ml::bin::DrMdoMesh* InBinMesh, uint32 InVolumeFadeMeshIndex, bool bInLodBlend);
	void RenderMeshInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InInstanceCount, uint32 InNonDepthPrepassInstanceCount, uint32 InAlphaInstanceCount, uint32 InLodBlendInstanceCount, ml::DrMdoRenderInstanceDepthStencilMode InDepthStencilMode, uint32 InInstanceMoveEtcBufferIndex);
	void RenderMeshInstancedGBufferBlend(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InInstanceCount, uint32 InInstanceMoveEtcBufferIndex);
	void RenderMeshDepth(const ml::bin::DrMdoMesh* InBinMesh, bool bInMotion, ml::DrMdoAlphaTableData* InAlphaTableData, uint32 InAlphaTableIndex, ml::DrMdoRenderDepthPassType InPassType);
	void RenderMeshDepthInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InOpacityInstanceCount, uint32 InAlphaInstanceCount, uint32 InLodBlendInstanceCount, bool bInLodBlend, ml::DrMdoRenderDepthPassType InPassType);
	void RenderMeshBillboardDepthInstanced(const ml::bin::DrMdoMesh* InBinMesh, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InOpacityInstanceCount, uint32 InAlphaInstanceCount, uint32 InLodBlendInstanceCount, ml::DrMdoRenderDepthPassType InPassType);
	void RenderMeshShadow(const ml::bin::DrMdoMesh* InBinMesh, bool bInMotion);
	void RenderMpfStreamOut(ml::DrShdDataMpfType InMpfType, uint32 InVertexCount, uint32 InInstanceCount);
	void RenderMeshMpf(const ml::bin::DrMdoMesh* InBinMesh, const ml::DrMdoMpfObjectRenderData& InObjectRenderData, grlib::InstanceBuffer2* InInstanceBuffer);
	void RenderMeshDepthMpf(const ml::bin::DrMdoMesh* InBinMesh, const ml::DrMdoMpfObjectRenderData& InObjectRenderData, grlib::InstanceBuffer2* InInstanceBuffer);
	void RenderModelShadow(const ml::bin::DrMdoModel* InBinModel);
	void RenderModelShadowAlphaTest(const ml::bin::DrMdoModel* InBinModel);
	void RenderModelShadowNodeAnim(const ml::bin::DrMdoModel* InBinModel, uint32 InInstanceOffset, uint32 InInstanceStride, uint32 InInstanceCount);
	void BindTechniqueBuffer_Static(uint32 InLocation);
	void BindTechniqueBuffer_Material(uint32 InLocation, uint32 InMaterialUniformBlockIndex);
	void BindTechniqueBuffer_Light(uint32 InLocation);
	void BindTechniqueBuffer_Model(uint32 InLocation);
	void BindTechniqueBuffer_ModelOld(uint32 InLocation);
	void BindTechniqueBuffer_Bones(uint32 InLocation);
	void BindTechniqueBuffer_BonesOld(uint32 InLocation);
	void BindTechniqueBuffer_Fog(uint32 InLocation);
	void BindTechniqueBuffer_Toon(uint32 InLocation);
	void BindTechniqueBuffer_VolumeFade(uint32 InLocation, uint32 InVolumeFadeMeshIndex);
	void BindTechniqueBuffer_GlobalIBL(uint32 InLocation);
	void BindTechniqueBuffer_ClusterParam(uint32 InLocation, bool bInStorage);
	void BindTechniqueBuffer_ClusterPointList(uint32 InLocation, bool bInStorage);
	void BindTechniqueBuffer_ClusterSpotList(uint32 InLocation, bool bInStorage);
	void BindTechniqueBuffer_ClusterIndexList(uint32 InLocation, bool bInStorage);
	void BindTechniqueBuffer_ClusterAddressList(uint32 InLocation, bool bInStorage);
	void BindTechniqueBuffer_RimBloom(uint32 InLocation);
	void BindTechniqueBuffer_Toon2(uint32 InLocation);
	void BindTechniqueTexture_GBufferColor(uint32 InLocation);
	void BindTechniqueTexture_GBufferEtc(uint32 InLocation);
	void BindTechniqueTexture_GBufferNormal(uint32 InLocation);
	void BindTechniqueTexture_GBufferVelocity(uint32 InLocation);
	void BindTechniqueTexture_GBufferDepth(uint32 InLocation);
	void BindTechniqueTexture_HDR(uint32 InLocation);
	void BindTechniqueTexture_Stencil(uint32 InLocation);
	void BindTechniqueTexture_DownBaseColor(uint32 InLocation);
	void BindTechniqueTexture_DownDepth(uint32 InLocation);
	void BindTechniqueTexture_Refraction(uint32 InLocation);
	void BindTechniqueTexture_RenderView(uint32 InLocation, uint32 InIndex);
	void BindTechniqueTexture_Movie(uint32 InLocation, uint32 InIndex);
	void BindTechniqueTexture_ShadowBuffer(uint32 InLocation);
	void BindTechniqueTexture_Light(uint32 InLocation);
	void BindTechniqueTexture_DiffuseIBL(uint32 InLocation);
	void BindTechniqueTexture_SpecularIBL(uint32 InLocation);
	void BindTechniqueTexture_ToonGrad(uint32 InLocation);
	void BindTechniqueTexture_ToonDarkGrad(uint32 InLocation);
	void BindTechniqueTexture_ToonRim(uint32 InLocation);
	void BindTechniqueTexture_AmbientBRDF(uint32 InLocation);
	void BindTechniqueTexture_Orientation(uint32 InLocation);
	void BindTechniqueTexture_Dither(uint32 InLocation);
	void BindTechniqueTexture_DitherCalc(uint32 InLocation);
	void BindTechniqueTexture_Volume1(uint32 InLocation, uint32 InVolumeFadeMeshIndex);
	void BindTechniqueTexture_Volume2(uint32 InLocation);
	void BindTechniqueTexture_Thickness(uint32 InLocation);
	void BindTechniqueTexture_FlagWave1(uint32 InLocation);
	void BindTechniqueTexture_FlagWave2(uint32 InLocation);
	void BindTechniqueImage_Color(uint32 InLocation);
	void BindTechniqueImage_Etc(uint32 InLocation);
	void BindTechniqueImage_Normal(uint32 InLocation);
	void BindTechniqueImage_Velocity(uint32 InLocation);
	void BindTechniqueImage_Depth(uint32 InLocation);

protected:
	ml::DrMdoRenderListItem** ModelRenderListHeads = nullptr;
	ml::DrMdoRenderListItem* RenderListBuffer = nullptr;
	uint16 RenderListBufferIndex = 0;
	ml::DrMdoRenderFlags RenderFlags;
	ml::DrMdoRenderPass ActiveRenderPass;
	ml::bin::DrMdoTechniqueType ActiveRenderTechnique;
	int16 ActiveShaderIndex = NO_INDEX;
	int16 ActiveMaterialIndex = NO_INDEX;
	int16 ActiveMorphState = NO_INDEX;
	int16 ActiveDitherMode = NO_INDEX;
	bool bActiveShaderDirty : 1;
	bool bActiveMaterialDirty : 1;
	grlib::Buffer2* ActiveShadowUniformBlock = nullptr;
	grlib::ImmediateUniformBlock* ActiveShadowEtcUniformBlock = nullptr;
};

struct DrMdoRenderListItem
{
	uint16 MeshIndex;
	uint16 NextItemIndexPlusOne;
};

MM_NAMESPACE_END()
