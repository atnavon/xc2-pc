#include "ObjMesh.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "ObjUtil.h"
#include "RenderManager.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferWriter.h"
#include "grlib/InstanceBuffer1.h"

#include "mm/Function.h"

layer::ObjMesh::ObjMesh()
{
}

layer::ObjMesh::~ObjMesh()
{
}

void layer::ObjMesh::UpdateUniformWin(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	const layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));

	const layer::bin::DefWindowPart* BinWindowParts = mm::Mem::Offset<layer::bin::DefWindowPart>(DefWork->BinDrawData, InUpdateParams.BinMesh->WindowPartsOffset);

	float WidthScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.S)) * RenderManager.GetPixelSize();
	float HeightScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.U)) * RenderManager.GetPixelSize();
	float ScreenScale = 1.0f / (RenderManager.GetScreenSpaceScale().X * 0.5f * MeshMatrix.ScreenScale);
	float WindowWidth = (ClipRect.Right - ClipRect.Left) * RenderManager.GetRenderScreenSize().X * ScreenScale;
	float WindowHeight = (ClipRect.Top - ClipRect.Bottom) * RenderManager.GetRenderScreenSize().Y * ScreenScale;
	float FramePartWidth = BinWindowParts[0].Width;
	float FramePartHeight = BinWindowParts[0].Height;
	float CenterPartWidth = WindowWidth - (FramePartWidth * 2.0f);
	float CenterPartHeight = WindowHeight - (FramePartHeight * 2.0f);
	float FrameWidth = FramePartWidth + mm::Math::Min(CenterPartWidth * 0.5f, 0.0f);
	float FrameHeight = FramePartHeight + mm::Math::Min(CenterPartHeight * 0.5f, 0.0f);
	float CenterHeight = mm::Math::Max(CenterPartHeight, 0.0f);
	float CenterWidth = mm::Math::Max(CenterPartWidth, 0.0f);

	mm::Vec4 Scale = mm::Vec4(WidthScale, HeightScale, WidthScale, HeightScale);

	InWriter.Vec4(mm::Vec4(FrameWidth, FrameHeight, 0.0f, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(FrameWidth, CenterHeight, 0.0f, FrameHeight) * Scale);
	InWriter.Vec4(mm::Vec4(FrameWidth, FrameHeight, 0.0f, FrameHeight + CenterHeight) * Scale);
	InWriter.Vec4(mm::Vec4(CenterWidth, FrameHeight, FrameWidth, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(CenterWidth, FrameHeight, FrameWidth, FrameHeight + CenterHeight) * Scale);
	InWriter.Vec4(mm::Vec4(FrameWidth, FrameHeight, FrameWidth + CenterWidth, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(FrameWidth, CenterHeight, FrameWidth + CenterWidth, FrameHeight) * Scale);
	InWriter.Vec4(mm::Vec4(FrameWidth, FrameHeight, FrameWidth + CenterWidth, FrameHeight + CenterHeight) * Scale);
	InWriter.Vec4(mm::Vec4(CenterWidth, CenterHeight, FrameWidth, FrameHeight) * Scale);

	float CenterUVWidthScale = CenterWidth / BinWindowParts[1].Width;
	float CenterUVHeightScale = CenterHeight / BinWindowParts[1].Height;

	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(CenterUVWidthScale, CenterUVHeightScale, 0.0f, 0.0f);
}

void layer::ObjMesh::UpdateUniformWinHor(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams, bool bInStretch)
{
	const layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));

	const layer::bin::DefWindowPart* BinWindowParts = mm::Mem::Offset<layer::bin::DefWindowPart>(DefWork->BinDrawData, InUpdateParams.BinMesh->WindowPartsOffset);

	float WidthScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.S)) * RenderManager.GetPixelSize();
	float HeightScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.U)) * RenderManager.GetPixelSize();
	float ScreenScale = 1.0f / (RenderManager.GetScreenSpaceScale().X * 0.5f * MeshMatrix.ScreenScale);
	float WindowWidth = (ClipRect.Right - ClipRect.Left) * RenderManager.GetRenderScreenSize().X * ScreenScale;
	float WindowHeight = (ClipRect.Top - ClipRect.Bottom) * RenderManager.GetRenderScreenSize().Y * ScreenScale;
	float PartScale = WindowHeight / BinWindowParts[0].Height;
	float LeftPartWidth = BinWindowParts[0].Width * PartScale;
	float RightPartWidth = BinWindowParts[1].Width * PartScale;
	float CenterPartWidth = WindowWidth - (LeftPartWidth + RightPartWidth);
	float Height = mm::Math::Max(WindowHeight, 0.0f);
	float LeftWidth = LeftPartWidth + mm::Math::Min(CenterPartWidth * 0.5f, 0.0f);
	float RightWidth = RightPartWidth;
	float CenterWidth = mm::Math::Max(CenterPartWidth, 0.0f);

	mm::Vec4 Scale = mm::Vec4(WidthScale, HeightScale, WidthScale, HeightScale);

	InWriter.Vec4(mm::Vec4(LeftWidth, Height, 0.0f, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(RightWidth, Height, LeftWidth + CenterWidth, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(CenterWidth, Height, LeftWidth, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);

	float CenterUVWidthScale = 1.0f;

	if (not bInStretch)
	{
		CenterUVWidthScale = CenterWidth / BinWindowParts[2].Width;
	}

	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(CenterUVWidthScale, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
}

void layer::ObjMesh::UpdateUniformWinVert(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams, bool bInStretch)
{
	const layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));

	const layer::bin::DefWindowPart* BinWindowParts = mm::Mem::Offset<layer::bin::DefWindowPart>(DefWork->BinDrawData, InUpdateParams.BinMesh->WindowPartsOffset);

	float WidthScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.S)) * RenderManager.GetPixelSize();
	float HeightScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.U)) * RenderManager.GetPixelSize();
	float ScreenScale = 1.0f / (RenderManager.GetScreenSpaceScale().X * 0.5f * MeshMatrix.ScreenScale);
	float WindowWidth = (ClipRect.Right - ClipRect.Left) * RenderManager.GetRenderScreenSize().X * ScreenScale;
	float WindowHeight = (ClipRect.Top - ClipRect.Bottom) * RenderManager.GetRenderScreenSize().Y * ScreenScale;
	float PartScale = WindowWidth / BinWindowParts[0].Width;
	float TopPartHeight = BinWindowParts[0].Height * PartScale;
	float BottomPartHeight = BinWindowParts[1].Height * PartScale;
	float CenterPartHeight = WindowHeight - (TopPartHeight + BottomPartHeight);
	float Width = mm::Math::Max(WindowWidth, 0.0f);
	float TopHeight = TopPartHeight + mm::Math::Min(CenterPartHeight * 0.5f, 0.0f);
	float BottomHeight = BottomPartHeight;
	float CenterHeight = mm::Math::Max(CenterPartHeight, 0.0f);

	mm::Vec4 Scale = mm::Vec4(WidthScale, HeightScale, WidthScale, HeightScale);

	InWriter.Vec4(mm::Vec4(Width, TopHeight, 0.0f, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(Width, BottomHeight, 0.0f, CenterHeight + TopHeight) * Scale);
	InWriter.Vec4(mm::Vec4(Width, CenterHeight, 0.0f, TopHeight) * Scale);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);

	float CenterUVHeightScale = 1.0f;

	if (not bInStretch)
	{
		CenterUVHeightScale = CenterHeight / BinWindowParts[2].Height;
	}

	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, CenterUVHeightScale, 0.0f, 0.0f);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
	InWriter.Vec4(mm::Vec4::Zero);
}

