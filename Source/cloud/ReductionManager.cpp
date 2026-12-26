#include "ReductionManager.h"

#include "Manager.h"
#include "ModelManager.h"
#include "ObjManager.h"
#include "PlaneManager.h"
#include "ShaderManager.h"
#include "VertexManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

cloud::ReductionManager::ReductionManager()
{
	SkyOcclusionQuery.Initialize(grlib::OcclusionQueryFlag_GpuRead);
	PlaneOcclusionQuery.Initialize(grlib::OcclusionQueryFlag_GpuRead);
	PlaneSideOcclusionQuery.Initialize(grlib::OcclusionQueryFlag_GpuRead);
	ModelOcclusionQuery.Initialize(grlib::OcclusionQueryFlag_GpuRead);
	DownDepthUniformBlock.Initialize(0x40, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	DownDepthUniformBlock.SetDebugName("Cloud reduction down depth");
}

cloud::ReductionManager::~ReductionManager()
{
}

void cloud::ReductionManager::UpdateTargets()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ObjParams& Params = ObjManager.GetParams();

	uint16 NewTargetWidth = mm::Math::AlignUp((uint32)(Params.RenderWidth * Params.ReductionWidthFactor), 8);
	uint16 NewTargetHeight = mm::Math::AlignUp((uint32)(Params.RenderHeight * Params.ReductionHeightFactor), 8);

	if (TargetWidth == NewTargetWidth and TargetHeight == NewTargetHeight)
	{
		return;
	}

	TargetWidth = NewTargetWidth;
	TargetHeight = NewTargetHeight;

	DepthTarget.InitializeDepthStencil(TargetWidth, TargetHeight, grlib::Format_DEPTH24, false, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
	DepthTarget.SetDebugName("Cloud reduction depth");

	DownDepthTarget.InitializeDepthStencil(TargetWidth, TargetHeight, grlib::Format_DEPTH24, false, grlib::TextureUsageFlag_DepthStencilTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
	DownDepthTarget.SetDebugName("Cloud reduction down depth");

	SkyTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
	SkyTarget.SetDebugName("Cloud reduction sky");

	PlaneTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
	PlaneTarget.SetDebugName("Cloud reduction plane");

	PlaneDepthTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RG16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
	PlaneDepthTarget.SetDebugName("Cloud reduction plane depth");

	PlaneBlurTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
	PlaneBlurTarget.SetDebugName("Cloud reduction plane blur");

	PlaneMaskTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RG8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
	PlaneMaskTarget.SetDebugName("Cloud reduction plane mask");

	ModelTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
	ModelTarget.SetDebugName("Cloud reduction model");

	PlaneCopyTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	PlaneCopyTarget.SetDebugName("Cloud reduction plane copy");

	PlaneDepthCopyTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RG16F, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	PlaneDepthCopyTarget.SetDebugName("Cloud reduction plane depth copy");

	PlaneMaskCopyTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RG8, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	PlaneMaskCopyTarget.SetDebugName("Cloud reduction plane mask copy");

	ModelCopyTarget.InitializeColorTarget(TargetWidth, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer);
	ModelCopyTarget.SetDebugName("Cloud reduction model copy");

	UpscaleTarget.InitializeColorTarget(TargetWidth * 2, TargetHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
	UpscaleTarget.SetDebugName("Cloud reduction upscale");
}

void cloud::ReductionManager::UpdateUniforms()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ObjParams& Params = ObjManager.GetParams();

	grlib::BufferWriter Writer(DownDepthUniformBlock.GetBuffer());

	Writer.Float(Params.Far - Params.Near);
	Writer.Float(Params.Far * Params.Near);
	Writer.Float(Params.Far);
	Writer.Float(0.0f);

	float PixelWidth = 1.0f / TargetWidth;
	float PixelHeight = 1.0f / TargetHeight;

	Writer.Vec4(PixelWidth * -0.5f, PixelHeight * -0.5f, PixelWidth, PixelHeight);

	Writer.Vec4(0.0f, 0.0f, 0.0f, PixelWidth);
	Writer.Vec4(PixelWidth, 0.0f, PixelWidth, PixelWidth);

	DownDepthUniformBlock.Flush();
}

void cloud::ReductionManager::Render()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	const cloud::ObjParams& Params = ObjManager.GetParams();

	bool bRenderSky = Params.bSkyEnable and not Params.bSkySkipRender;
	bool bRenderPlane = Params.bPlaneEnable and (not Params.bPlaneSkipRender or not Params.bPlaneSideSkipRender);
	bool bRenderModel = Params.bModelEnable and not Params.bModelSkipRender;

	if (not bRenderSky and not bRenderPlane and not bRenderModel)
	{
		return;
	}

	GRL_DRAW_SCOPE("Reduction");

	if (bRenderModel or bRenderPlane)
	{
		PlaneTarget.ClearColor(mm::Col4::Transparent.V);
	}

	RenderOcclusion(bRenderPlane, bRenderModel);
	RenderDepth();

	if (bRenderModel)
	{
		RenderStencil();
	}

	grlib::State::BarrierOrderFragments();
}

void cloud::ReductionManager::RenderDepth()
{
	GRL_DRAW_SCOPE("Depth");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::VertexManager& VertexManager = CloudManager.GetVertexManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	DepthTarget.ClearDepthStencil(1.0f, 0);
	DownDepthTarget.ClearDepthStencil(1.0f, 0);

	grlib::State::SetColorWrite(false);
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthState(true, true, grlib::ComparisonFunc_Always);
	grlib::State::SetStencilStateOff();

	for (uint32 i = 0; i < 2; ++i)
	{
		grlib::DepthStencilTarget* OutputTarget;
		grlib::Texture* InputTexture;

		if (i == 0)
		{
			OutputTarget = &DepthTarget;
			InputTexture = Params.DepthStencilTarget;
		}
		else
		{
			OutputTarget = &DownDepthTarget;
			InputTexture = Params.DownDepthTarget;
		}

		grlib::State::SetDepthStencilTargetOnly(OutputTarget, true);

		grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_DownDepth);

		Shader->SetDeclarationByName("DONW_SAMPLE_TYPE", i + 1);
		Shader->BindProgram();

		grlib::ShaderProgram* Program = Shader->GetActiveProgram();

		uint32 InputTexLocation = Program->GetTextureLocation("s0");

		ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(InputTexLocation);
		InputTexture->BindTexture(InputTexLocation);

		uint32 DownUniLocation = Program->GetUniformBlockLocation("U_DOWN");
		uint32 Count1UniLocation = Program->GetUniformBlockLocation("U_COUNT1");
		uint32 Count2UniLocation = Program->GetUniformBlockLocation("U_COUNT2");
		uint32 Count3UniLocation = Program->GetUniformBlockLocation("U_COUNT3");
		uint32 Count4UniLocation = Program->GetUniformBlockLocation("U_COUNT4");

		DownDepthUniformBlock.BindUniformBlock(DownUniLocation);
		SkyOcclusionQuery.BindUniformBlock(Count1UniLocation);
		PlaneOcclusionQuery.BindUniformBlock(Count2UniLocation);
		PlaneSideOcclusionQuery.BindUniformBlock(Count3UniLocation);
		ModelOcclusionQuery.BindUniformBlock(Count4UniLocation);

		ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3TexCoord)->BindVertexFetch();
		VertexManager.Draw(cloud::VertexType_ScreenQuad);
	}

	grlib::State::SetColorWrite(true);
	grlib::State::BarrierDepthStencilRead(&DepthTarget);
	grlib::State::BarrierDepthStencilRead(&DownDepthTarget);
}

