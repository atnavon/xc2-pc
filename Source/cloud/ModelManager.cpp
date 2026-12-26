#include "ModelManager.h"

#include "Manager.h"
#include "Model.h"
#include "ObjManager.h"
#include "ReductionManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "VertexManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/Debug.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"

cloud::ModelManager::ModelManager()
{
	ModelUniformBlock.Initialize(0xA0, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ModelUniformBlock.SetDebugName("Cloud model pos");

	ColorUniformBlock.Initialize(0x60, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ColorUniformBlock.SetDebugName("Cloud model color");
}

cloud::ModelManager::~ModelManager()
{
}

void cloud::ModelManager::Update()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	cloud::ObjParams& Params = ObjManager.GetParams();

	float Speed = Params.Speed * CloudManager.GetSpeed();
	mm::Vec3 ScrollSpeed = mm::Vec3::Unit * mm::Vec3(Params.Model.SideScrollSpeed, Params.Model.UpScrollSpeed, Params.Model.SideScrollSpeed) * Speed * 0.1f;

	bool bAnyDisp = false;

	for (cloud::Model* Model : Models)
	{
		if (not Model->IsDisp())
		{
			continue;
		}

		Model->Update(ScrollSpeed);
		bAnyDisp = true;
	}

	if (bAnyDisp)
	{
		Params.bModelSkipRender = false;

		UpdateModelUniform();
		UpdateColorUniform();
	}
}

void cloud::ModelManager::RenderFirst()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	const cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bModelEnable)
	{
		return;
	}

	if (Params.bModelSkipRender)
	{
		return;
	}

	if (Models.IsEmpty())
	{
		return;
	}

	GRL_DRAW_SCOPE("Model first");

	ObjManager.GetReductionManager().GetModelTarget()->ClearColor(mm::Col4::Transparent.V);

	RenderBuffer();
	RenderUpscale();
}

void cloud::ModelManager::RenderLast()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	const cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bModelEnable)
	{
		return;
	}

	if (Params.bModelSkipRender)
	{
		return;
	}

	if (Models.IsEmpty())
	{
		return;
	}

	GRL_DRAW_SCOPE("Model last");

	RenderOutput();
}

void cloud::ModelManager::UpdateModelUniform()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	const cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::BufferWriter Writer(ModelUniformBlock.GetBuffer());

	Writer.Mat44Transpose(Params.ViewMatrix);
	Writer.Mat44Transpose(mm::Mat44::Mul(Params.ViewMatrix, Params.ProjMatrix));
	Writer.Vec4(Params.Far - Params.Near, Params.Far * Params.Near, Params.Far, 0.0f);

	grlib::ColorTarget* UpscaleTarget = CloudManager.GetObjManager().GetReductionManager().GetUpscaleTarget();
	uint16 UpscaleWidth = UpscaleTarget->GetWidth();
	uint16 UpscaleHeight = UpscaleTarget->GetHeight();

	Writer.Vec4(UpscaleWidth, UpscaleHeight, 1.0f / UpscaleWidth, 1.0f / UpscaleHeight);

	ModelUniformBlock.Flush();
}

void cloud::ModelManager::UpdateColorUniform()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	const cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::BufferWriter Writer(ColorUniformBlock.GetBuffer());

	Writer.Vec4(Params.Model.Color1.R, Params.Model.Color1.G, Params.Model.Color1.B, 1.0f);
	Writer.Vec4(Params.Model.Color2.R, Params.Model.Color2.G, Params.Model.Color2.B, 1.00);
	Writer.Vec4(Params.CameraPos.X, Params.CameraPos.Y, Params.CameraPos.Z, 0.0f);
	Writer.Vec4(Params.AmbientColor.R, Params.AmbientColor.G, Params.AmbientColor.B, 0.0f);
	Writer.Vec4(Params.SunColor.R, Params.SunColor.G, Params.SunColor.B, 0.0f);
	Writer.Vec4(Params.SunDirection.X, Params.SunDirection.Y, Params.SunDirection.Z, 0.0f);

	ColorUniformBlock.Flush();
}

