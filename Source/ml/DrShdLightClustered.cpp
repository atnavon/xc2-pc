#include "DrShdLightClustered.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrFogManager.h"
#include "DrIniManager.h"
#include "DrLightManager.h"
#include "DrLightObjPoint.h"
#include "DrLightObjSpot.h"
#include "DrManager.h"
#include "DrPixelDeferredManager.h"
#include "DrPixelManager.h"
#include "DrPixelPostManager.h"
#include "DrPixelPostObjShadowRaytrace.h"
#include "DrPixelPostObjTSSAO.h"
#include "DrShdDataManager.h"
#include "DrShdLightManager.h"
#include "DrShdLightShader.h"
#include "DrShdManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"

#include "mm/PackedBufferBuilder.h"

ml::DrShdLightClustered::DrShdLightClustered(ml::DrManager* InDrawManager, bool bInSubtract)
{
	DrawManager = InDrawManager;
	bSubtract = bInSubtract;

	Initialize();
}

ml::DrShdLightClustered::~DrShdLightClustered()
{
	mm::Free(DrawManager->GetWorkMem(), WorkBuffer);
}

void ml::DrShdLightClustered::Initialize()
{
	mm::PackedBufferBuilder Builder;

	for (uint32 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(i);

		Builder.Reserve<float>(ViewParams.DepthClusterCount + 2);
	}

	uint32 DataBufferSize;

	if (bSubtract)
	{
		DataBufferSize = 64;
	}
	else
	{
		DataBufferSize = 464;
	}

	const ml::DrShdLightClusteredParams& MainViewParams = GetClusterParams(0);
	uint32 ClusterMax = MainViewParams.WidthClusterCount * MainViewParams.HeightClusterCount * MainViewParams.DepthClusterCount;

	Builder.Reserve<ml::DrShdLightClusteredLightNode*>(ClusterMax);
	Builder.Reserve<ml::DrShdLightClusteredLightNode*>(ClusterMax);
	Builder.Reserve<ml::DrShdLightClusteredLightNode>(MainViewParams.ClusterLightMax * ClusterMax);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(DrawManager->GetWorkMem()));

	for (uint32 i = 0; i < RENDER_VIEW_MAX; ++i)
	{
		const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(i);
		ml::DrShdLightClusteredView& View = Views[i];

		uint32 ClusterCount = ViewParams.WidthClusterCount * ViewParams.HeightClusterCount * ViewParams.DepthClusterCount;

		View.PointLightBuffer.Initialize(POINT_LIGHT_BUFFER_ITEM_SIZE * ViewParams.LightMax, grlib::BufferUsageFlag_Uniform | grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write | grlib::BufferAccessFlag_Read);
		View.PointLightBuffer.SetDebugName("Point lights");

		View.SpotLightBuffer.Initialize(SPOT_LIGHT_BUFFER_ITEM_SIZE * ViewParams.LightMax, grlib::BufferUsageFlag_Uniform | grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write | grlib::BufferAccessFlag_Read);
		View.SpotLightBuffer.SetDebugName("Spot lights");

		View.ClusterListBuffer.Initialize(CLUSTER_LIST_BUFFER_ITEM_SIZE * ClusterCount, grlib::BufferUsageFlag_Uniform | grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write | grlib::BufferAccessFlag_Read);
		View.ClusterListBuffer.SetDebugName("Cluster list");

		View.IndexListBuffer.Initialize(INDEX_LIST_BUFFER_ITEM_SIZE * ViewParams.ClusterLightMax * ClusterCount, grlib::BufferUsageFlag_Uniform | grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write | grlib::BufferAccessFlag_Read);
		View.IndexListBuffer.SetDebugName("Cluster indices");

		View.ParamBuffer.Initialize(PARAM_BUFFER_SIZE, grlib::BufferUsageFlag_Uniform | grlib::BufferUsageFlag_Storage, grlib::BufferAccessFlag_Write);
		View.ParamBuffer.SetDebugName("Cluster params");

		View.DataBuffer.Initialize(DataBufferSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
		View.DataBuffer.SetDebugName("Clustered render params");

		View.ClusterDepthSplits = Builder.AddMany<float>(ViewParams.DepthClusterCount + 2);
	}

	PointLightListHeads = Builder.AddMany<ml::DrShdLightClusteredLightNode*>(ClusterMax);
	SpotLightListHeads = Builder.AddMany<ml::DrShdLightClusteredLightNode*>(ClusterMax);
	LightListNodeBuffer = Builder.AddMany<ml::DrShdLightClusteredLightNode>(MainViewParams.ClusterLightMax * ClusterMax);

	VertexFetch.InitializeLight();
}

void ml::DrShdLightClustered::BeginUpdate()
{
	const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(ActiveViewIndex);
	ml::DrShdLightClusteredView& View = Views[ActiveViewIndex];
	uint32 ClusterCount = ViewParams.WidthClusterCount * ViewParams.HeightClusterCount * ViewParams.DepthClusterCount;

	LightListNodeMax = ViewParams.ClusterLightMax * ClusterCount;

	View.PointLightCount = 0;
	View.SpotLightCount = 0;
	View.IndexCount = 0;

	PointLightBufferCursor = View.PointLightBuffer.GetBuffer();
	SpotLightBufferCursor = View.SpotLightBuffer.GetBuffer();

	mm::Mem::ZeroN(PointLightListHeads, ClusterCount);
	mm::Mem::ZeroN(SpotLightListHeads, ClusterCount);

	LightListNodeCount = 0;
}