void cloud::ReductionManager::RenderStencil()
{
	GRL_DRAW_SCOPE("Stencil");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::VertexManager& VertexManager = CloudManager.GetVertexManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::State::SetDepthStencilTargetOnly(Params.DepthStencilTarget, true);
	grlib::State::SetColorWrite(false);
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilState(true, grlib::ComparisonFunc_Always, 0, 0x20, 0x20, grlib::StencilOp_Replace, grlib::StencilOp_Keep, grlib::StencilOp_Keep);

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_DepthCheck);

	Shader->SetDeclarationByName("CLD_MDL_CALC", 4);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 Count1UniLocation = Program->GetUniformBlockLocation("U_COUNT1");
	uint32 Count2UniLocation = Program->GetUniformBlockLocation("U_COUNT2");
	uint32 Count3UniLocation = Program->GetUniformBlockLocation("U_COUNT3");
	uint32 Count4UniLocation = Program->GetUniformBlockLocation("U_COUNT4");

	SkyOcclusionQuery.BindUniformBlock(Count1UniLocation);
	PlaneOcclusionQuery.BindUniformBlock(Count2UniLocation);
	PlaneSideOcclusionQuery.BindUniformBlock(Count3UniLocation);
	ModelOcclusionQuery.BindUniformBlock(Count4UniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3TexCoord)->BindVertexFetch();
	VertexManager.Draw(cloud::VertexType_ScreenQuad);

	grlib::State::BarrierDepthStencilRead(Params.DepthStencilTarget);
	grlib::State::SetColorWrite(true);
}

