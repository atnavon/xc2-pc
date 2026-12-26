#include "ObjTopMask.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "TextureData.h"
#include "TextureManager.h"

#include "grlib/BufferWriter.h"

layer::ObjTopMask::ObjTopMask(const void* InBinData)
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Mask %p", this);
#endif
	Type = layer::Type_Mask;
	ObjFlags.Set(layer::ObjFlag_Disp);
	BinDefData = mm::Cast<layer::bin::Def>(InBinData);

	Initialize();
}

layer::ObjTopMask::~ObjTopMask()
{
	MaskUniformBlock.Finalize();

	mm::Release(TextureData);
}

void layer::ObjTopMask::InitResources()
{
	if (TextureData)
	{
		TextureData->InitResources();
	}
}

void layer::ObjTopMask::UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor)
{
	View = InView;

	layer::ObjUtil::ResetClip(ClipRect);
	layer::ObjUtil::CalcClip(ClipRect, InMatrix, RenderParams);

	if (not IsRender())
	{
		return;
	}

	const layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();
	mm::Vec2 RenderScreenSize = RenderManager.GetRenderScreenSize();
	float RenderScale = RenderManager.GetRenderScale();

	float Left = (ClipRect.Left * RenderScreenSize.X) / RenderScale;
	float Bottom = (ClipRect.Bottom * RenderScreenSize.Y) / RenderScale;
	float Right = ((ClipRect.Right * RenderScreenSize.X) / RenderScale);
	float Top = ((ClipRect.Top * RenderScreenSize.Y) / RenderScale);

	ViewportRect.X = Left;
	ViewportRect.Y = Bottom;
	ViewportRect.Width = Right - Left;
	ViewportRect.Height = Top - Bottom;

	grlib::BufferWriter Writer(MaskUniformBlock.GetBuffer());

	float OffsetX = (ViewportRect.X * RenderScale) / RenderScreenSize.X;
	float OffsetY = (ViewportRect.Y * RenderScale) / RenderScreenSize.Y;
	float ScaleX = 1.0f / ((ViewportRect.Width * RenderScale) / RenderScreenSize.X);
	float ScaleY = 1.0f / ((ViewportRect.Height * RenderScale) / RenderScreenSize.Y);

	Writer.Vec4(ScaleX, ScaleY, (ScaleX - 1.0f) - ((OffsetX * 2.0f) * ScaleX), -((ScaleY - 1.0f) - ((OffsetY * 2.0f) * ScaleY)));

	if (IconCount)
	{
		const layer::bin::DefIconData* BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinDefData, BinDefData->IconDataOffset);
		const layer::bin::DefIcon* BinIcon = mm::Mem::Offset<layer::bin::DefIcon>(BinIconData, BinIconData->IconsOffset, IconIndex);

		Writer.Vec4(BinIcon->UVSize.x, BinIcon->UVSize.y, BinIcon->UVPos.x, BinIcon->UVPos.y);
	}
	else
	{
		Writer.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	}

	Writer.Vec4(InColor.Mul.R, InColor.Mul.G, InColor.Mul.B, InColor.Mul.A);

	layer::Matrix InvMatrix = layer::ObjUtil::InvertMatrix(layer::ObjUtil::CombineMatrix(InMatrix, RenderManager.GetScreenSpaceMatrix()));

	Writer.Vec4(InvMatrix.S.X, InvMatrix.U.X, 0.0f, InvMatrix.O.X);
	Writer.Vec4(InvMatrix.S.Y, InvMatrix.U.Y, 0.0f, InvMatrix.O.Y);

	MaskUniformBlock.Flush();
}

void layer::ObjTopMask::Initialize()
{
	if (BinDefData->TextureDataOffset)
	{
		const layer::bin::TextureData* BinTextureData = mm::Mem::Offset<layer::bin::TextureData>(BinDefData, BinDefData->TextureDataOffset);

		TextureData = layer::Manager::Get().GetRenderManager().GetTextureManager().CreateTextureData(BinTextureData);
	}

	if (BinDefData->Flags & layer::bin::DefFlag_Icon)
	{
		const layer::bin::DefIconData* BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinDefData, BinDefData->IconDataOffset);

		IconCount = BinIconData->IconCount;
	}
	else
	{
		IconCount = 0;
	}

	MaskUniformBlock.Initialize(80, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	MaskUniformBlock.SetDebugName("Layer mask obj params");

	const layer::bin::DefInfoData* BinInfoData = mm::Mem::Offset<layer::bin::DefInfoData>(BinDefData, BinDefData->InfoDataOffset);

	RenderParams.PixelPos.X = 0;
	RenderParams.PixelPos.Y = 0;
	RenderParams.PixelSize.X = BinInfoData->PixelWidth;
	RenderParams.PixelSize.Y = BinInfoData->PixelHeight;
}

void layer::ObjTopMask::SetIconIndex(uint16 InIndex)
{
	IconIndex = InIndex;
}

uint16 layer::ObjTopMask::GetIconIndex() const
{
	return IconIndex;
}

uint16 layer::ObjTopMask::GetIconCount() const
{
	return IconCount;
}

grlib::Buffer2* layer::ObjTopMask::GetUniformBlock()
{
	return &MaskUniformBlock;
}

grlib::Texture* layer::ObjTopMask::GetTexture() const
{
	return TextureData->GetTexture(0);
}

const mm::Recti16& layer::ObjTopMask::GetViewportRect() const
{
	return ViewportRect;
}