void cloud::ModelManager::AddModel(cloud::Model* InModel)
{
	Models.Add(InModel);
}

void cloud::ModelManager::RemoveModel(cloud::Model* InModel)
{
	Models.Remove(InModel);
}

void cloud::ModelManager::RenderOcclusion()
{
	GRL_DRAW_SCOPE("Model occlusion");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();

	grlib::State::SetCullMode(grlib::CullMode_Back);

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_DepthCheck);

	Shader->SetDeclarationByName("CLD_MDL_CALC", 5);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");

	ModelUniformBlock.BindUniformBlock(ModelUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();

	for (cloud::Model* Model : Models)
	{
		if (not Model->IsDisp())
		{
			continue;
		}

		Model->Render();
	}

	grlib::State::SetCullModeOff();
}

void cloud::ModelManager::RenderBuffer()
{
	GRL_DRAW_SCOPE("Buffer");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::TextureManager& TextureManager = CloudManager.GetTextureManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::State::SetTargets(ReductionManager.GetModelTarget(), ReductionManager.GetDownDepthTarget(), true);
	grlib::State::SetCullMode(grlib::CullMode_Back);
	grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();

	bool bRenderPlane = Params.bPlaneEnable and not Params.bPlaneSkipRender;

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Sphere);

	Shader->SetDeclarationByName("PLAN_MODE", bRenderPlane ? 2 : 1);

	uint32 RenderModeDeclIndex = Shader->GetDeclarationIndex("RENDER_MODE");
	uint32 NoiseModeDeclIndex = Shader->GetDeclarationIndex("NOISE_MODE");

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 VolumeTexLocation = Program->GetTextureLocation("t3d");
	uint32 NoiseTexLocation = Program->GetTextureLocation("texNoise");
	uint32 DepthTexLocation = Program->GetTextureLocation("defDep");

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(VolumeTexLocation);
	TextureManager.GetVolumeTexture(0)->BindTexture(VolumeTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(NoiseTexLocation);
	TextureManager.GetNoiseTexture()->BindTexture(NoiseTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DepthTexLocation);
	ReductionManager.GetDownDepthTarget()->BindTexture(DepthTexLocation);

	if (bRenderPlane)
	{
		uint32 PlaneDepthTexLocation = Program->GetTextureLocation("planeDepth");

		ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(PlaneDepthTexLocation);
		ReductionManager.GetPlaneDepthTarget()->BindTexture(PlaneDepthTexLocation);
	}

	uint32 ColorUniLocation = Program->GetUniformBlockLocation("U_COL");
	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 FogUniLocation = Program->GetUniformBlockLocation("U_FOG");
	uint32 PosUniLocation = Program->GetUniformBlockLocation("U_POS");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ColorUniformBlock.BindUniformBlock(ColorUniLocation);
	ModelUniformBlock.BindUniformBlock(PosUniLocation);
	Params.FogUniformBlock.BindUniformBlock(FogUniLocation);
	ReductionManager.GetModelOcclusionQuery()->BindUniformBlock(CountUniLocation);

	uint8 CurRenderMode = NO_INDEX;
	uint8 CurNoiseMode = NO_INDEX;

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();

	for (cloud::Model* Model : Models)
	{
		if (not Model->IsDisp())
		{
			continue;
		}

		if (Model->GetRenderMode() != CurRenderMode or Model->GetNoiseMode() != CurNoiseMode)
		{
			CurRenderMode = Model->GetRenderMode();
			CurNoiseMode = Model->GetNoiseMode();

			Shader->SetDeclaration(RenderModeDeclIndex, CurRenderMode);
			Shader->SetDeclaration(NoiseModeDeclIndex, CurNoiseMode);
			Shader->BindProgram();
		}

		Model->GetUniformBlock()->BindUniformBlock(ModelUniLocation);
		Model->Render();
	}

	grlib::State::BarrierColorRead(ReductionManager.GetModelTarget());
}

