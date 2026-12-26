#include "ObjTopFont.h"

#include "FontFamily.h"
#include "FontIconSet.h"
#include "FontPlotter.h"
#include "Manager.h"
#include "ObjManager.h"
#include "ObjTopMask.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "SortManager.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferWriter.h"
#include "grlib/Debug.h"

layer::ObjTopFont::ObjTopFont()
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Font %p", this);
#endif
	Type = layer::Type_Font;
	ObjFlags.Set(layer::ObjFlag_Disp);
}

layer::ObjTopFont::~ObjTopFont()
{
}

void layer::ObjTopFont::Render()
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

	RenderManager.BindVertexBuffer(layer::VertexType_Pos_TexCoord);

	if (DrawData->GlyphCount)
	{
		bool bBorder = BorderWeight > 1.0f;

		if (bBorder)
		{
			RenderManager.SetIconType(5);
			RenderManager.SetShaderType(layer::ShaderType_Font);
			RenderManager.BindShader(DrawData->ParamsUniformBlock);
			RenderManager.BindInstanceBuffer(DrawData->InstanceBuffer, 0, DrawData->InstanceDataStride);
			RenderManager.BindTexture(0, DrawData->FontFamily->GetTexture(), SamplerType);
			RenderManager.DrawQuadInstanced(DrawData->GlyphCount);
		}

		if (bBorder)
		{
			RenderManager.SetIconType(ColorMap ? 4 : 3);
		}
		else
		{
			RenderManager.SetIconType(ColorMap ? 2 : 1);
		}

		RenderManager.SetShaderType(layer::ShaderType_Font);
		RenderManager.BindShader(DrawData->ParamsUniformBlock);
		RenderManager.BindInstanceBuffer(DrawData->InstanceBuffer, 0, DrawData->InstanceDataStride);
		RenderManager.BindTexture(0, DrawData->FontFamily->GetTexture(), SamplerType);

		if (ColorMap)
		{
			RenderManager.BindTexture(1, ColorMap->GetTexture(), SamplerType);
		}

		RenderManager.DrawQuadInstanced(DrawData->GlyphCount);
	}

	if (DrawData->IconCount)
	{
		RenderManager.SetIconType(6);
		RenderManager.SetShaderType(layer::ShaderType_Font);
		RenderManager.BindShader(DrawData->ParamsUniformBlock);
		RenderManager.BindInstanceBuffer(DrawData->InstanceBuffer, DrawData->IconInstanceDataOffset, DrawData->InstanceDataStride);
		RenderManager.BindTexture(0, IconSet->GetTexture(), SamplerType);
		RenderManager.DrawQuadInstanced(DrawData->IconCount);
	}
}

void layer::ObjTopFont::UpdateSetup()
{
	FreeDrawData(PendingDeleteDrawData);

	if (PendingAddDrawData_Dbl[layer::DblNow])
	{
		PendingDeleteDrawData = DrawData;
		DrawData = PendingAddDrawData_Dbl[layer::DblNow];
		PendingAddDrawData_Dbl[layer::DblNow] = nullptr;
	}

	if (FontUpdateFlags_Dbl[layer::DblNow].Test(layer::FontUpdateFlag_BorderWeight))
	{
		BorderWeight = PendingBorderWeight_Dbl[layer::DblNow];
	}

	if (FontUpdateFlags_Dbl[layer::DblNow].Test(layer::FontUpdateFlag_SlopeRotation))
	{
		SlopeRotation = PendingSlopeRotation_Dbl[layer::DblNow];
	}

	FontUpdateFlags_Dbl[layer::DblNow].Clear();
}

void layer::ObjTopFont::UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor)
{
	View = InView;

	layer::ObjUtil::ResetClip(ClipRect);
	layer::ObjUtil::CalcClip(ClipRect, InMatrix, RenderParams);

	if (not IsRender())
	{
		return;
	}

	if (not DrawData)
	{
		return;
	}

	grlib::BufferWriter Writer(DrawData->ParamsUniformBlock->GetBuffer());

	layer::ObjUtil::UpdateUniformBlockMatrix(Writer, InMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));
	layer::ObjUtil::UpdateUniformBlockColor(Writer, InColor);

	Writer.Vec4(-0.1f, 0.1f, BorderWeight, 0.0f);
	Writer.Vec4(1.0f, mm::Math::Tan(-SlopeRotation), 0.0f, 0.0f);
	Writer.Vec4(0.0f, 1.0f, 0.0f, 0.0f);

	if (ColorMap)
	{
		mm::Vec2 UVPos = ColorMap->GetUVPos(ColorMapIndex);
		mm::Vec2 UVSize = ColorMap->GetUVSize(ColorMapIndex);

		Writer.Vec4(UVSize.X, UVSize.Y, UVPos.X, UVPos.Y);
	}

	DrawData->ParamsUniformBlock->Flush();
}

void layer::ObjTopFont::AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D)
{
	if (not IsRender())
	{
		return;
	}

	if (not DrawData)
	{
		return;
	}

	if (bInAllow3D and ObjFlags.Test(layer::ObjFlag_Space3D))
	{
		layer::Manager::Get().GetObjManager().GetSortManager().AddObj3D(DrawData->SortObj, ViewDistance);
	}
	else if (not IsClip())
	{
		InSortManager.AddObj2D(DrawData->SortObj, Priority);
	}
}