void ml::DrShdLightClustered::EndUpdate()
{
	const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(ActiveViewIndex);
	ml::DrShdLightClusteredView& View = Views[ActiveViewIndex];

	if (View.PointLightCount or View.SpotLightCount)
	{
		UpdateClusters();

		if (View.IndexCount == 0)
		{
			return;
		}
	}
	else
	{
		mm::Mem::Zero(View.ClusterListBuffer.GetBuffer(), View.ClusterListBuffer.GetSize());
	}

	if (View.PointLightCount)
	{
		View.PointLightBuffer.Flush(0, POINT_LIGHT_BUFFER_ITEM_SIZE * View.PointLightCount);
	}

	if (View.SpotLightCount)
	{
		View.SpotLightBuffer.Flush(0, SPOT_LIGHT_BUFFER_ITEM_SIZE * View.SpotLightCount);
	}

	View.ClusterListBuffer.Flush();

	grlib::BufferWriter Writer(View.ParamBuffer.GetBuffer());

	const ml::DrRenderView& RenderView = DrawManager->GetView(ActiveViewIndex);

	Writer.UInt32(RenderView.RenderWidth / ViewParams.WidthClusterCount);
	Writer.UInt32(RenderView.RenderHeight / ViewParams.HeightClusterCount);
	Writer.UInt32(RenderView.RenderWidth);
	Writer.UInt32(RenderView.RenderHeight);
	Writer.UInt32(ViewParams.WidthClusterCount);
	Writer.UInt32(ViewParams.HeightClusterCount);
	Writer.UInt32(ViewParams.DepthClusterCount);
	Writer.UInt32(0);
	Writer.Float(-mm::Math::Log(View.FirstClusterDepth));
	Writer.Float(1.0f / mm::Math::Log(View.ClusterDepthMul));
	Writer.Float(ViewParams.DepthClusterCount - 1.0f);
	Writer.Float(View.IndexCount);

	View.ParamBuffer.Flush();
}

void ml::DrShdLightClustered::SetActiveView(uint8 InViewIndex)
{
	ActiveViewIndex = InViewIndex;
}

void ml::DrShdLightClustered::AddView(uint8 InViewIndex)
{
	const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(InViewIndex);
	ml::DrShdLightClusteredView& View = Views[InViewIndex];

	View.FirstClusterDepth = 5.0f;
	View.ClusterDepthMul = 1.36f;
	View.ClusterDepthSplits[0] = 0.0f;
	View.ClusterDepthSplits[1] = -View.FirstClusterDepth;

	for (uint32 i = 0; i < ViewParams.DepthClusterCount; ++i)
	{
		View.ClusterDepthSplits[i + 2] = View.ClusterDepthSplits[i + 1] * View.ClusterDepthMul;
	}
}

void ml::DrShdLightClustered::RemoveView(uint8 InViewIndex)
{
}