void layer::ObjMesh::UpdateUniformWinFrame(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams, bool bInStretch)
{
	const layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));

	const layer::bin::DefWindowPart* BinWindowParts = mm::Mem::Offset<layer::bin::DefWindowPart>(DefWork->BinDrawData, InUpdateParams.BinMesh->WindowPartsOffset);

	float WidthScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.S)) * RenderManager.GetPixelSize();
	float HeightScale = (MeshMatrix.ScreenScale / mm::Vec2::Length(MeshMatrix.U)) * RenderManager.GetPixelSize();
	float ScreenScale = 1.0f / (RenderManager.GetScreenSpaceScale().X * 0.5f * MeshMatrix.ScreenScale);
	float WindowWidth = (ClipRect.Right - ClipRect.Left) * RenderManager.GetRenderScreenSize().X * ScreenScale;
	float WindowHeight = (ClipRect.Top - ClipRect.Bottom) * RenderManager.GetRenderScreenSize().Y * ScreenScale;
	float Width = RenderParams.PixelSize.X;
	float Height = RenderParams.PixelSize.Y;

	if (Width <= WindowWidth)
	{
		Width = WindowWidth;
	}
	else
	{
		WidthScale *= WindowWidth / Width;
	}

	if (Height <= WindowHeight)
	{
		Height = WindowHeight;
	}
	else
	{
		HeightScale *= WindowHeight / Height;
	}

	float LeftTopWidth = BinWindowParts[0].Width;
	float LeftTopHeight = BinWindowParts[0].Height;
	float LeftCenterWidth = BinWindowParts[1].Width;
	float LeftBottomWidth = BinWindowParts[2].Width;
	float LeftBottomHeight = BinWindowParts[2].Height;
	float CenterTopHeight = BinWindowParts[3].Height;
	float CenterBottomHeight = BinWindowParts[4].Height;
	float RightTopWidth = BinWindowParts[5].Width;
	float RightTopHeight = BinWindowParts[5].Height;
	float RightCenterWidth = BinWindowParts[6].Width;
	float RightBottomWidth = BinWindowParts[7].Width;
	float RightBottomHeight = BinWindowParts[7].Height;
	float LeftCenterHeight = mm::Math::Max((Height - LeftBottomHeight) - LeftTopHeight, 0.0f);
	float CenterTopWidth = mm::Math::Max((Width - LeftTopWidth) - RightTopWidth, 0.0f);
	float CenterBottomWidth = mm::Math::Max((Width - LeftBottomWidth) - RightBottomWidth, 0.0f);
	float RightCenterHeight = mm::Math::Max((Height - RightBottomHeight) - RightTopHeight, 0.0f);
	float CenterWidth = mm::Math::Max((Width - LeftCenterWidth) - RightCenterWidth, 0.0f);
	float CenterHeight = mm::Math::Max((Height - CenterTopHeight) - CenterBottomHeight, 0.0f);
	float LeftBottomOffsetY = mm::Math::Max(Height - LeftBottomHeight, 0.0f);
	float RightCenterOffsetX = mm::Math::Max(Width - RightCenterWidth, 0.0f);
	float CenterBottomOffsetY = mm::Math::Max(Height - CenterBottomHeight, 0.0f);
	float RightTopOffsetX = mm::Math::Max(Width - RightTopWidth, 0.0f);
	float RightBottomOffsetX = mm::Math::Max(Width - RightBottomWidth, 0.0f);
	float RightBottomOffsetY = mm::Math::Max(Height - RightBottomHeight, 0.0f);

	mm::Vec4 Scale = mm::Vec4(WidthScale, HeightScale, WidthScale, HeightScale);

	InWriter.Vec4(mm::Vec4(LeftTopWidth, LeftTopHeight, 0.0f, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(LeftCenterWidth, LeftCenterHeight, 0.0f, LeftTopHeight) * Scale);
	InWriter.Vec4(mm::Vec4(LeftBottomWidth, LeftBottomHeight, 0.0f, LeftBottomOffsetY) * Scale);
	InWriter.Vec4(mm::Vec4(CenterTopWidth, CenterTopHeight, LeftTopWidth, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(CenterBottomWidth, CenterBottomHeight, LeftBottomWidth, CenterBottomOffsetY) * Scale);
	InWriter.Vec4(mm::Vec4(RightTopWidth, RightTopHeight, RightTopOffsetX, 0.0f) * Scale);
	InWriter.Vec4(mm::Vec4(RightCenterWidth, RightCenterHeight, RightCenterOffsetX, RightTopHeight) * Scale);
	InWriter.Vec4(mm::Vec4(RightBottomWidth, RightBottomHeight, RightBottomOffsetX, RightBottomOffsetY) * Scale);
	InWriter.Vec4(mm::Vec4(CenterWidth, CenterHeight, LeftCenterWidth, CenterTopHeight) * Scale);

	float LeftCenterUVHeightScale = 1.0f;
	float CenterBottomUVWidthScale = 1.0f;
	float CenterTopUVWidthScale = 1.0f;
	float RightCenterUVHeightScale = 1.0f;
	float CenterUVWidthScale = 1.0f;
	float CenterUVHeightScale = 1.0f;

	if (not bInStretch)
	{
		LeftCenterUVHeightScale = mm::Math::Max(mm::Math::Trunc(LeftCenterHeight / BinWindowParts[1].Height), 1);
		CenterTopUVWidthScale = mm::Math::Max(mm::Math::Trunc(CenterTopWidth / BinWindowParts[3].Width), 1);
		CenterBottomUVWidthScale = mm::Math::Max(mm::Math::Trunc(CenterBottomWidth / BinWindowParts[4].Width), 1);
		RightCenterUVHeightScale = mm::Math::Max(mm::Math::Trunc(RightCenterHeight / BinWindowParts[6].Height), 1);
		CenterUVWidthScale = CenterWidth / BinWindowParts[8].Width;
		CenterUVHeightScale = CenterHeight / BinWindowParts[8].Height;
	}

	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, LeftCenterUVHeightScale, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(CenterTopUVWidthScale, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(CenterBottomUVWidthScale, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, RightCenterUVHeightScale, 0.0f, 0.0f);
	InWriter.Vec4(1.0f, 1.0f, 0.0f, 0.0f);
	InWriter.Vec4(CenterUVWidthScale, CenterUVHeightScale, 0.0f, 0.0f);
}

static mm::MemberFunction<void (layer::ObjMesh::*)(grlib::BufferWriter&, const layer::MeshUniformUpdateParams&)> FunctionTable[] =
{
	&layer::ObjMesh::UpdateUniform_Def,
	&layer::ObjMesh::UpdateUniform_Win,
	&layer::ObjMesh::UpdateUniform_WinHor,
	&layer::ObjMesh::UpdateUniform_WinVert,
	&layer::ObjMesh::UpdateUniform_Icon,
	&layer::ObjMesh::UpdateUniform_Number,
	&layer::ObjMesh::UpdateUniform_Def,
	&layer::ObjMesh::UpdateUniform_NoImage,
	&layer::ObjMesh::UpdateUniform_WinFrame,
	&layer::ObjMesh::UpdateUniform_WinFrameStretch,
	&layer::ObjMesh::UpdateUniform_WinHorStretch,
	&layer::ObjMesh::UpdateUniform_WinVertStretch,
	&layer::ObjMesh::UpdateUniform_HDR,
};

void layer::ObjMesh::UpdateMeshUniformBlock(grlib::Buffer2* InUniformBlock, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	if (InUpdateParams.Node->Flags.Test(layer::NodeFlag_Hide))
	{
		*InUpdateParams.bPartDispPtr = false;
	}
	else
	{
		*InUpdateParams.bPartDispPtr = true;

		grlib::BufferWriter Writer(InUniformBlock->GetBuffer());

		FunctionTable[InUpdateParams.BinMesh->UniformBlockUpdateType](this, Writer, InUpdateParams);

		layer::ObjUtil::UpdateUniformBlockColor(Writer, layer::ObjUtil::CombineColor(InUpdateParams.Node->Color, *InUpdateParams.Color));

		if (InUpdateParams.BinMesh->Flags & layer::bin::DefMeshFlag_Gauge)
		{
			if (GaugeMode != layer::GaugeMode_None)
			{
				mm::Vec4 GaugeParams[] =
				{
					mm::Vec4::Zero,
					mm::Vec4::Zero,
				};

				switch (GaugeMode)
				{
					case layer::GaugeMode_Left:
						GaugeParams[0].X = GaugeValue;
						GaugeParams[0].Z = -1.0f;
						GaugeParams[1].X = 1.0f;
						break;
					case layer::GaugeMode_Up:
						GaugeParams[0].Y = GaugeValue;
						GaugeParams[0].W = -1.0f;
						GaugeParams[1].Y = 1.0f;
						break;
					case layer::GaugeMode_Right:
						GaugeParams[0].X = GaugeValue;
						GaugeParams[0].Z = 1.0f;
						break;
					case layer::GaugeMode_Down:
						GaugeParams[0].Y = GaugeValue;
						GaugeParams[0].W = 1.0f;
						break;
				}

				Writer.Vec4Array(GaugeParams);
			}
		}

		InUniformBlock->Flush();
	}
}

void layer::ObjMesh::UpdateUniform_Def(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));
	layer::ObjUtil::UpdateUniformBlockUvParams(InWriter, UvParams, ObjFlags.Test(layer::ObjFlag_FlipHor), ObjFlags.Test(layer::ObjFlag_FlipVert));
}