void cloud::ReductionManager::RenderOcclusion(bool bInRenderPlane, bool bInRenderModel)
{
	GRL_DRAW_SCOPE("Occlusion");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::VertexManager& VertexManager = CloudManager.GetVertexManager();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ObjParams& Params = ObjManager.GetParams();

	grlib::State::SetDepthStencilTargetOnly(Params.DepthStencilTarget, true);
	grlib::State::SetColorWrite(false);
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();

	bool bPlaneQuery = false;
	bool bPlaneSideQuery = false;

	if (bInRenderPlane)
	{
		if (not Params.bPlaneSkipRender and not Params.bInsidePlane)
		{
			PlaneOcclusionQuery.Begin();

			ObjManager.GetPlaneManager().RenderOcclusion(false);

			PlaneOcclusionQuery.End();

			bPlaneQuery = true;
		}

		if (not Params.bPlaneSideSkipRender)
		{
			PlaneSideOcclusionQuery.Begin();

			ObjManager.GetPlaneManager().RenderOcclusion(true);

			PlaneSideOcclusionQuery.End();

			bPlaneSideQuery = true;
		}
	}

	if (bInRenderModel)
	{
		ModelOcclusionQuery.Begin();

		ObjManager.GetModelManager().RenderOcclusion();

		ModelOcclusionQuery.End();
	}

	SkyOcclusionQuery.Begin();

	if (bInRenderPlane and Params.bInsidePlane)
	{
		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_Always);
		grlib::State::SetViewport(grlib::Viewport(0, 0, 1, 1));

		grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_DepthCheck);

		Shader->SetDeclarationByName("CLD_MDL_CALC", 3);
		Shader->BindProgram();

		ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3TexCoord)->BindVertexFetch();
		VertexManager.Draw(cloud::VertexType_ScreenQuad);

		grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	}
	else
	{
		grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_DepthCheck);

		Shader->SetDeclarationByName("CLD_MDL_CALC", 1);
		Shader->BindProgram();

		ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3TexCoord)->BindVertexFetch();
		VertexManager.Draw(cloud::VertexType_ScreenQuad);
	}

	SkyOcclusionQuery.End();

	if (not bPlaneQuery)
	{
		PlaneOcclusionQuery.Begin();
		PlaneOcclusionQuery.End();
	}

	if (not bPlaneSideQuery)
	{
		PlaneSideOcclusionQuery.Begin();
		PlaneSideOcclusionQuery.End();
	}

	if (not bInRenderModel)
	{
		ModelOcclusionQuery.Begin();
		ModelOcclusionQuery.End();
	}

	grlib::State::SetColorWrite(true);
}

void cloud::ReductionManager::RenderUpscale(grlib::Texture* InTexture)
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::State::SetColorTargetOnly(&UpscaleTarget, true);

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Upscale);

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 ColorTexLocation = Program->GetTextureLocation("depCol");
	uint32 DownDepthTexLocation = Program->GetTextureLocation("dwnDep");
	uint32 DepthTexLocation = Program->GetTextureLocation("orgDep");

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(ColorTexLocation);
	InTexture->BindTexture(ColorTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DownDepthTexLocation);
	DownDepthTarget.BindTexture(DownDepthTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DepthTexLocation);
	Params.DownDepthTarget->BindTexture(DepthTexLocation);

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (grlib::BufferWriter Writer = UniformUtil.BeginUniformBlock())
	{
		uint16 InputWidth = InTexture->GetWidth();
		uint16 InputHeight = InTexture->GetHeight();

		Writer.Vec4(InputWidth, InputHeight, 1.0f / InputWidth, 1.0f / InputHeight);
		Writer.Vec4(Params.Far - Params.Near, Params.Far * Params.Near, Params.Far, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3TexCoord)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(cloud::VertexType_ScreenQuad);

	grlib::State::BarrierColorRead(&UpscaleTarget);
}

grlib::DepthStencilTarget* cloud::ReductionManager::GetDepthTarget()
{
	return &DepthTarget;
}

grlib::DepthStencilTarget* cloud::ReductionManager::GetDownDepthTarget()
{
	return &DownDepthTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetSkyTarget()
{
	return &SkyTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetPlaneTarget()
{
	return &PlaneTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetPlaneDepthTarget()
{
	return &PlaneDepthTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetPlaneBlurTarget()
{
	return &PlaneBlurTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetPlaneMaskTarget()
{
	return &PlaneMaskTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetModelTarget()
{
	return &ModelTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetUpscaleTarget()
{
	return &UpscaleTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetPlaneCopyTarget()
{
	return &PlaneCopyTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetPlaneDepthCopyTarget()
{
	return &PlaneDepthCopyTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetPlaneMaskCopyTarget()
{
	return &PlaneMaskCopyTarget;
}

grlib::ColorTarget* cloud::ReductionManager::GetModelCopyTarget()
{
	return &ModelCopyTarget;
}

grlib::OcclusionQuery* cloud::ReductionManager::GetSkyOcclusionQuery()
{
	return &SkyOcclusionQuery;
}

grlib::OcclusionQuery* cloud::ReductionManager::GetPlaneOcclusionQuery()
{
	return &PlaneOcclusionQuery;
}

grlib::OcclusionQuery* cloud::ReductionManager::GetPlaneSideOcclusionQuery()
{
	return &PlaneSideOcclusionQuery;
}

grlib::OcclusionQuery* cloud::ReductionManager::GetModelOcclusionQuery()
{
	return &ModelOcclusionQuery;
}