void ml::DrShdLightClustered::Render()
{
	ml::DrShdLightClusteredView& View = Views[ActiveViewIndex];

	if (bSubtract)
	{
		if (not View.IndexCount or not (View.PointLightCount + View.SpotLightCount))
		{
			return;
		}
	}

	GRL_DRAW_SCOPE(bSubtract ? "Clustered subtract lighting" : "Clustered lighting");

	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager(ActiveViewIndex).GetViewManager();
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	ml::DrPixelManager& PixelManager = DrawManager->GetPixelManager();
	ml::DrLightManager& LightManager = DrawManager->GetLightManager(ActiveViewIndex);
	ml::DrFogManager& FogManager = DrawManager->GetFogManager(ActiveViewIndex);
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdLightManager& ShaderLightManager = DrawManager->GetShaderManager().GetLightManager();
	ml::DrAPCache& APCache = DrawManager->GetAPCache();

	bool bFog = DrawManager->GetFogManager(ActiveViewIndex).IsFogEnable();
	bool bWetness = PostParams.WetnessOutdoorStrength > 0.0f or PostParams.WetnessPuddlesStrength > 0.0f;

	grlib::BufferWriter Writer(View.DataBuffer.GetBuffer());

	Writer.Mat44Transpose(ViewManager.GetInvProjMatrix());

	if (not bSubtract)
	{
		grlib::Texture* ShadowBufferTexture = PixelManager.GetDeferredManager().GetShadowBufferOutputTexture();

		uint16 ShadowTextureWidth = ShadowBufferTexture->GetWidth();
		uint16 ShadowTextureHeight = ShadowBufferTexture->GetHeight();

		Writer.Vec4(1.0f - (1.0f / ShadowTextureWidth), 1.0f - (1.0f / ShadowTextureHeight), 0.5f / ShadowTextureWidth, 0.5f / ShadowTextureHeight);

		grlib::ColorTarget* ColorTarget = PixelManager.GetColorTarget(ml::DrPixelColorTargetType_HDR);
		uint16 TargetWidth = ColorTarget->GetWidth();
		uint16 TargetHeight = ColorTarget->GetHeight();

		Writer.Vec4(TargetWidth * 0.5f, TargetHeight * 0.5f, 2.0f / TargetWidth, 2.0f / TargetHeight);

		Writer.Float(PostParams.TSSAOIntensityMul);
		Writer.Float(0.0f);
		Writer.Float(mm::Math::Sat(1.0f - PostParams.TSSAOWeakenRatio));
		Writer.Float(PostParams.TSSAOOutputStrength);

		Writer.Float(PixelManager.GetGamma());
		Writer.Float(PixelManager.GetBloomEmissiveStrength() / (PostParams.BloomEmissiveStrength + 0.0001f));
		Writer.Float(0.0f);
		Writer.Float(0.0f);

		Writer.Float(1.0f / PixelManager.GetTonemapExposure());
		Writer.Float(0.0f);
		Writer.Float(1.0f / PixelManager.GetTonemapExposure());
		Writer.Float(0.0f);

		float ToonParams[16];

		ToonParams[0] = PostParams.ToonIBLScale;
		ToonParams[1] = PostParams.ToonShadowAlpha;

		if (PostParams.bToonDirLightScale)
		{
			ToonParams[2] = PostParams.ToonDirLightScale;
		}
		else
		{
			ToonParams[2] = 1.0f;
		}

		ToonParams[3] = PostParams.ToonCharShadowAlpha;

		if (PostParams.ToonDirType)
		{
			ToonParams[4] = 1.0f;
			ToonParams[5] = PostParams.ToonDirIndoor;

			mm::Vec3 ToonDir = LightManager.GetToonShadingDir();
			mm::Vec3 SunDir = -LightManager.GetSunDirection();

			if (mm::Vec3::LengthXZ(ToonDir) > 0.00001f)
			{
				mm::Vec2 ToonDir2D = mm::Vec2::Normalize(mm::Vec2(ToonDir));
				mm::Vec2 SunDir2D = mm::Vec2::Normalize(mm::Vec2(SunDir));

				ToonParams[6] = PostParams.ToonDirBackBrightness * (0.5f - (mm::Vec2::Dot(ToonDir2D, SunDir2D) * 0.5f));
			}
			else
			{
				ToonParams[6] = ToonDir.Y > 0.0f ? 1.0f : 0.0f;
			}
		}
		else
		{
			ToonParams[4] = 0.0f;
			ToonParams[5] = 0.0f;
			ToonParams[6] = 0.0f;
		}

		ToonParams[7] = PostParams.ToonCharShadowMin;

		mm::Vec3 ShadingViewDir = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewManager.GetViewMatrix(), LightManager.GetToonShadingDir()));

		ToonParams[8] = ShadingViewDir.X;
		ToonParams[9] = ShadingViewDir.Y;
		ToonParams[10] = ShadingViewDir.Z;

		if (PostParams.bToonDirPointSpot)
		{
			ToonParams[11] = mm::Math::Min(PostParams.ToonDirPointSpotRatio, 0.999f);
		}
		else
		{
			ToonParams[11] = 0.0f;
		}

		ToonParams[12] = 0.3f;
		ToonParams[13] = 2.0f;
		ToonParams[14] = 0.0f;
		ToonParams[15] = 0.0f;

		Writer.FloatArray(ToonParams, mm::CountOf(ToonParams));

		uint32 SkyLightCount = LightManager.GetSkyLightCount();
		mm::Col3 SunLightColor;
		mm::Vec3 SunLightDir;
		float SunLightShadowStrength = LightManager.GetSunLightShadowStrength();
		mm::Col3 SunLightShadowColor = PostParams.SunShadowColor * mm::Col3(SunLightShadowStrength);
		mm::Col3 SkyLightColor;
		mm::Vec3 SkyLightDir;

		if (SkyLightCount > 0)
		{
			SunLightColor = LightManager.GetSkyLightColor(0);
			SunLightDir = mm::Mat44::TransformDir(ViewManager.GetViewMatrix(), -LightManager.GetSkyLightDirection(0));
		}
		else
		{
			SunLightColor = mm::Col3::Black;
			SunLightDir = mm::Vec3::UnitX;
		}

		if (SkyLightCount > 1)
		{
			SkyLightColor = LightManager.GetSkyLightColor(1);
			SkyLightDir = mm::Mat44::TransformDir(ViewManager.GetViewMatrix(), -LightManager.GetSkyLightDirection(1));
		}
		else
		{
			SkyLightColor = mm::Col3::Black;
			SkyLightDir = mm::Vec3::UnitX;
		}

		Writer.Vec3(SunLightColor);
		Writer.Float(0.0f);

		Writer.Vec3(SkyLightColor);
		Writer.Float(0.0f);

		Writer.Vec3(SunLightDir);
		Writer.Float(1.0f);

		Writer.Vec3(SkyLightDir);
		Writer.Float(1.0f);

		Writer.Vec4(SunLightShadowColor.R, SunLightShadowColor.G, SunLightShadowColor.B, 1.0f - SunLightShadowStrength);
		Writer.Vec4(SunLightShadowStrength, 1.0f - SunLightShadowStrength, 0.0f, 0.0f);

		Writer.Vec3(mm::Mat44::GetUp(ViewManager.GetViewMatrix()));
		Writer.Float(0.0f);

		float WetnessRoughness = mm::Math::Min(1.0f - PostParams.WetnessShininessMax, 0.99f);

		Writer.Vec4(PostParams.WetnessOutdoorStrength, WetnessRoughness, PostParams.WetnessDarkness, PostParams.WetnessOutdoorStrength * PostParams.WetnessShininessScale);
		Writer.Vec4(1.25f / (1.0f - WetnessRoughness), PostParams.WetnessPuddlesStrength, 0.0f, 0.0f);

		Writer.Vec3(FogManager.GetUpViewDir());
		Writer.Float(FogManager.GetSkyIntensity());

		Writer.Vec3(FogManager.GetSunViewDir());
		Writer.Float(0.0f);

		Writer.Vec3(FogManager.GetColor());
		Writer.Float(0.0f);

		Writer.Vec3(FogManager.GetHorizonColor());
		Writer.Float(FogManager.GetHorizonFalloff());

		Writer.Vec3(FogManager.GetSunColor());
		Writer.Float(FogManager.GetSunFalloff());

		Writer.Float(FogManager.GetStart());
		Writer.Float(FogManager.GetRangeRcp());
		Writer.Float(FogManager.GetFalloff());
		Writer.Float(FogManager.GetDensity());

		float LeafRoughnessMax = 1.0f - PostParams.LeafSpecularShininessMax;
		float LeafRoughnessMin = 1.0f - PostParams.LeafSpecularShininessMin;

		Writer.Vec4(-LeafRoughnessMax, 1.0f / mm::Math::Max(LeafRoughnessMin - LeafRoughnessMax, 0.001f), PostParams.LeafSpecularRatio, 0.0f);
	}

	View.DataBuffer.Flush();

	ml::DrShdLightShader& LightShader = ShaderLightManager.GetClusteredShader(bSubtract ? ml::DrShdLightClusteredType_subtractClustered : ml::DrShdLightClusteredType_clustered);
	uint32 MaterialPassCount = 0;

	if (bSubtract)
	{
		MaterialPassCount = 1;
		PixelManager.SetSubtractLightRenderTarget();

		grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Min);
		grlib::State::SetDepthStateOff();
		grlib::State::SetStencilState(true, grlib::ComparisonFunc_NotEqual, 0, ml::DrStencilFlag_AmbientOcclusion, ml::DrStencilFlag_AmbientOcclusion, grlib::StencilOp_Keep, grlib::StencilOp_Keep, grlib::StencilOp_Keep);
		grlib::State::SetColorWrite(0, false, false, true, false);
	}
	else
	{
		MaterialPassCount = 5;
		PixelManager.SetLightRenderTarget();

		grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_One, grlib::BlendOp_Add);
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_Equal);
		grlib::State::SetStencilStateOff();
	}

	grlib::State::SetCullModeOff();

	for (uint32 i = 0; i < MaterialPassCount; ++i)
	{
		if (not bSubtract)
		{
			LightShader.SetDeclarationByName("matId", i + 1);
			LightShader.SetDeclarationByName("ENABLE_FOG", bFog ? 1 : 2);
			LightShader.SetDeclarationByName("ENABLE_WET_SURFACE", bWetness ? 1 : 2);
		}

		LightShader.BindProgram();

		grlib::ShaderProgram* Program = LightShader.GetActiveProgram();

		View.DataBuffer.BindUniformBlock(0);
		View.PointLightBuffer.BindUniformBlock(1);
		View.SpotLightBuffer.BindUniformBlock(2);
		View.ClusterListBuffer.BindStorageBuffer(0);
		View.ParamBuffer.BindStorageBuffer(1);
		View.IndexListBuffer.BindStorageBuffer(2);

		uint32 DepthTexLocation = Program->GetTextureLocation("gTDep");

		APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
		APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_PackedDepth), DepthTexLocation);

		if (not bSubtract)
		{
			uint32 EtcTexLocation = Program->GetTextureLocation("gTEtc");
			uint32 NormalTexLocation = Program->GetTextureLocation("gTNom");
			uint32 ColorTexLocation = Program->GetTextureLocation("gTCol");
			uint32 SpecularColorTexLocation = Program->GetTextureLocation("gTSpecularCol");
			uint32 VelocityTexLocation = Program->GetTextureLocation("gTVelocity");
			uint32 DownDepthTexLocation = Program->GetTextureLocation("gTDownDepth");
			uint32 ToonLightGradTexLocation = Program->GetTextureLocation("gTToonGrad");
			uint32 ToonDarkGradTexLocation = Program->GetTextureLocation("gTToonDarkGrad");
			uint32 ShadowTexLocation = Program->GetTextureLocation("gShdTex");
			uint32 ShdowRaytraceTexLocation = Program->GetTextureLocation("gTRaytraceShadow");
			uint32 TSSAOTexLocation = Program->GetTextureLocation("gTSSAO");
			uint32 AmbientBRDFTexLocation = Program->GetTextureLocation("gTAmbBRDF");
			uint32 DiffuseIBLTexLocation = Program->GetTextureLocation("gTDiffuseIBL");
			uint32 SpecularIBLTexLocation = Program->GetTextureLocation("gTSpecularIBL");

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
			APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_Etc), EtcTexLocation);
			APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_NormalsAO), NormalTexLocation);
			APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_Color), ColorTexLocation);
			APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_SpecularColor), SpecularColorTexLocation);
			APCache.SetTexture(PixelManager.GetColorTarget(ml::DrPixelColorTargetType_Velocity), VelocityTexLocation);
			APCache.SetTexture(PixelManager.GetPostManager().GetDownLinearDepthTarget(), DownDepthTexLocation);

			APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Linear);
			APCache.SetTexture(PixelManager.GetPostManager().GetToonLightGradTexture(), ToonLightGradTexLocation);
			APCache.SetTexture(PixelManager.GetPostManager().GetToonDarkGradTexture(), ToonDarkGradTexLocation);
			APCache.SetTexture(PixelManager.GetDeferredManager().GetShadowBufferOutputTexture(), ShadowTexLocation);

			if (PostParams.bShadowRaytrace)
			{
				APCache.SetTexture(PixelManager.GetPostManager().GetShadowRaytrace().GetOutputTexture(), ShdowRaytraceTexLocation);
			}
			else
			{
				APCache.SetTexture(PixelManager.GetZeroTexture(), ShdowRaytraceTexLocation);
			}

			if (PostParams.bTSSAO)
			{
				APCache.SetTexture(PixelManager.GetPostManager().GetTSSAO().GetAOTexture(), TSSAOTexLocation);
			}
			else
			{
				APCache.SetTexture(PixelManager.GetOneTexture(), TSSAOTexLocation);
			}

			APCache.SetTexture(DrawManager->GetIniManager().GetAmbientBRDFTexture(), AmbientBRDFTexLocation);
			APCache.SetTexture(PixelManager.GetDiffuseIBLTarget(), DiffuseIBLTexLocation);
			APCache.SetTexture(PixelManager.GetSpecularIBLTarget(), SpecularIBLTexLocation);
		}

		ShaderDataManager.BindScreenTriangleTex();
		ShaderDataManager.DrawScreenTriangle();
	}

	if (bSubtract)
	{
		grlib::State::SetColorWrite(0, true, true, true, true);
	}
}