void layer::ObjMesh::UpdateUniform_Win(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	UpdateUniformWin(InWriter, InUpdateParams);
}

void layer::ObjMesh::UpdateUniform_WinHor(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	UpdateUniformWinHor(InWriter, InUpdateParams, false);
}

void layer::ObjMesh::UpdateUniform_WinVert(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	UpdateUniformWinVert(InWriter, InUpdateParams, false);
}

void layer::ObjMesh::UpdateUniform_Icon(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));

	if (IconIndex >= IconCount)
	{
		IconIndex = IconCount - 1;
	}

	const layer::bin::DefIconData* BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinDefData, BinDefData->IconDataOffset);
	const layer::bin::DefIcon* BinIcon = mm::Mem::Offset<layer::bin::DefIcon>(BinIconData, BinIconData->IconsOffset, IconIndex);

	InWriter.Vec4(BinIcon->Scale.x, BinIcon->Scale.y, 0.0f, 0.0f);
	InWriter.Vec4(BinIcon->UVSize.x, BinIcon->UVSize.y, BinIcon->UVPos.x, BinIcon->UVPos.y);
}

void layer::ObjMesh::UpdateUniform_Number(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));

	const layer::bin::DefIconData* BinIconData = mm::Mem::Offset<layer::bin::DefIconData>(BinDefData, BinDefData->IconDataOffset);
	const layer::bin::DefIcon* BinIcons = mm::Mem::Offset<layer::bin::DefIcon>(BinIconData, BinIconData->IconsOffset);

	mm::Str32 Text = mm::Str32::Format("%.2f", GaugeValue);
	layer::NumberData& NumberWork = *DefWork->NumberData;

	NumberWork.InstanceCount = 0;
	NumberWork.InstanceBuffer->Begin();

	layer::NumberInstance* Instances = mm::Cast<layer::NumberInstance>(NumberWork.InstanceBuffer->BeginWrite());
	float Width = 0.0f;

	for (uint32 i = 0; i < Text.GetLength(); ++i)
	{
		char Character = Text[i];
		uint32 CharacterIconIndex;

		if (Character == '.')
		{
			CharacterIconIndex = 11;
		}
		else if (Character >= '0' and Character <= '9')
		{
			CharacterIconIndex = Character - '0';
		}
		else
		{
			break;
		}

		const layer::bin::DefIcon& BinIcon = BinIcons[CharacterIconIndex];
		layer::NumberInstance& Instance = Instances[i];

		Instance.Size = mm::Vec2(BinIcon.Scale);
		Instance.Position = mm::Vec2(i * BinIcon.Scale.x, 0.0f);
		Instance.UV.x = BinIcon.UVSize.x;
		Instance.UV.y = BinIcon.UVSize.y;
		Instance.UV.z = BinIcon.UVPos.x;
		Instance.UV.w = BinIcon.UVPos.y;
		Instance.Color = 0xFFFFFFFF;

		Width += BinIcon.Scale.x;
		NumberWork.InstanceCount++;
	}

	for (uint32 i = 0; i < NumberWork.InstanceCount; ++i)
	{
		Instances[i].Position.X -= Width;
	}

	NumberWork.InstanceBuffer->EndWrite(NumberWork.InstanceCount * sizeof(layer::NumberInstance));
	NumberWork.InstanceBuffer->Flush();
}

