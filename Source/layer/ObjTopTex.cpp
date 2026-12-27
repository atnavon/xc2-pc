#include "ObjTopTex.h"

#include "Manager.h"
#include "ObjManager.h"
#include "ObjTopMask.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "SortManager.h"

#include "grlib/Debug.h"
#include "grlib/Texture.h"

layer::ObjTopTex::ObjTopTex(grlib::Texture* InTexture)
	: SortObj(this)
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Tex %p", this);
#endif
	Type = layer::Type_Tex;
	ObjFlags.Set(layer::ObjFlag_Disp);
	Texture = InTexture;

	Initialize();
}

layer::ObjTopTex::~ObjTopTex()
{
}

void layer::ObjTopTex::Render()
{
#if MM_DEBUG
	GRL_DRAW_SCOPE(DebugName);
#endif

	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	if (MaskObj and MaskObj->IsRender())
	{
		if (MaskObj->IsClip())
		{
			return;
		}

		RenderManager.SetMaskObj(MaskObj);
	}
	else
	{
		if (View)
		{
			RenderManager.SetMaskView(View);
		}
		else
		{
			RenderManager.SetMaskOff();
		}
	}

	RenderManager.SetBlendType(layer::ObjUtil::GetBlendType(BlendMode, false));

	if (ObjFlags.Test(layer::ObjFlag_Space3D))
	{
		if (ObjFlags.Test(layer::ObjFlag_WorldSpace))
		{
			RenderManager.SetSpaceWorld3D(WorldSpaceUniformBlock);
		}
		else
		{
			RenderManager.SetSpaceScreen3D();
		}
	}
	else
	{
		RenderManager.SetSpaceScreen2D();
	}

	RenderManager.SetGaugeEnabled(false);
	RenderManager.SetParamType(1);
	RenderManager.SetSecondTexture(SecondTextureParams);
	RenderManager.SetShaderType(Texture->GetFormat() == grlib::Format_RGBA16F ? layer::ShaderType_TexHDR : layer::ShaderType_Tex);
	RenderManager.BindShader(&ParamsUniformBlock);
	RenderManager.BindVertexBuffer(layer::VertexType_Pos_Color_TexCoord);
	RenderManager.BindTexture(0, Texture, SamplerType);
	RenderManager.DrawQuad();
}

void layer::ObjTopTex::UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor)
{
	View = InView;

	layer::ObjUtil::ResetClip(ClipRect);
	layer::ObjUtil::CalcClip(ClipRect, InMatrix, RenderParams);

	if (not IsRender())
	{
		return;
	}

	UpdateParamsUniformBlock(&ParamsUniformBlock, InMatrix, InColor, nullptr);
}

void layer::ObjTopTex::AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D)
{
	if (not IsRender())
	{
		return;
	}

	if (bInAllow3D and ObjFlags.Test(layer::ObjFlag_Space3D))
	{
		layer::Manager::Get().GetObjManager().GetSortManager().AddObj3D(&SortObj, ViewDistance);
	}
	else if (not IsClip())
	{
		InSortManager.AddObj2D(&SortObj, Priority);
	}
}

void layer::ObjTopTex::Initialize()
{
	ParamsUniformBlock.Initialize(128, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	ParamsUniformBlock.SetDebugName("Layer tex obj params");

	if (Texture->IsInitialized())
	{
		float RenderScale = layer::Manager::Get().GetRenderScale();

		RenderParams.PixelSize.X = mm::Math::Trunc(Texture->GetWidth() / RenderScale);
		RenderParams.PixelSize.Y = mm::Math::Trunc(Texture->GetHeight() / RenderScale);
	}
	else
	{
		RenderParams.PixelSize = mm::Vec2i16(64);
	}
}