void ml::DrShdLightClustered::UpdateClusters()
{
	const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(ActiveViewIndex);
	ml::DrShdLightClusteredView& View = Views[ActiveViewIndex];

	uint8* IndexListData = mm::Cast<uint8>(View.IndexListBuffer.GetBuffer());
	uint32* ClusterListData = mm::Cast<uint32>(View.ClusterListBuffer.GetBuffer());
	const float* PointLightListData = mm::Cast<float>(View.PointLightBuffer.GetBuffer());
	const float* SpotLightListData = mm::Cast<float>(View.SpotLightBuffer.GetBuffer());

	for (uint32 i = 0; i < View.PointLightCount; ++i)
	{
		const float* PointLightData = mm::Mem::Offset<float>(PointLightListData, POINT_LIGHT_BUFFER_ITEM_SIZE * i);
		mm::Vec3 ViewPos = mm::Vec3(PointLightData[4], PointLightData[5], PointLightData[6]);
		float Size = PointLightData[7];

		int32 StartX;
		int32 StartY;
		int32 StartZ;
		int32 EndX;
		int32 EndY;
		int32 EndZ;

		FindClustersContainingSphere(StartX, EndX, StartY, EndY, StartZ, EndZ, ViewPos, Size);

		for (int32 Z = StartZ; Z <= EndZ; ++Z)
		{
			for (int32 Y = StartY; Y <= EndY; ++Y)
			{
				for (int32 X = StartX; X <= EndX; ++X)
				{
					if (LightListNodeCount >= LightListNodeMax)
					{
						break;
					}

					uint32 ClusterIndex = mm::Math::Index3D(X, Y, Z, ViewParams.HeightClusterCount, ViewParams.DepthClusterCount);
					ml::DrShdLightClusteredLightNode& Node = LightListNodeBuffer[LightListNodeCount++];

					Node.LightIndex = i;
					Node.Next = PointLightListHeads[ClusterIndex];

					PointLightListHeads[ClusterIndex] = &Node;
				}
			}
		}
	}

	const mm::Mat44& InvProjMatrix = DrawManager->GetCalcManager(ActiveViewIndex).GetViewManager().GetInvProjMatrix();
	float ClusterWidth = 1.0f / ViewParams.WidthClusterCount;
	float ClusterHeight = 1.0f / ViewParams.HeightClusterCount;

	for (uint32 i = 0; i < View.SpotLightCount; ++i)
	{
		const float* SpotLightData = mm::Mem::Offset<float>(SpotLightListData, SPOT_LIGHT_BUFFER_ITEM_SIZE * i);
		mm::Vec3 ViewPos = mm::Vec3(SpotLightData[4], SpotLightData[5], SpotLightData[6]);
		mm::Vec3 ViewDir = -mm::Vec3(SpotLightData[12], SpotLightData[13], SpotLightData[14]);
		float Size = SpotLightData[7];
		float HalfAngle = mm::Math::ACos(SpotLightData[8]);

		int32 StartX;
		int32 StartY;
		int32 StartZ;
		int32 EndX;
		int32 EndY;
		int32 EndZ;

		FindClustersContainingSphere(StartX, EndX, StartY, EndY, StartZ, EndZ, ViewPos, Size);

		for (int32 X = StartX; X <= EndX; ++X)
		{
			float ClusterX = (X + 1.0f) * ClusterWidth;
			float ScreenX = (ClusterX * 2.0f) - 1.0f;

			mm::Vec3 P0 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(ScreenX, -1.0f, 1.0f));
			mm::Vec3 P1 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(ScreenX, 1.0f, 1.0f));
			mm::Vec3 PlaneDir = mm::Vec3::Normalize(mm::Vec3::Cross(P0, P1));

			if (TestPlaneCone(mm::Vec3::Zero, PlaneDir, ViewPos, ViewDir, Size, HalfAngle))
			{
				break;
			}
			else
			{
				StartX++;
			}
		}

		for (int32 X = EndX; X >= StartX; --X)
		{
			float ClusterX = X * ClusterWidth;
			float ScreenX = (ClusterX * 2.0f) - 1.0f;

			mm::Vec3 P0 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(ScreenX, -1.0f, 1.0f));
			mm::Vec3 P1 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(ScreenX, 1.0f, 1.0f));
			mm::Vec3 PlaneDir = mm::Vec3::Normalize(mm::Vec3::Cross(P1, P0));

			if (TestPlaneCone(mm::Vec3::Zero, PlaneDir, ViewPos, ViewDir, Size, HalfAngle))
			{
				break;
			}
			else
			{
				--EndX;
			}
		}

		for (int32 Y = StartY; Y <= EndY; ++Y)
		{
			float ClusterY = (Y + 1.0f) * ClusterHeight;
			float ScreenY = (ClusterY * 2.0f) - 1.0f;

			mm::Vec3 P0 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(-1.0f, ScreenY, 1.0f));
			mm::Vec3 P1 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(1.0f, ScreenY, 1.0f));
			mm::Vec3 PlaneDir = mm::Vec3::Normalize(mm::Vec3::Cross(P1, P0));

			if (TestPlaneCone(mm::Vec3::Zero, PlaneDir, ViewPos, ViewDir, Size, HalfAngle))
			{
				break;
			}
			else
			{
				StartY++;
			}
		}

		for (int32 Y = EndY; Y >= StartY; --Y)
		{
			float ClusterY = Y * ClusterHeight;
			float ScreenY = (ClusterY * 2.0f) - 1.0f;

			mm::Vec3 P0 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(-1.0f, ScreenY, 1.0f));
			mm::Vec3 P1 = mm::Mat44::TransformCoord(InvProjMatrix, mm::Vec3(1.0f, ScreenY, 1.0f));
			mm::Vec3 PlaneDir = mm::Vec3::Normalize(mm::Vec3::Cross(P0, P1));

			if (TestPlaneCone(mm::Vec3::Zero, PlaneDir, ViewPos, ViewDir, Size, HalfAngle))
			{
				break;
			}
			else
			{
				--EndY;
			}
		}

		for (int32 Z = StartZ; Z <= EndZ; ++Z)
		{
			float ClusterZ = View.ClusterDepthSplits[Z + 1];

			if (TestPlaneCone(mm::Vec3(0.0f, 0.0f, ClusterZ), -mm::Vec3::UnitZ, ViewPos, ViewDir, Size, HalfAngle))
			{
				break;
			}
			else
			{
				StartZ++;
			}
		}

		for (int32 Z = EndZ; Z >= StartZ; --Z)
		{
			float ClusterZ = View.ClusterDepthSplits[Z];

			if (TestPlaneCone(mm::Vec3(0.0f, 0.0f, ClusterZ), mm::Vec3::UnitZ, ViewPos, ViewDir, Size, HalfAngle))
			{
				break;
			}
			else
			{
				--EndZ;
			}
		}

		for (int32 Z = StartZ; Z <= EndZ; ++Z)
		{
			for (int32 Y = StartY; Y <= EndY; ++Y)
			{
				for (int32 X = StartX; X <= EndX; ++X)
				{
					if (LightListNodeCount >= LightListNodeMax)
					{
						break;
					}

					uint32 ClusterIndex = mm::Math::Index3D(X, Y, Z, ViewParams.HeightClusterCount, ViewParams.DepthClusterCount);
					ml::DrShdLightClusteredLightNode& Node = LightListNodeBuffer[LightListNodeCount++];

					Node.LightIndex = i;
					Node.Next = SpotLightListHeads[ClusterIndex];

					SpotLightListHeads[ClusterIndex] = &Node;
				}
			}
		}
	}

	View.IndexCount = 0;

	for (uint32 X = 0; X < ViewParams.WidthClusterCount; ++X)
	{
		for (uint32 Y = 0; Y < ViewParams.HeightClusterCount; ++Y)
		{
			for (uint32 Z = 0; Z < ViewParams.DepthClusterCount; ++Z)
			{
				uint32 ClusterIndex = mm::Math::Index3D(X, Y, Z, ViewParams.HeightClusterCount, ViewParams.DepthClusterCount);
				uint32* ClusterData = mm::Mem::Offset<uint32>(ClusterListData, CLUSTER_LIST_BUFFER_ITEM_SIZE * ClusterIndex);
				uint32 ClusterFirstIndex = View.IndexCount;
				uint32 PointLightCount = 0;
				uint32 SpotLightCount = 0;
				ml::DrShdLightClusteredLightNode* PointLightNode = PointLightListHeads[ClusterIndex];

				while (PointLightNode)
				{
					IndexListData[View.IndexCount++] = PointLightNode->LightIndex;
					PointLightCount++;

					PointLightNode = PointLightNode->Next;
				}

				ml::DrShdLightClusteredLightNode* SpotLightNode = SpotLightListHeads[ClusterIndex];

				while (SpotLightNode)
				{
					IndexListData[View.IndexCount++] = SpotLightNode->LightIndex;
					SpotLightCount++;

					SpotLightNode = SpotLightNode->Next;
				}

				ClusterData[0] = ClusterFirstIndex;
				ClusterData[1] = PointLightCount | (SpotLightCount << 16);

				if (PointLightCount or SpotLightCount)
				{
					bool bDeduplicated = false;

					if (Z > 0 and not bDeduplicated)
					{
						uint32 AdjClusterIndex = mm::Math::Index3D(X, Y, Z - 1, ViewParams.HeightClusterCount, ViewParams.DepthClusterCount);
						const uint32* AdjClusterData = mm::Mem::Offset<uint32>(ClusterListData, CLUSTER_LIST_BUFFER_ITEM_SIZE * AdjClusterIndex);

						if (AdjClusterData[1] == ClusterData[1])
						{
							uint32 AdjClusterFirstIndex = AdjClusterData[0];

							bDeduplicated = true;

							for (uint32 i = 0; i < (PointLightCount + SpotLightCount); ++i)
							{
								if (IndexListData[ClusterFirstIndex + i] != IndexListData[AdjClusterFirstIndex + i])
								{
									bDeduplicated = false;

									break;
								}
							}

							if (bDeduplicated)
							{
								ClusterData[0] = AdjClusterFirstIndex;
								View.IndexCount = ClusterFirstIndex;
							}
						}
					}

					if (X > 0 and not bDeduplicated)
					{
						uint32 AdjClusterIndex = mm::Math::Index3D(X - 1, Y, Z, ViewParams.HeightClusterCount, ViewParams.DepthClusterCount);
						const uint32* AdjClusterData = mm::Mem::Offset<uint32>(ClusterListData, CLUSTER_LIST_BUFFER_ITEM_SIZE * AdjClusterIndex);

						if (AdjClusterData[1] == ClusterData[1])
						{
							uint32 AdjClusterFirstIndex = AdjClusterData[0];

							bDeduplicated = true;

							for (uint32 i = 0; i < (PointLightCount + SpotLightCount); ++i)
							{
								if (IndexListData[ClusterFirstIndex + i] != IndexListData[AdjClusterFirstIndex + i])
								{
									bDeduplicated = false;

									break;
								}
							}

							if (bDeduplicated)
							{
								ClusterData[0] = AdjClusterFirstIndex;
								View.IndexCount = ClusterFirstIndex;
							}
						}
					}

					if (Y > 0 and not bDeduplicated)
					{
						uint32 AdjClusterIndex = mm::Math::Index3D(X, Y - 1, Z, ViewParams.HeightClusterCount, ViewParams.DepthClusterCount);
						const uint32* AdjClusterData = mm::Mem::Offset<uint32>(ClusterListData, CLUSTER_LIST_BUFFER_ITEM_SIZE * AdjClusterIndex);

						if (AdjClusterData[1] == ClusterData[1])
						{
							uint32 AdjClusterFirstIndex = AdjClusterData[0];

							bDeduplicated = true;

							for (uint32 i = 0; i < (PointLightCount + SpotLightCount); ++i)
							{
								if (IndexListData[ClusterFirstIndex + i] != IndexListData[AdjClusterFirstIndex + i])
								{
									bDeduplicated = false;

									break;
								}
							}

							if (bDeduplicated)
							{
								ClusterData[0] = AdjClusterFirstIndex;
								View.IndexCount = ClusterFirstIndex;
							}
						}
					}
				}
			}
		}
	}

	View.IndexListBuffer.Flush(0, INDEX_LIST_BUFFER_ITEM_SIZE * View.IndexCount);
}

