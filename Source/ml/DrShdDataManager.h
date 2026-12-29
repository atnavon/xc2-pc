#pragma once

#include "ml.h"

#include "DrVertexFetch.h"

#include "grlib/Buffer1.h"
#include "grlib/BufferArray.h"
#include "grlib/IndexBuffer.h"
#include "grlib/ShaderList.h"
#include "grlib/VertexBuffer.h"

MM_NAMESPACE(ml)

enum DrShdDataCategory : uint32
{
	DrShdDataCategory_Debug,
	DrShdDataCategory_Select,
	DrShdDataCategory_Shadow,
	DrShdDataCategory_Post,
	DrShdDataCategory_StreamOut,
	DrShdDataCategory_Mpf,
	DrShdDataCategory_DepthPass,
	DrShdDataCategory_ShadowPass,
	DrShdDataCategory_MotionBlur,
	DrShdDataCategory_Compute,
	DrShdDataCategory_COUNT,
};

enum DrShdDataDebugType : uint32
{
	DrShdDataDebugType_simpleTexture2D,
	DrShdDataDebugType_normalTexture,
	DrShdDataDebugType_depthTexture,
	DrShdDataDebugType_debugPrim,
	DrShdDataDebugType_gbuffDebug,
	DrShdDataDebugType_ggxImSample,
	DrShdDataDebugType_ggxImSampleFast,
	DrShdDataDebugType_cubeMapBlur,
	DrShdDataDebugType_cubeMapOut,
	DrShdDataDebugType_cubeMapMipMap,
	DrShdDataDebugType_debug4,
	DrShdDataDebugType_debug5,
	DrShdDataDebugType_texture2DwithFogRatio,
	DrShdDataDebugType_normalWithShadow,
	DrShdDataDebugType_illuminance,
	DrShdDataDebugType_pntLightDebug,
	DrShdDataDebugType_velocityTexture,
	DrShdDataDebugType_downCubeMap,
	DrShdDataDebugType_backGroundCube,
	DrShdDataDebugType_lightTypeTexture,
	DrShdDataDebugType_debugDownVelocity,
	DrShdDataDebugType_stencilTexture,
	DrShdDataDebugType_dispPackedGbuff,
	DrShdDataDebugType_debugAABB,
	DrShdDataDebugType_gbuffBitInfo,
	DrShdDataDebugType_deb_texstm,
	DrShdDataDebugType_debugSimilarity,
};

enum DrShdDataSelectType : uint32
{
	DrShdDataSelectType_pixelRen,
	DrShdDataSelectType_pixelScl,
	DrShdDataSelectType_FXAA_1,
	DrShdDataSelectType_FXAA_b,
	DrShdDataSelectType_pixelOcc,
	DrShdDataSelectType_pixelGamma,
	DrShdDataSelectType_pixelSclGlay,
	DrShdDataSelectType_FXAA_S,
	DrShdDataSelectType_depthcCehck,
};

enum DrShdDataShadowType : uint32
{
	DrShdDataShadowType_swCache,
	DrShdDataShadowType_swTexCacheChar,
	DrShdDataShadowType_swTexChar,
	DrShdDataShadowType_swRaytrace,
	DrShdDataShadowType_swRaytraceBlur,
	DrShdDataShadowType_swRaytraceTmss,
};