void cloud::ModelManager::RenderUpscale()
{
	GRL_DRAW_SCOPE("Upscale");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();

	grlib::State::CopyColorTarget(ReductionManager.GetPlaneTarget(), ReductionManager.GetPlaneCopyTarget());
	grlib::State::CopyColorTarget(ReductionManager.GetModelTarget(), ReductionManager.GetModelCopyTarget());

	grlib::ColorTarget* ColorTargets[] =
	{
		ReductionManager.GetPlaneTarget(),
		ReductionManager.GetModelTarget(),
	};

	grlib::State::SetTargets(ColorTargets, mm::CountOf(ColorTargets), nullptr, true);
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_DownDepth);

	Shader->SetDeclarationByName("DONW_SAMPLE_TYPE", 3);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 PlaneBufferTexLocation = Program->GetTextureLocation("s0");
	uint32 ModelBufferTexLocation = Program->GetTextureLocation("s1");
	uint32 DepthTexLocation = Program->GetTextureLocation("ztex");
	uint32 PlaneDepthTexLocation = Program->GetTextureLocation("chkd");

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(PlaneBufferTexLocation);
	ReductionManager.GetPlaneCopyTarget()->BindTexture(PlaneBufferTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(ModelBufferTexLocation);
	ReductionManager.GetModelCopyTarget()->BindTexture(ModelBufferTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DepthTexLocation);
	ReductionManager.GetDownDepthTarget()->BindTexture(DepthTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(PlaneDepthTexLocation);
	ReductionManager.GetPlaneDepthTarget()->BindTexture(PlaneDepthTexLocation);

	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT1");

	ReductionManager.GetModelOcclusionQuery()->BindUniformBlock(CountUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3TexCoord)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(cloud::VertexType_ScreenQuad);

	grlib::State::BarrierColorRead(ColorTargets, mm::CountOf(ColorTargets));

	ReductionManager.RenderUpscale(ReductionManager.GetModelTarget());
}

void cloud::ModelManager::RenderOutput()
{
	GRL_DRAW_SCOPE("Output");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::State::SetTargets(Params.ColorTarget, Params.DepthStencilTarget, true);
	grlib::State::SetCullMode(grlib::CullMode_Back);
	grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilState(true, grlib::ComparisonFunc_NotEqual, 0x20, 0x20, 0x20, grlib::StencilOp_Replace, grlib::StencilOp_Keep, grlib::StencilOp_Keep);

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Output);

	Shader->SetDeclarationByName("OUT_MODE", 1);
	Shader->SetDeclarationByName("EARLY_Z_ON", 2);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 ModelBufferTexLocation = Program->GetTextureLocation("base");
	uint32 DownDepthTexLocation = Program->GetTextureLocation("dwnDep");
	uint32 DepthTexLocation = Program->GetTextureLocation("orgDep");

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(ModelBufferTexLocation);

	if (Params.bInsidePlane)
	{
		ReductionManager.GetModelTarget()->BindTexture(ModelBufferTexLocation);
	}
	else
	{
		ReductionManager.GetUpscaleTarget()->BindTexture(ModelBufferTexLocation);
	}

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DownDepthTexLocation);
	Params.DownDepthTarget->BindTexture(DownDepthTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_PointRepeat)->BindSampler(DepthTexLocation);
	Params.DepthStencilTarget->BindTexture(DepthTexLocation);

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ModelUniformBlock.BindUniformBlock(ModelUniLocation);
	ReductionManager.GetModelOcclusionQuery()->BindUniformBlock(CountUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();

	for (cloud::Model* Model : Models)
	{
		if (not Model->IsDisp())
		{
			continue;
		}

		Model->Render();
	}

	grlib::State::BarrierColorRead(Params.ColorTarget);
}