void ml::DrShdLightClustered::FindClustersContainingSphere(int32& OutStartX, int32& OutEndX, int32& OutStartY, int32& OutEndY, int32& OutStartZ, int32& OutEndZ, const mm::Vec3& InCenter, float InRadius)
{
	const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(ActiveViewIndex);
	ml::DrShdLightClusteredView& View = Views[ActiveViewIndex];
	const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager(ActiveViewIndex).GetViewManager();
	float Near = ViewManager.GetNear();

	float LogDepthOffset = mm::Math::Log(View.FirstClusterDepth);
	float LogDepthFactor = 1.0f / mm::Math::Log(View.ClusterDepthMul);
	float LogDepthMin = mm::Math::Log(mm::Math::Max(-InCenter.Z - InRadius, Near));
	float LogDepthMax = mm::Math::Log(mm::Math::Max(-InCenter.Z + InRadius, Near));

	OutStartZ = mm::Math::ClampExc(mm::Math::Floor((LogDepthFactor * (LogDepthMin - LogDepthOffset)) + 1.0f), 0, ViewParams.DepthClusterCount);
	OutEndZ = mm::Math::ClampExc(mm::Math::Ceil((LogDepthFactor * (LogDepthMax - LogDepthOffset)) + 1.0f), 0, ViewParams.DepthClusterCount);

	const mm::Mat44& ProjMatrix = ViewManager.GetProjMatrix();

	mm::Vec2 MinProj = mm::Vec2(2.0f);
	mm::Vec2 MaxProj = mm::Vec2(-2.0f);

	static float RadiusFactors[] = { 1.0f, -1.0f };

	for (uint32 i = 0; i < 2; ++i)
	{
		for (uint32 j = 0; j < 2; ++j)
		{
			for (uint32 k = 0; k < 2; ++k)
			{
				float ViewPosX = InCenter.X + InRadius * RadiusFactors[i];
				float ViewPosY = InCenter.Y + InRadius * RadiusFactors[j];
				float ViewPosZ = mm::Math::Min(InCenter.Z + InRadius * RadiusFactors[k], -Near);

				mm::Vec3 Proj = mm::Mat44::TransformCoord(ProjMatrix, mm::Vec3(ViewPosX, ViewPosY, ViewPosZ));

				MinProj = mm::Vec2::Min(MinProj, mm::Vec2(Proj.X, Proj.Y));
				MaxProj = mm::Vec2::Max(MaxProj, mm::Vec2(Proj.X, Proj.Y));
			}
		}
	}

	OutStartX = mm::Math::ClampExc(mm::Math::Floor(((MinProj.X * 0.5f) + 0.5f) * ViewParams.WidthClusterCount), 0, ViewParams.WidthClusterCount);
	OutEndX = mm::Math::ClampExc(mm::Math::Ceil(((MaxProj.X * 0.5f) + 0.5f) * ViewParams.WidthClusterCount), 0, ViewParams.WidthClusterCount);

	OutStartY = mm::Math::ClampExc(mm::Math::Floor(((MinProj.Y * 0.5f) + 0.5f) * ViewParams.HeightClusterCount), 0, ViewParams.HeightClusterCount);
	OutEndY = mm::Math::ClampExc(mm::Math::Ceil(((MaxProj.Y * 0.5f) + 0.5f) * ViewParams.HeightClusterCount), 0, ViewParams.HeightClusterCount);
}