enum DrShdDataPostType : uint32
{
	DrShdDataPostType_toneCalc,
	DrShdDataPostType_tone1Pixel,
	DrShdDataPostType_toneLum,
	DrShdDataPostType_depthDown,
	DrShdDataPostType_toneBlm,
	DrShdDataPostType_downScale,
	DrShdDataPostType_blmCalc,
	DrShdDataPostType_blmLenFre,
	DrShdDataPostType_blmLenCalc,
	DrShdDataPostType_blmCollect,
	DrShdDataPostType_blmLast,
	DrShdDataPostType_vlmCalc,
	DrShdDataPostType_DepthofField,
	DrShdDataPostType_motBlur,
	DrShdDataPostType_motClac,
	DrShdDataPostType_DoFTex1,
	DrShdDataPostType_DoFTex2,
	DrShdDataPostType_blmBlur,
	DrShdDataPostType_skyRender,
	DrShdDataPostType_offScreeAlpha,
	DrShdDataPostType_skyVlmRen,
	DrShdDataPostType_DepthofFieldTex,
	DrShdDataPostType_DoFTexHLv1,
	DrShdDataPostType_DoFTexHLv2,
	DrShdDataPostType_mdlAoCalc,
	DrShdDataPostType_LutSRGBBldDep,
	DrShdDataPostType_DofDownScale,
	DrShdDataPostType_DofDownScale2,
	DrShdDataPostType_motGauBlur,
	DrShdDataPostType_motClacHlv,
	DrShdDataPostType_DofDepthSample,
	DrShdDataPostType_DofDepthSampAll,
	DrShdDataPostType_DofDepthSampOne,
	DrShdDataPostType_DofDownScaleTex,
	DrShdDataPostType_DofDownScaleTex2,
	DrShdDataPostType_DofDepthSampCalc,
	DrShdDataPostType_toneBlmCap,
	DrShdDataPostType_reLightCubeMap,
	DrShdDataPostType_calcSHTerms,
	DrShdDataPostType_queryHistgram,
	DrShdDataPostType_tmaa,
	DrShdDataPostType_tmaaResolve,
	DrShdDataPostType_giblIndexTable,
	DrShdDataPostType_genHiZ,
	DrShdDataPostType_tssao_ssao,
	DrShdDataPostType_tssao_blur,
	DrShdDataPostType_tssao_tmss,
	DrShdDataPostType_tssao_upscale,
	DrShdDataPostType_tssao_dilate_continuity_mask,
	DrShdDataPostType_toon_grad,
	DrShdDataPostType_vlmTmss,
	DrShdDataPostType_tmss_spec_ibl,
	DrShdDataPostType_blendCubeMap,
	DrShdDataPostType_exp_stencil,
	DrShdDataPostType_rain_drop_scroll,
	DrShdDataPostType_rain_drop_geom,
	DrShdDataPostType_rain_drop_normal,
	DrShdDataPostType_motBlur2,
	DrShdDataPostType_motClac2,
	DrShdDataPostType_toneExp,
	DrShdDataPostType_reLightCubeMap2,
	DrShdDataPostType_glassbr,
	DrShdDataPostType_unbranch_to_depth,
	DrShdDataPostType_mshVtxCol,
	DrShdDataPostType_max_velocity,
	DrShdDataPostType_blmDown2Pass,
	DrShdDataPostType_blmLastCap,
	DrShdDataPostType_blmBlurAfterCollect,
	DrShdDataPostType_tssao_out_normal,
	DrShdDataPostType_quater_unbranch_to_depth,
	DrShdDataPostType_motBlurUpscale,
	DrShdDataPostType_ssr2,
	DrShdDataPostType_tmss_ssr2,
	DrShdDataPostType_motMask2,
	DrShdDataPostType_tssao_upscale_middle,
	DrShdDataPostType_LutBlend,
#ifdef SWITCH2_EDITION
	DrShdDataPostType_hdrConvert,
	DrShdDataPostType_LutHdrConvert,
	DrShdDataPostType_dofTmss,
	DrShdDataPostType_blmTmss,
	DrShdDataPostType_depth_out,
#endif
	DrShdDataPostType_HdrDebug,
	DrShdDataPostType_HdrOutput,
	DrShdDataPostType_HdrLut,
	DrShdDataPostType_HdrResolve,
#ifndef SWITCH2_EDITION
	DrShdDataPostType_superResMvec,
#endif
	DrShdDataPostType_superResMvecCloud,
	DrShdDataPostType_blmBlurWide,
	DrShdDataPostType_COUNT,
};

enum DrShdDataComputeType : uint32
{
	DrShdDataComputeType_mofset,
	DrShdDataComputeType_mofblend,
	DrShdDataComputeType_rain_drop,
	DrShdDataComputeType_toneExp,
	DrShdDataComputeType_COUNT,
};