void layer::ObjMesh::UpdateUniform_NoImage(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));
}

void layer::ObjMesh::UpdateUniform_WinFrame(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	UpdateUniformWinFrame(InWriter, InUpdateParams, false);
}

void layer::ObjMesh::UpdateUniform_WinFrameStretch(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	UpdateUniformWinFrame(InWriter, InUpdateParams, true);
}

void layer::ObjMesh::UpdateUniform_WinHorStretch(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	UpdateUniformWinHor(InWriter, InUpdateParams, true);
}

void layer::ObjMesh::UpdateUniform_WinVertStretch(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	UpdateUniformWinVert(InWriter, InUpdateParams, true);
}

void layer::ObjMesh::UpdateUniform_HDR(grlib::BufferWriter& InWriter, const layer::MeshUniformUpdateParams& InUpdateParams)
{
	layer::Matrix MeshMatrix = layer::ObjUtil::CombineMatrix(InUpdateParams.Node->Matrix, *InUpdateParams.Matrix);

	layer::ObjUtil::UpdateUniformBlockMatrix(InWriter, MeshMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));
	layer::ObjUtil::UpdateUniformBlockUvParams(InWriter, UvParams, ObjFlags.Test(layer::ObjFlag_FlipHor), ObjFlags.Test(layer::ObjFlag_FlipVert));

	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	uint32 LutWidth = RenderManager.GetLutTexture()->GetWidth();
	float Gamma = RenderManager.GetGamma();

	InWriter.Vec4(1.0f - (1.0f / LutWidth), 0.5f / LutWidth, 0.0f, 1.0f / Gamma);
}
