#include "DrPixelPostObjPersist.h"

#include "DrAPCache.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"

#include "grlib/ColorTarget.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

ml::DrPixelPostObjPersist::DrPixelPostObjPersist(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
}

ml::DrPixelPostObjPersist::~DrPixelPostObjPersist()
{
}

void ml::DrPixelPostObjPersist::InitializeTargets(ml::DrViewResizeState InState)
{
	const ml::DrRenderView& RenderView = DrawManager->GetView();

	if (InState != ml::DrViewResizeState_Odd)
	{
		CaptureTarget.InitializeColorTarget(RenderView.OutputWidth, RenderView.OutputHeight, RenderView.bHDR ? grlib::Format_RGBA16F : grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		CaptureTarget.SetDebugName("Persist capture");
	}
}

void ml::DrPixelPostObjPersist::Render()
{
	if (not Flags.Test(ml::DrPixelPostObjPersistFlag_Render))
	{
		return;
	}

	GRL_DRAW_SCOPE("Persist image");

	grlib::State::SetCullModeOff();
	grlib::State::SetBlendStateOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilStateOff();

	if (Flags.Test(ml::DrPixelPostObjPersistFlag_Capture))
	{
		RenderCapture();

		Flags.Clear(ml::DrPixelPostObjPersistFlag_Capture);
	}

	RenderPresent();
}

void ml::DrPixelPostObjPersist::RenderCapture()
{
	GRL_DRAW_SCOPE("Capture");

	grlib::State::BarrierColorRead(grlib::State::GetMainColorTarget());
	grlib::State::SetColorTargetOnly(&CaptureTarget, true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelScl);

	Shader.SetDeclarationByName("PIXL_TYPE", 1);
	Shader.SetDeclarationByName("MRT_NUM", 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(grlib::State::GetMainColorTarget(), InputTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();
}

void ml::DrPixelPostObjPersist::RenderPresent()
{
	GRL_DRAW_SCOPE("Present");

	grlib::State::BarrierColorRead(&CaptureTarget);
	grlib::State::SetColorTargetOnly(grlib::State::GetMainColorTarget(), true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrShdDataShader& Shader = ShaderDataManager.GetSelectShader(ml::DrShdDataSelectType_pixelScl);

	Shader.SetDeclarationByName("PIXL_TYPE", 1);
	Shader.SetDeclarationByName("MRT_NUM", 1);
	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();
	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		UniformUtil.SetValueVec4("gScal", 1.0f, 1.0f, 0.0f, 0.0f);

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(&CaptureTarget, InputTexLocation);

	ShaderDataManager.BindScreenTriangleTex();
	ShaderDataManager.DrawScreenTriangle();
}

void ml::DrPixelPostObjPersist::SetEnable(bool bInEnable)
{
	Flags.Set(ml::DrPixelPostObjPersistFlag_Capture, bInEnable);
	Flags.Set(ml::DrPixelPostObjPersistFlag_Render, bInEnable);
}