enum DrShdDataFetchType : uint32
{
	DrShdDataFetchType_Texture2D,
	DrShdDataFetchType_PositionOnly,
	DrShdDataFetchType_SkinWeightCalc,
	DrShdDataFetchType_ZBuffObj,
	DrShdDataFetchType_ZBuffObjTex,
	DrShdDataFetchType_ZBuffMot,
	DrShdDataFetchType_ZBuffMotTex,
	DrShdDataFetchType_ZBuffInst,
	DrShdDataFetchType_ZBuffInstTex,
	DrShdDataFetchType_ZBuffObjAL,
	DrShdDataFetchType_ZBuffObjTexAL,
	DrShdDataFetchType_ZBuffMotAL,
	DrShdDataFetchType_ZBuffMotTexAL,
	DrShdDataFetchType_ShadowObj,
	DrShdDataFetchType_ShadowObjTex,
	DrShdDataFetchType_ShadowMot,
	DrShdDataFetchType_ShadowMotTex,
	DrShdDataFetchType_ShadowMotInst,
	DrShdDataFetchType_ShadowMotInstTex,
	DrShdDataFetchType_Mpf_Stm_Bill,
	DrShdDataFetchType_Mpf_Stm_Bill_Wind,
	DrShdDataFetchType_Mpf_Stm_Mdl_Wind,
	DrShdDataFetchType_Mpf_Stm_Mdl_Wind_NoNom,
	DrShdDataFetchType_Mpf_Stm_Mdl_NormalMap_Wind,
	DrShdDataFetchType_Mpf_Stm_Mdl_NormalMap_Wind_VNom,
	DrShdDataFetchType_Mpf_Pre_Bill,
	DrShdDataFetchType_Mpf_Pre_Bill_Nuki,
	DrShdDataFetchType_Mpf_Pre_Bill_Nuki_Layer,
	DrShdDataFetchType_Mpf_Pre_Mdl,
	DrShdDataFetchType_Mpf_Pre_Mdl_Nuki,
	DrShdDataFetchType_Mpf_Pre_Mdl_Nuki_Layer,
	DrShdDataFetchType_Mpf_Pre_Mdl_Def,
	DrShdDataFetchType_Mpf_Pre_Mdl_Def_Nuki,
	DrShdDataFetchType_Mpf_Pre_Mdl_Def_Nuki_Layer,
	DrShdDataFetchType_Mpf_Pre_Dithe_Bill,
	DrShdDataFetchType_Mpf_Pre_Dithe_Bill_Nuki,
	DrShdDataFetchType_Mpf_Pre_Dithe_Bill_Nuki_Layer,
	DrShdDataFetchType_Mpf_Pre_Dithe_Mdl,
	DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Nuki,
	DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Nuki_Layer,
	DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def,
	DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def_Nuki,
	DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Def_Nuki_Layer,
	DrShdDataFetchType_Mpf_Drw_Bill,
	DrShdDataFetchType_Mpf_Drw_Bill_Layer,
	DrShdDataFetchType_Mpf_Drw_Mdl,
	DrShdDataFetchType_Mpf_Drw_Mdl_Layer,
	DrShdDataFetchType_Mpf_Drw_Mdl_NoNom,
	DrShdDataFetchType_Mpf_Drw_Mdl_NoNom_Layer,
	DrShdDataFetchType_Mpf_Drw_Mdl_Def,
	DrShdDataFetchType_Mpf_Drw_Mdl_Def_Layer,
	DrShdDataFetchType_Mpf_Drw_Mdl_Def_NoNom,
	DrShdDataFetchType_Mpf_Drw_Mdl_Def_NoNom_Layer,
	DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap,
	DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Wind,
	DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Wind_Layer,
	DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Wind_VNom,
	DrShdDataFetchType_Mpf_Drw_Mdl_NormalMap_Layer,
	DrShdDataFetchType_ZBuffInstDith,
	DrShdDataFetchType_ZBuffInstDithTex,
	DrShdDataFetchType_ZBuffInstBillDith,
	DrShdDataFetchType_ZBuffInstBillDithTex,
	DrShdDataFetchType_DebugPosColor,
	DrShdDataFetchType_XYZW,
	DrShdDataFetchType_OutLineObj,
	DrShdDataFetchType_GlassBrObj,
	DrShdDataFetchType_MofSetObj,
	DrShdDataFetchType_MeshVtxObj,
	DrShdDataFetchType_OutMeshVtx,
	DrShdDataFetchType_Mpf_Cull_Fade_Mdl,
	DrShdDataFetchType_Mpf_Pre_Mdl_Layer,
	DrShdDataFetchType_Mpf_Pre_Dithe_Mdl_Layer,
	DrShdDataFetchType_WeightVtx,
	DrShdDataFetchType_ShadowFw,
	DrShdDataFetchType_DepthCheck,
	DrShdDataFetchType_DebTexStm,
	DrShdDataFetchType_ZBuffFw,
	DrShdDataFetchType_ZBuffFwAL,
	DrShdDataFetchType_MofZBuffObj,
	DrShdDataFetchType_MofZBuffObjTex,
	DrShdDataFetchType_MofZBuffMot,
	DrShdDataFetchType_MofZBuffMotTex,
	DrShdDataFetchType_MofZBuffObjAL,
	DrShdDataFetchType_MofZBuffObjTexAL,
	DrShdDataFetchType_MofZBuffMotAL,
	DrShdDataFetchType_MofZBuffMotTexAL,
	DrShdDataFetchType_MofShadowObj,
	DrShdDataFetchType_MofShadowObjTex,
	DrShdDataFetchType_MofShadowMot,
	DrShdDataFetchType_MofShadowMotTex,
	DrShdDataFetchType_MeshVtxAdd,
	DrShdDataFetchType_COUNT,
};