bool ml::DrShdLightClustered::TestPlaneCone(const mm::Vec3& InPlanePoint, const mm::Vec3& InPlaneDir, const mm::Vec3& InPos, const mm::Vec3& InDir, float InSize, float InHalfAngle)
{
	float PosToPlane = mm::Vec3::Dot(InPos - InPlanePoint, InPlaneDir);

	if (PosToPlane > InSize)
	{
		return false;
	}

	if (PosToPlane <= 0.001f)
	{
		return true;
	}

	float PlaneToDir = mm::Vec3::Dot(-InDir, InPlaneDir);
	float PosAngle = mm::Math::ACos(PosToPlane / InSize);
	float DirAngle = mm::Math::ACos(PlaneToDir);

	return (InHalfAngle + PosAngle) >= (DirAngle - 0.052f);
}

void ml::DrShdLightClustered::RegisterPointLight(const ml::DrLightObjPoint* InLightObj)
{
	const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(ActiveViewIndex);
	ml::DrShdLightClusteredView& View = Views[ActiveViewIndex];

	if (View.PointLightCount >= ViewParams.LightMax)
	{
		return;
	}

	const mm::Mat44& ViewMatrix = DrawManager->GetCalcManager().GetViewManager().GetViewMatrix();
	mm::Vec3 ViewPos = mm::Mat44::TransformPos(ViewMatrix, InLightObj->GetPosition());

	grlib::BufferWriter Writer(PointLightBufferCursor);

	Writer.Vec3(InLightObj->GetColor());
	Writer.Float(InLightObj->GetFalloffStart());
	Writer.Vec3(ViewPos);
	Writer.Float(InLightObj->GetSize());
	Writer.Float(1.0f / InLightObj->GetSize());
	Writer.Float(0.0f);
	Writer.Float(InLightObj->GetSpecular());
	Writer.Float(InLightObj->GetFalloff());

	PointLightBufferCursor = mm::Mem::Offset(PointLightBufferCursor, POINT_LIGHT_BUFFER_ITEM_SIZE);
	View.PointLightCount++;
}

