#include "SkyManager.h"

#include "Manager.h"
#include "ObjManager.h"
#include "ReductionManager.h"
#include "ShaderManager.h"
#include "TextureManager.h"
#include "VertexManager.h"

#include "grlib/BufferWriter.h"
#include "grlib/Debug.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/Texture.h"

cloud::SkyManager::SkyManager()
{
	const cloud::ObjParams& Params = cloud::Manager::Get().GetObjManager().GetParams();

	ModelUniformBlock.Initialize(0xD0, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ModelUniformBlock.SetDebugName("Cloud sky model");

	ColorUniformBlock.Initialize(0xA0, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ColorUniformBlock.SetDebugName("Cloud sky color");

	DetailUniformBlock.Initialize(0x20, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	DetailUniformBlock.SetDebugName("Cloud sky detail");

	DetailTargetSize = Params.Sky.DetailTargetSize;
	DetailTarget.InitializeColorTarget(DetailTargetSize, DetailTargetSize, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
	DetailTarget.SetDebugName("Cloud sky detail");
}

cloud::SkyManager::~SkyManager()
{
}

void cloud::SkyManager::Update()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	const cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bSkyEnable)
	{
		return;
	}

	float Speed = Params.Speed * CloudManager.GetSpeed();
	float RotationSin;
	float RotationCos;

	mm::Math::SinCos(mm::Math::DegToRad(Params.Sky.ScrollRotation), RotationSin, RotationCos);

	mm::Vec3 ScrollRotation = mm::Vec3::Normalize(mm::Vec3(RotationCos * mm::Math::Sqrt(2.0f), 1.0f, RotationSin * mm::Math::Sqrt(2.0f)));
	mm::Vec3 ScrollSpeed = ScrollRotation * mm::Vec3(Params.Sky.SideScrollSpeed, Params.Sky.UpScrollSpeed, Params.Sky.SideScrollSpeed);

	ScrollPos += ScrollSpeed * Speed * mm::Math::Sqr(Params.Sky.Roughness);
	DetailScrollPos += Params.Sky.DetailScrollSpeed * Speed * 0.5f * 0.01f;

	if (bSkipAdjust)
	{
		CurDetailFrequency = Params.Sky.DetailFrequency;
		bSkipAdjust = false;
	}
	else if (CurDetailFrequency != Params.Sky.DetailFrequency)
	{
		float Diff = CurDetailFrequency - Params.Sky.DetailFrequency;

		DetailScrollPos.X += (Diff * 0.5f);
		DetailScrollPos.Y += (Diff * 0.5f);

		CurDetailFrequency = Params.Sky.DetailFrequency;
	}

	cloud::ClampNoise2(DetailScrollPos);
	cloud::ClampNoise2(ScrollPos);

	if (DetailTargetSize != Params.Sky.DetailTargetSize)
	{
		DetailTargetSize = Params.Sky.DetailTargetSize;
		bClearDetailTarget = true;
		DetailTarget.InitializeColorTarget(DetailTargetSize, DetailTargetSize, grlib::Format_R8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
		DetailTarget.SetDebugName("Cloud sky detail");
	}

	UpdateModelUniform();
	UpdateColorUniform();
	UpdateDetailUniform();
}

void cloud::SkyManager::Render()
{
	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ObjManager& ObjManager = CloudManager.GetObjManager();
	const cloud::ObjParams& Params = ObjManager.GetParams();

	if (not Params.bSkyEnable)
	{
		return;
	}

	if (Params.bSkySkipRender)
	{
		return;
	}

	GRL_DRAW_SCOPE("Sky");

	RenderDetail();
	RenderBuffer();
	RenderOutput();
}

void cloud::SkyManager::UpdateModelUniform()
{
	const cloud::ObjParams& Params = cloud::Manager::Get().GetObjManager().GetParams();

	grlib::BufferWriter Writer(ModelUniformBlock.GetBuffer());

	Writer.Mat44Transpose(Params.ViewRotationMatrix);
	Writer.Mat44Transpose(Params.ProjMatrix);
	Writer.Mat44Transpose(Params.ProjMatrix);
	Writer.Vec3(Params.CameraPos);
	Writer.Float(Params.Far * 0.9f);

	ModelUniformBlock.Flush();
}

void cloud::SkyManager::UpdateColorUniform()
{
	const cloud::ObjParams& Params = cloud::Manager::Get().GetObjManager().GetParams();

	grlib::BufferWriter Writer(ColorUniformBlock.GetBuffer());

	Writer.Vec4(Params.Sky.Color1.R, Params.Sky.Color1.G, Params.Sky.Color1.B, 1.0f);
	Writer.Vec4(Params.Sky.Color2.R, Params.Sky.Color2.G, Params.Sky.Color2.B, 1.0f);
	Writer.Vec4(Params.CameraPos.X, Params.CameraPos.Y, Params.CameraPos.Z, 0.0f);
	Writer.Vec4(Params.Sky.Roundness * 10.0f, Params.Sky.Roughness * 10.0f, Params.Sky.NoiseFactor, Params.Sky.NoiseThreshold);
	Writer.Vec4(0.0f, 0.0f, 0.0f, 0.0f);
	Writer.Vec4(ScrollPos.X, ScrollPos.Y, ScrollPos.Z, 0.0f);
	Writer.Vec4(0.0f, Params.Sky.Height, 0.0f, 1.0f);
	Writer.Vec4(Params.Sky.Height + Params.Sky.Curvature, Params.Sky.Height + 1.0f, 0.0f, 1.0f / mm::Math::Sqrt(((Params.Sky.Height + Params.Sky.Curvature) * (Params.Sky.Height + Params.Sky.Curvature)) - mm::Math::Sqr(Params.Sky.Height)));
	Writer.Vec4(Params.SunColor.R, Params.SunColor.G, Params.SunColor.B, 1.0f);
	Writer.Vec4(Params.SunDirection.X, Params.SunDirection.Y, Params.SunDirection.Z, 1.0f);

	ColorUniformBlock.Flush();
}

void cloud::SkyManager::UpdateDetailUniform()
{
	const cloud::ObjParams& Params = cloud::Manager::Get().GetObjManager().GetParams();

	grlib::BufferWriter Writer(DetailUniformBlock.GetBuffer());

	Writer.Vec3(DetailScrollPos);
	Writer.Float(0.0f);
	Writer.Float(Params.Sky.DetailFrequency);
	Writer.Float(Params.Sky.DetailNoiseThreshold);
	Writer.Float(Params.Sky.DetailNoiseFactor);
	Writer.Float(1.0f);

	DetailUniformBlock.Flush();
}

void cloud::SkyManager::RenderDetail()
{
	GRL_DRAW_SCOPE("Detail");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::TextureManager& TextureManager = CloudManager.GetTextureManager();

	if (bClearDetailTarget)
	{
		bClearDetailTarget = false;
		DetailTarget.ClearColor(mm::Col4::Transparent.V);
	}

	grlib::State::SetColorTargetOnly(&DetailTarget, true);

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendState(grlib::BlendFactor_SrcAlpha, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();
	grlib::State::SetColorWrite(true);

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_SkyDetail);

	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 VolumeTexLocation = Program->GetTextureLocation("t3d");
	uint32 NoiseTexLocation = Program->GetTextureLocation("texNoise");

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(VolumeTexLocation);
	TextureManager.GetVolumeTexture(1)->BindTexture(VolumeTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(NoiseTexLocation);
	TextureManager.GetNoiseTexture()->BindTexture(NoiseTexLocation);

	uint32 DetailUniLocation = Program->GetUniformBlockLocation("U_DET");

	DetailUniformBlock.BindUniformBlock(DetailUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3TexCoord)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(cloud::VertexType_ScreenQuad);

	grlib::State::BarrierColorRead(&DetailTarget);
}

void cloud::SkyManager::RenderBuffer()
{
	GRL_DRAW_SCOPE("Buffer");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::TextureManager& TextureManager = CloudManager.GetTextureManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	ReductionManager.GetSkyTarget()->ClearColor(mm::Col4::Transparent.V);

	grlib::State::SetTargets(ReductionManager.GetSkyTarget(), ReductionManager.GetDepthTarget(), true);
	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Sky);

	Shader->SetDeclarationByName("CLD_LV_NUM", Params.Sky.QualityLevel);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 VolumeTexLocation = Program->GetTextureLocation("noisetex");
	uint32 NoiseTexLocation = Program->GetTextureLocation("texNoise");
	uint32 DetailTexLocation = Program->GetTextureLocation("detail");

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(VolumeTexLocation);
	TextureManager.GetVolumeTexture(1)->BindTexture(VolumeTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_LinearRepeat)->BindSampler(NoiseTexLocation);
	TextureManager.GetNoiseTexture()->BindTexture(NoiseTexLocation);

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(DetailTexLocation);

	DetailTarget.BindTexture(DetailTexLocation);

	uint32 ColorUniLocation = Program->GetUniformBlockLocation("U_COL");
	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 FogUniLocation = Program->GetUniformBlockLocation("U_FOG");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ModelUniformBlock.BindUniformBlock(ModelUniLocation);
	ColorUniformBlock.BindUniformBlock(ColorUniLocation);
	Params.FogUniformBlock.BindUniformBlock(FogUniLocation);
	ReductionManager.GetSkyOcclusionQuery()->BindUniformBlock(CountUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(cloud::VertexType_HalfSphere);

	grlib::State::BarrierColorRead(ReductionManager.GetSkyTarget());
}

void cloud::SkyManager::RenderOutput()
{
	GRL_DRAW_SCOPE("Output");

	cloud::Manager& CloudManager = cloud::Manager::Get();
	cloud::ShaderManager& ShaderManager = CloudManager.GetShaderManager();
	cloud::ReductionManager& ReductionManager = CloudManager.GetObjManager().GetReductionManager();
	cloud::ObjParams& Params = CloudManager.GetObjManager().GetParams();

	grlib::State::SetTargets(Params.ColorTarget, Params.DepthStencilTarget, true);

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendState(grlib::BlendFactor_One, grlib::BlendFactor_OneMinusSrcAlpha, grlib::BlendOp_Add);
	grlib::State::SetDepthState(true, false, grlib::ComparisonFunc_LessEqual);
	grlib::State::SetStencilStateOff();

	grlib::Shader* Shader = ShaderManager.GetShader(cloud::ShaderType_Output);

	Shader->SetDeclarationByName("OUT_MODE", 3);
	Shader->SetDeclarationByName("EARLY_Z_ON", 2);
	Shader->BindProgram();

	grlib::ShaderProgram* Program = Shader->GetActiveProgram();

	uint32 BufferTexLocation = Program->GetTextureLocation("base");

	ShaderManager.GetSampler(cloud::SamplerType_LinearClamp)->BindSampler(BufferTexLocation);
	ReductionManager.GetSkyTarget()->BindTexture(BufferTexLocation);

	uint32 ModelUniLocation = Program->GetUniformBlockLocation("U_MDL");
	uint32 CountUniLocation = Program->GetUniformBlockLocation("U_COUNT");

	ModelUniformBlock.BindUniformBlock(ModelUniLocation);
	ReductionManager.GetSkyOcclusionQuery()->BindUniformBlock(CountUniLocation);

	ShaderManager.GetVertexFetch(cloud::VertexFetchType_Pos3)->BindVertexFetch();
	CloudManager.GetVertexManager().Draw(cloud::VertexType_HalfSphere);

	grlib::State::BarrierColorRead(Params.ColorTarget);
}