class DrShdDataManager : public mm::NoCopy
{
public:
	explicit DrShdDataManager(ml::DrManager* InDrawManager);
	~DrShdDataManager();
	void InitializeWork();
	void InitializeShaders();
	void InitializeRainGeometry();
	void InitializeAlphaTestUniforms();
	grlib::Buffer1* GetStreamOutBuffer(uint32 InIndex);
	grlib::Buffer1* GetAlphaTestUniformBlock(float InAlphaRef);
	ml::DrShdDataShader& GetDebugShader(ml::DrShdDataDebugType InType);
	ml::DrShdDataShader& GetSelectShader(ml::DrShdDataSelectType InType);
	ml::DrShdDataShader& GetShadowShader(ml::DrShdDataShadowType InType);
	ml::DrShdDataShader& GetPostShader(ml::DrShdDataPostType InType);
	ml::DrShdDataShader& GetComputeShader(ml::DrShdDataComputeType InType);
	ml::DrShdDataStreamOutShader& GetStreamOutShader(ml::DrShdDataStreamOutType InType);
	ml::DrShdDataDepthPassShader& GetDepthPassShader(ml::DrShdDataDepthPassType InType);
	ml::DrShdDataShadowPassShader& GetShadowPassShader(ml::DrShdDataShadowPassType InType);
	ml::DrShdDataMpfShader& GetMpfShader(ml::DrShdDataMpfType InType);
	ml::DrVertexFetch& GetVertexFetch(ml::DrShdDataFetchType InType);
	void BindScreenTriangle();
	void BindScreenTriangleTex();
	void BindScreenQuad();
	void BindScreenQuadTex();
	void BindBox();
	void BindParticleMesh();
	void BindRainMesh();
	void DrawPoints(uint32 InPointCount);
	void DrawPoints(uint32 InPointCount, uint32 InInstanceCount);
	void DrawScreenTriangle();
	void DrawScreenQuad();
	void DrawBox();
	void DrawParticleMesh(uint32 InInstanceCount);
	void DrawRainMesh();

private:
	ml::DrManager* DrawManager = nullptr;
	grlib::ShaderList<ml::DrShdDataShader> ShaderList;
	grlib::Buffer1 StreamOutBuffers[2];
	ml::DrShdDataShader* CategoryShaders[ml::DrShdDataCategory_COUNT] = {};
	ml::DrShdDataStreamOutShader* StreamOutShaders = nullptr;
	ml::DrShdDataDepthPassShader* DepthShaders = nullptr;
	ml::DrShdDataShadowPassShader* ShadowShaders = nullptr;
	ml::DrShdDataMpfShader* MpfShaders = nullptr;
	ml::DrVertexFetch VertexFetches[ml::DrShdDataFetchType_COUNT];
	grlib::BufferArray1 AlphaTestUniformBlockArray;
	grlib::VertexBuffer ScreenTriangleVertexBuffer;
	grlib::VertexBuffer ScreenTriangleTexVertexBuffer;
	grlib::VertexBuffer ScreenQuadVertexBuffer;
	grlib::VertexBuffer ScreenQuadTexVertexBuffer;
	grlib::VertexBuffer BoxVertexBuffer;
	grlib::VertexBuffer ParticleMeshVertexBuffer;
	grlib::VertexBuffer RainMeshVertexBuffer;
	grlib::IndexBuffer ScreenTriangleIndexBuffer;
	grlib::IndexBuffer ScreenQuadIndexBuffer;
	grlib::IndexBuffer BoxIndexBuffer;
	grlib::IndexBuffer ParticleMeshIndexBuffer;
	grlib::IndexBuffer RainMeshIndexBuffer;
	ml::File* ShaderFile = nullptr;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