void ml::DrShdLightClustered::RegisterSpotLight(const ml::DrLightObjSpot* InLightObj)
{
	const ml::DrShdLightClusteredParams& ViewParams = GetClusterParams(ActiveViewIndex);
	ml::DrShdLightClusteredView& View = Views[ActiveViewIndex];

	if (View.SpotLightCount >= ViewParams.LightMax)
	{
		return;
	}

	const mm::Mat44& ViewMatrix = DrawManager->GetCalcManager().GetViewManager().GetViewMatrix();
	mm::Vec3 ViewPos = mm::Mat44::TransformPos(ViewMatrix, InLightObj->GetPosition());
	mm::Vec3 ViewDir = mm::Mat44::TransformDir(ViewMatrix, -InLightObj->GetDirection());
	float HalfAngleOuter = InLightObj->GetAngle() * 0.5f;
	float HalfAngleInner = HalfAngleOuter * (1.0f - InLightObj->GetInnerAngleRatio());
	float CosHalfAngleOuter = mm::Math::Cos(HalfAngleOuter);
	float CosHalfAngleInner = mm::Math::Cos(HalfAngleInner);
	float AngularFalloff;

	if (mm::Math::Abs(HalfAngleOuter - HalfAngleInner) > 0.0001f)
	{
		AngularFalloff = 1.0f / (CosHalfAngleInner - CosHalfAngleOuter);
	}
	else
	{
		AngularFalloff = MM_LARGE_FLOAT;
	}

	grlib::BufferWriter Writer(SpotLightBufferCursor);

	Writer.Vec3(InLightObj->GetColor());
	Writer.Float(InLightObj->GetFalloffStart());
	Writer.Vec3(ViewPos);
	Writer.Float(InLightObj->GetSize());
	Writer.Float(CosHalfAngleOuter);
	Writer.Float(AngularFalloff);
	Writer.Float(InLightObj->GetSpecular());
	Writer.Float(InLightObj->GetFalloff());
	Writer.Vec3(ViewDir);
	Writer.Float(1.0f / InLightObj->GetSize());

	SpotLightBufferCursor = mm::Mem::Offset(SpotLightBufferCursor, SPOT_LIGHT_BUFFER_ITEM_SIZE);
	View.SpotLightCount++;
}

const ml::DrShdLightClusteredParams& ml::DrShdLightClustered::GetClusterParams(uint8 InViewIndex)
{
	static ml::DrShdLightClusteredParams ClusterParams[2][2] =
	{
		{
			{ 20, 12, 16, 20, 256 },
			{ 5, 3, 4, 5, 16 },
		},
		{
			{ 5, 3, 4, 20, 128 },
			{ 5, 3, 4, 5, 16 },
		},
	};

	return ClusterParams[bSubtract][InViewIndex != 0];
}

grlib::Buffer2* ml::DrShdLightClustered::GetPointLightBuffer(uint8 InViewIndex)
{
	return &Views[InViewIndex].PointLightBuffer;
}

grlib::Buffer2* ml::DrShdLightClustered::GetSpotLightBuffer(uint8 InViewIndex)
{
	return &Views[InViewIndex].SpotLightBuffer;
}

grlib::Buffer2* ml::DrShdLightClustered::GetClusterListBuffer(uint8 InViewIndex)
{
	return &Views[InViewIndex].ClusterListBuffer;
}

grlib::Buffer2* ml::DrShdLightClustered::GetIndexListBuffer(uint8 InViewIndex)
{
	return &Views[InViewIndex].IndexListBuffer;
}

grlib::Buffer2* ml::DrShdLightClustered::GetParamBuffer(uint8 InViewIndex)
{
	return &Views[InViewIndex].ParamBuffer;
}
