#include "ObjUtil.h"

#include "Manager.h"
#include "Obj.h"
#include "RenderManager.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferWriter.h"

#include "mm/Function.h"

void layer::ObjUtil::ResetClip(layer::ClipRect& OutClipRect)
{
	OutClipRect.Right = layer::CLIP_MIN;
	OutClipRect.Top = layer::CLIP_MIN;
	OutClipRect.Left = layer::CLIP_MAX;
	OutClipRect.Bottom = layer::CLIP_MAX;
}

void layer::ObjUtil::CalcClip(layer::ClipRect& OutClipRect, const layer::Matrix& InMatrix, const layer::RenderParams& InRenderParams)
{
	mm::Vec2 ScreenScale = layer::Manager::Get().GetRenderManager().GetScreenSpaceScale();
	mm::Vec2 ClipScale = mm::Vec2(ScreenScale.X * 0.5f, ScreenScale.Y * -0.5f);

	if (InRenderParams.PixelSize.X <= 0 or InRenderParams.PixelSize.Y <= 0)
	{
		return;
	}

	float Left = 0.0f;
	float Bottom = 0.0f;
	float Right = 1.0f;
	float Top = 1.0f;

	float HorLeft = Left * InMatrix.S.X;
	float HorBottom = Bottom * InMatrix.U.X;
	float HorRight = Right * InMatrix.S.X;
	float HorTop = Top * InMatrix.U.X;
	float HorScreenRightTop = (InMatrix.O.X + (HorRight + HorTop)) * ClipScale.X;
	float HorScreenLeftBottom = (InMatrix.O.X + (HorLeft + HorBottom)) * ClipScale.X;
	float HorScreenLeftTop = (InMatrix.O.X + (HorLeft + HorTop)) * ClipScale.X;
	float HorScreenRightBottom = (InMatrix.O.X + (HorRight + HorBottom)) * ClipScale.X;

	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenRightTop);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenLeftBottom);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenLeftTop);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenRightBottom);

	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenRightTop);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenLeftBottom);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenLeftTop);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenRightBottom);

	float VertLeft = Left * InMatrix.S.Y;
	float VertBottom = Bottom * InMatrix.U.Y;
	float VertRight = Right * InMatrix.S.Y;
	float VertTop = Top * InMatrix.U.Y;
	float VertScreenRightTop = (InMatrix.O.Y + (VertRight + VertTop)) * ClipScale.Y;
	float VertScreenLeftBottom = (InMatrix.O.Y + (VertLeft + VertBottom)) * ClipScale.Y;
	float VertScreenLeftTop = (InMatrix.O.Y + (VertLeft + VertTop)) * ClipScale.Y;
	float VertScreenRightBottom = (InMatrix.O.Y + (VertRight + VertBottom)) * ClipScale.Y;

	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenRightTop);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenLeftBottom);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenLeftTop);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenRightBottom);

	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenRightTop);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenLeftBottom);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenLeftTop);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenRightBottom);
}

void layer::ObjUtil::CalcSwfClip(layer::ClipRect& OutClipRect, const layer::Matrix& InMatrix, const layer::RenderParams& InRenderParams)
{
	mm::Vec2 ScreenScale = layer::Manager::Get().GetRenderManager().GetScreenSpaceScale();
	mm::Vec2 ClipScale = mm::Vec2(ScreenScale.X * 0.5f, ScreenScale.Y * -0.5f);

	if (InRenderParams.PixelSize.X <= 0 or InRenderParams.PixelSize.Y <= 0)
	{
		return;
	}

	float Left = 0.0f;
	float Bottom = 0.0f;
	float Right = 1.0f;
	float Top = mm::Math::FDiv(InRenderParams.PixelSize.Y, InRenderParams.PixelSize.X);

	float HorLeft = Left * InMatrix.S.X;
	float HorBottom = Bottom * InMatrix.U.X;
	float HorRight = Right * InMatrix.S.X;
	float HorTop = Top * InMatrix.U.X;
	float HorScreenRightTop = (InMatrix.O.X + (HorRight + HorTop)) * ClipScale.X;
	float HorScreenLeftBottom = (InMatrix.O.X + (HorLeft + HorBottom)) * ClipScale.X;
	float HorScreenLeftTop = (InMatrix.O.X + (HorLeft + HorTop)) * ClipScale.X;
	float HorScreenRightBottom = (InMatrix.O.X + (HorRight + HorBottom)) * ClipScale.X;

	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenRightTop);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenLeftBottom);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenLeftTop);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenRightBottom);

	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenRightTop);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenLeftBottom);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenLeftTop);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenRightBottom);

	float VertLeft = Left * InMatrix.S.Y;
	float VertBottom = Bottom * InMatrix.U.Y;
	float VertRight = Right * InMatrix.S.Y;
	float VertTop = Top * InMatrix.U.Y;
	float VertScreenRightTop = (InMatrix.O.Y + (VertRight + VertTop)) * ClipScale.Y;
	float VertScreenLeftBottom = (InMatrix.O.Y + (VertLeft + VertBottom)) * ClipScale.Y;
	float VertScreenLeftTop = (InMatrix.O.Y + (VertLeft + VertTop)) * ClipScale.Y;
	float VertScreenRightBottom = (InMatrix.O.Y + (VertRight + VertBottom)) * ClipScale.Y;

	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenRightTop);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenLeftBottom);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenLeftTop);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenRightBottom);

	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenRightTop);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenLeftBottom);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenLeftTop);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenRightBottom);
}

void layer::ObjUtil::CalcLayoutClip(layer::ClipRect& OutClipRect, const layer::Matrix& InMatrix, const layer::RenderParams& InRenderParams)
{
	mm::Vec2 ScreenScale = layer::Manager::Get().GetRenderManager().GetScreenSpaceScale();
	mm::Vec2 ClipScale = mm::Vec2(ScreenScale.X * 0.5f, ScreenScale.Y * -0.5f);
	mm::Vec2 InternalScreenSizeRcp = mm::Vec2::One / layer::Manager::Get().GetRenderManager().GetInternalScreenSize();

	mm::Vec2i16 PixelMin = InRenderParams.PixelPos;
	mm::Vec2i16 PixelMax = InRenderParams.PixelPos + InRenderParams.PixelSize;

	if (InRenderParams.PixelSize.X <= 0 or InRenderParams.PixelSize.Y <= 0)
	{
		return;
	}

	float Left = PixelMin.X;
	float Bottom = PixelMin.Y;
	float Right = PixelMax.X;
	float Top = PixelMax.Y;

	float HorLeft = Left * InMatrix.S.X;
	float HorBottom = Bottom * InMatrix.U.X;
	float HorRight = Right * InMatrix.S.X;
	float HorTop = Top * InMatrix.U.X;
	float HorScreenRightTop = (InMatrix.O.X * ClipScale.X + (HorRight + HorTop) * InternalScreenSizeRcp.X);
	float HorScreenLeftBottom = (InMatrix.O.X * ClipScale.X + (HorLeft + HorBottom) * InternalScreenSizeRcp.X);
	float HorScreenLeftTop = (InMatrix.O.X * ClipScale.X + (HorLeft + HorTop) * InternalScreenSizeRcp.X);
	float HorScreenRightBottom = (InMatrix.O.X * ClipScale.X + (HorRight + HorBottom) * InternalScreenSizeRcp.X);

	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenRightTop);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenLeftBottom);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenLeftTop);
	OutClipRect.Left = mm::Math::Min(OutClipRect.Left, HorScreenRightBottom);

	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenRightTop);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenLeftBottom);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenLeftTop);
	OutClipRect.Right = mm::Math::Max(OutClipRect.Right, HorScreenRightBottom);

	float VertLeft = Left * InMatrix.S.Y;
	float VertBottom = Bottom * InMatrix.U.Y;
	float VertRight = Right * InMatrix.S.Y;
	float VertTop = Top * InMatrix.U.Y;
	float VertScreenRightTop = (InMatrix.O.Y * ClipScale.Y + (VertRight + VertTop) * InternalScreenSizeRcp.Y);
	float VertScreenLeftBottom = (InMatrix.O.Y * ClipScale.Y + (VertLeft + VertBottom) * InternalScreenSizeRcp.Y);
	float VertScreenLeftTop = (InMatrix.O.Y * ClipScale.Y + (VertLeft + VertTop) * InternalScreenSizeRcp.Y);
	float VertScreenRightBottom = (InMatrix.O.Y * ClipScale.Y + (VertRight + VertBottom) * InternalScreenSizeRcp.Y);

	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenRightTop);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenLeftBottom);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenLeftTop);
	OutClipRect.Bottom = mm::Math::Min(OutClipRect.Bottom, VertScreenRightBottom);

	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenRightTop);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenLeftBottom);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenLeftTop);
	OutClipRect.Top = mm::Math::Max(OutClipRect.Top, VertScreenRightBottom);
}

uint32 layer::ObjUtil::GetUniformBlockSize(uint32 InType)
{
	static uint32 Sizes[] =
	{
		0x80,
		0x180,
		0x80,
		0x50,
		0x60,
		0x80,
		0x60,
		0x50,
		0x80,
		0x120,
		0x40,
		0x20,
	};

	return Sizes[InType];
}

layer::BlendType layer::ObjUtil::GetBlendType(layer::BlendMode InBlendMode, bool bInSwf)
{
	if (bInSwf)
	{
		static layer::BlendType BlendTypeTable[] =
		{
			layer::BlendType_DefSwf,
			layer::BlendType_AddSwf,
			layer::BlendType_SubSwf,
			layer::BlendType_Mul,
			layer::BlendType_None,
			layer::BlendType_DefSwf,
		};

		return BlendTypeTable[InBlendMode];
	}
	else
	{
		static layer::BlendType BlendTypeTable[] =
		{
			layer::BlendType_Def,
			layer::BlendType_Add,
			layer::BlendType_Sub,
			layer::BlendType_Mul,
			layer::BlendType_None,
			layer::BlendType_Def,
		};

		return BlendTypeTable[InBlendMode];
	}
}

layer::Color layer::ObjUtil::CombineColor(const layer::Color& InColor1, const layer::Color& InColor2)
{
	layer::Color Color;

	Color.Mul = InColor1.Mul * InColor2.Mul;
	Color.Add = InColor1.Add + InColor2.Add;

	return Color;
}

layer::Matrix layer::ObjUtil::CombineMatrix(const layer::Matrix& InMatrix, const layer::Matrix& InParentMatrix)
{
	layer::Matrix Matrix;

	Matrix.O.X = InParentMatrix.O.X + (InParentMatrix.S.X * InMatrix.O.X) + (InParentMatrix.U.X * InMatrix.O.Y);
	Matrix.O.Y = InParentMatrix.O.Y + (InParentMatrix.S.Y * InMatrix.O.X) + (InParentMatrix.U.Y * InMatrix.O.Y);
	Matrix.S.X = (InParentMatrix.S.X * InMatrix.S.X) + (InParentMatrix.U.X * InMatrix.S.Y);
	Matrix.S.Y = (InParentMatrix.S.Y * InMatrix.S.X) + (InParentMatrix.U.Y * InMatrix.S.Y);
	Matrix.U.X = (InParentMatrix.S.X * InMatrix.U.X) + (InParentMatrix.U.X * InMatrix.U.Y);
	Matrix.U.Y = (InParentMatrix.S.Y * InMatrix.U.X) + (InParentMatrix.U.Y * InMatrix.U.Y);
	Matrix.ScreenScale = InParentMatrix.ScreenScale * InMatrix.ScreenScale;

	return Matrix;
}

layer::Matrix layer::ObjUtil::InvertMatrix(const layer::Matrix& InMatrix)
{
	layer::Matrix Matrix;

	float Det = 1.0f / ((InMatrix.S.X * InMatrix.U.Y) - (InMatrix.S.Y * InMatrix.U.X));

	Matrix.O.X = Det * ((InMatrix.U.X * InMatrix.O.Y) - (InMatrix.U.Y * InMatrix.O.X));
	Matrix.S.X = Det * InMatrix.U.Y;
	Matrix.U.X = Det * -InMatrix.U.X;

	Matrix.O.Y = Det * -((InMatrix.S.X * InMatrix.O.Y) - (InMatrix.S.Y * InMatrix.O.X));
	Matrix.S.Y = Det * -InMatrix.S.Y;
	Matrix.U.Y = Det * InMatrix.S.X;

	return Matrix;
}

layer::Matrix layer::ObjUtil::CalcSpace3DTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams)
{
	layer::Matrix Matrix;
	float Sin;
	float Cos;

	mm::Math::SinCos(InTransform.Rotation, Sin, Cos);

	float Scale3D = layer::Manager::Get().GetScale3D();
	mm::Vec2 Scale;

	Scale.X = (InRenderParams.PixelPos.X + InRenderParams.PixelSize.X) * Scale3D * InTransform.Scale.X;
	Scale.Y = (InRenderParams.PixelPos.Y + InRenderParams.PixelSize.Y) * Scale3D * InTransform.Scale.Y;

	mm::Vec2 Pos = InTransform.Position * Scale3D;
	mm::Vec2 Pivot;

	CalcPivot(Pos, Pivot, Scale, InTransform.Anchor, InRenderParams);

	Matrix.O.X = Pos.X + Pivot.X - Sin * Pivot.Y - Cos * Pivot.X;
	Matrix.O.Y = Pos.Y + Pivot.Y + Sin * Pivot.X - Cos * Pivot.Y;
	Matrix.S.X = Scale.X * Cos;
	Matrix.S.Y = Scale.X * -Sin;
	Matrix.U.X = Scale.Y * Sin;
	Matrix.U.Y = Scale.Y * Cos;

	return Matrix;
}

layer::Matrix layer::ObjUtil::CalcLayoutSpace3DTransRotScaleMatrix(const layer::Transform& InTransform)
{
	layer::Matrix Matrix;
	float Sin;
	float Cos;

	mm::Math::SinCos(InTransform.Rotation, Sin, Cos);

	mm::Vec2 Pos = InTransform.Position * layer::Manager::Get().GetScale3D();
	mm::Vec2 Pivot = InTransform.Anchor * InTransform.Scale;

	Matrix.O.X = Pos.X + Pivot.X - Sin * Pivot.Y - Cos * Pivot.X;
	Matrix.O.Y = Pos.Y + Pivot.Y + Sin * Pivot.X - Cos * Pivot.Y;
	Matrix.S.X = InTransform.Scale.X * Cos;
	Matrix.S.Y = InTransform.Scale.X * -Sin;
	Matrix.U.X = InTransform.Scale.Y * Sin;
	Matrix.U.Y = InTransform.Scale.Y * Cos;

	return Matrix;
}

layer::Matrix layer::ObjUtil::CalcTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams)
{
	layer::Manager& Manager = layer::Manager::Get();
	layer::Matrix Matrix;

	float Sin;
	float Cos;

	mm::Math::SinCos(InTransform.Rotation, Sin, Cos);

	mm::Vec2 Pos;
	mm::Vec2 Scale;

	CalcScale(Scale, InTransform, InRenderParams);
	CalcPos(Pos, InTransform);

	Pos.X -= (InTransform.Anchor.X * Scale.X) - (InTransform.Anchor.X * (InRenderParams.PixelPos.X + InRenderParams.PixelSize.X) * Manager.GetPixelSize());
	Pos.Y -= (InTransform.Anchor.Y * Scale.Y) - (InTransform.Anchor.Y * (InRenderParams.PixelPos.Y + InRenderParams.PixelSize.Y) * Manager.GetPixelSize());

	mm::Vec2 Pivot;

	CalcPivot(Pos, Pivot, Scale, InTransform.Anchor, InRenderParams);

	Matrix.O.X = Pos.X + Pivot.X + ((Sin * -Pivot.Y) - (Cos * Pivot.X));
	Matrix.O.Y = Pos.Y + Pivot.Y + ((Sin * Pivot.X) - (Cos * Pivot.Y));
	Matrix.S.X = Scale.X * Cos;
	Matrix.S.Y = Scale.X * -Sin;
	Matrix.U.X = Scale.Y * Sin;
	Matrix.U.Y = Scale.Y * Cos;

	ApplyScreenScale(Matrix, InTransform);

	return Matrix;
}

layer::Matrix layer::ObjUtil::CalcSwfTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams)
{
	layer::Manager& Manager = layer::Manager::Get();
	layer::Matrix Matrix;

	float Sin;
	float Cos;

	mm::Math::SinCos(InTransform.Rotation, Sin, Cos);

	mm::Vec2 Pos;
	mm::Vec2 SwfScale;

	CalcSwfScale(SwfScale, InTransform, InRenderParams);
	CalcPos(Pos, InTransform);

	Pos.X -= (InTransform.Anchor.X * SwfScale.X) - (InTransform.Anchor.X * (InRenderParams.PixelPos.X + InRenderParams.PixelSize.X) * Manager.GetPixelSize());
	Pos.Y -= (InTransform.Anchor.Y * SwfScale.Y) - (InTransform.Anchor.Y * (InRenderParams.PixelPos.Y + InRenderParams.PixelSize.Y) * Manager.GetPixelSize());

	mm::Vec2 Scale;
	mm::Vec2 Pivot;

	CalcScale(Scale, InTransform, InRenderParams);
	CalcPivot(Pos, Pivot, Scale, InTransform.Anchor, InRenderParams);

	Matrix.O.X = Pos.X + Pivot.X + ((Sin * -Pivot.Y) - (Cos * Pivot.X));
	Matrix.O.Y = Pos.Y + Pivot.Y + ((Sin * Pivot.X) - (Cos * Pivot.Y));
	Matrix.S.X = SwfScale.X * Cos;
	Matrix.S.Y = SwfScale.X * -Sin;
	Matrix.U.X = SwfScale.Y * Sin;
	Matrix.U.Y = SwfScale.Y * Cos;

	return Matrix;
}

layer::Matrix layer::ObjUtil::CalcLayoutTransRotScaleMatrix(const layer::Transform& InTransform, const layer::RenderParams& InRenderParams)
{
	layer::Manager& Manager = layer::Manager::Get();
	layer::Matrix Matrix;

	float Sin;
	float Cos;

	mm::Math::SinCos(InTransform.Rotation, Sin, Cos);

	mm::Vec2 Pos;
	mm::Vec2 Scale;

	CalcScale(Scale, InTransform, InRenderParams);
	CalcPos(Pos, InTransform);

	Pos.X -= (InTransform.Anchor.X * Scale.X) - (InTransform.Anchor.X * (InRenderParams.PixelPos.X + InRenderParams.PixelSize.X) * Manager.GetPixelSize());
	Pos.Y -= (InTransform.Anchor.Y * Scale.Y) - (InTransform.Anchor.Y * (InRenderParams.PixelPos.Y + InRenderParams.PixelSize.Y) * Manager.GetPixelSize());

	mm::Vec2 Pivot;

	CalcPivot(Pos, Pivot, Scale, InTransform.Anchor, InRenderParams);

	Matrix.O.X = Pos.X + Pivot.X + ((Pivot.Y * -Sin) - (Pivot.X * Cos));
	Matrix.O.Y = Pos.Y + Pivot.Y + ((Pivot.X * Sin) - (Pivot.Y * Cos));
	Matrix.S.X = InTransform.Scale.X * Cos;
	Matrix.S.Y = InTransform.Scale.X * -Sin;
	Matrix.U.X = InTransform.Scale.Y * Sin;
	Matrix.U.Y = InTransform.Scale.Y * Cos;

	ApplyScreenScale(Matrix, InTransform);

	return Matrix;
}

void layer::ObjUtil::CalcLayoutView(layer::View& OutView, grlib::Buffer2*& InOutUniformBlock, const mm::Recti16& InViewport, const layer::Matrix* InMatrix)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	OutView.ViewportRect = InViewport;
	OutView.ViewportRect.Pos += mm::Vec2i16(RenderManager.GetRenderScreenSize() * InMatrix->O);

	if (not InOutUniformBlock)
	{
		InOutUniformBlock = mm::New<grlib::Buffer2>(MM_TAG_ALLOC(Mem_Graphics));
		InOutUniformBlock->Initialize(64, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	}

	mm::Vec2 Offset = mm::Vec2(OutView.ViewportRect.Pos) * RenderManager.GetRenderScale() / RenderManager.GetRenderScreenSize();
	mm::Vec2 Scale = mm::Vec2(1.0f) / (mm::Vec2(OutView.ViewportRect.Size) * RenderManager.GetRenderScale() / RenderManager.GetRenderScreenSize());

	grlib::BufferWriter Writer(InOutUniformBlock->GetBuffer());

	Writer.Float(Scale.X);
	Writer.Float(Scale.Y);
	Writer.Float((Scale.X - 1.0f) - ((Offset.X * 2.0f) * Scale.X));
	Writer.Float(-((Scale.Y - 1.0f) - ((Offset.Y * 2.0f) * Scale.Y)));

	InOutUniformBlock->Flush();

	OutView.UniformBlock = InOutUniformBlock;
}

void layer::ObjUtil::CalcSpace3DDepth(float& OutViewDistance, float& OutDepth, const mm::Mat44& InWorldMatrix)
{
	layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

	mm::Mat44 WorldViewMatrix = mm::Mat44::Mul(InWorldMatrix, RenderManager.GetViewMatrix());
	mm::Vec3 ViewVector = mm::Mat44::GetTranslation(WorldViewMatrix);

	OutViewDistance = mm::Vec3::Length(ViewVector);

	const mm::Mat44& ProjMatrix = RenderManager.GetProjMatrix();

	float W = ProjMatrix.O.W + (((ViewVector.X * ProjMatrix.S.W) + (ViewVector.Y * ProjMatrix.U.W)) + (ViewVector.Z * ProjMatrix.F.W));

	if (mm::Math::Abs(W) <= 0.0001f)
	{
		OutDepth = 2.0f;
	}
	else
	{
		OutDepth = (ProjMatrix.O.Z + ((ViewVector.Z * ProjMatrix.F.Z) + ((ViewVector.Y * ProjMatrix.U.Z) + (ViewVector.X * ProjMatrix.S.Z)))) / W;
	}
}

void layer::ObjUtil::CalcScale(mm::Vec2& OutScale, const layer::Transform& InTransform, const layer::RenderParams& InRenderParams)
{
	layer::Manager& Manager = layer::Manager::Get();

	OutScale.X = InTransform.Scale.X * (InRenderParams.PixelPos.X + InRenderParams.PixelSize.X) * Manager.GetPixelSize();
	OutScale.Y = InTransform.Scale.Y * (InRenderParams.PixelPos.Y + InRenderParams.PixelSize.Y) * Manager.GetPixelSize();
}

void layer::ObjUtil::CalcSwfScale(mm::Vec2& OutScale, const layer::Transform& InTransform, const layer::RenderParams& InRenderParams)
{
	layer::Manager& Manager = layer::Manager::Get();
	int16 Size = mm::Math::Max(InRenderParams.PixelPos.X + InRenderParams.PixelSize.X, InRenderParams.PixelPos.Y + InRenderParams.PixelSize.Y);

	OutScale.X = InTransform.Scale.X * Size * Manager.GetPixelSize();
	OutScale.Y = InTransform.Scale.Y * Size * Manager.GetPixelSize();
}

void layer::ObjUtil::ApplyScreenScale(layer::Matrix& InOutMatrix, const layer::Transform& InTransform)
{
	if (InTransform.ScreenScale == 1.0f)
	{
		return;
	}

	mm::Vec2 Pivot = InTransform.ScreenPivot * layer::Manager::Get().GetPixelSize();

	InOutMatrix.O = Pivot + ((InOutMatrix.O - Pivot) * InTransform.ScreenScale);
	InOutMatrix.S = InOutMatrix.S * InTransform.ScreenScale;
	InOutMatrix.U = InOutMatrix.U * InTransform.ScreenScale;
	InOutMatrix.ScreenScale = InOutMatrix.ScreenScale * InTransform.ScreenScale;
}

void layer::ObjUtil::CalcPos(mm::Vec2& OutPos, const layer::Transform& InTransform)
{
	layer::Manager& Manager = layer::Manager::Get();

	OutPos.X = InTransform.Position.X * Manager.GetPixelSize();
	OutPos.Y = InTransform.Position.Y * Manager.GetPixelSize();
}

void layer::ObjUtil::CalcPivot(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor, const layer::RenderParams& InRenderParams)
{
	static mm::StaticFunction<void(mm::Vec2&, mm::Vec2&, const mm::Vec2&, const mm::Vec2&)> FunctionTable[] =
	{
		layer::ObjUtil::CalcPivot_Up,
		layer::ObjUtil::CalcPivot_Down,
		layer::ObjUtil::CalcPivot_Center,
	};

	return FunctionTable[InRenderParams.CenterMode](InOutPos, OutPivot, InScale, InAnchor);
}

void layer::ObjUtil::CalcPivot_Up(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor)
{
	OutPivot.X = InAnchor.X * InScale.X;
	OutPivot.Y = InAnchor.Y * InScale.Y;
}

void layer::ObjUtil::CalcPivot_Down(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor)
{
	OutPivot.X = InAnchor.X * InScale.X;
	OutPivot.Y = (InAnchor.Y + 1.0f) * InScale.Y;

	InOutPos.Y -= InScale.Y;
}

void layer::ObjUtil::CalcPivot_Center(mm::Vec2& InOutPos, mm::Vec2& OutPivot, const mm::Vec2& InScale, const mm::Vec2& InAnchor)
{
	OutPivot.X = (InAnchor.X + 0.5f) * InScale.X;
	OutPivot.Y = (InAnchor.Y + 0.5f) * InScale.Y;

	InOutPos.X -= InScale.X * 0.5f;
	InOutPos.Y -= InScale.Y * 0.5f;
}

void layer::ObjUtil::UpdateWorldSpaceUniformBlock(grlib::Buffer2*& InOutUniformBlock, const mm::Mat44& InWorldMatrix, float InPriorityOffset)
{
	layer::Manager& Manager = layer::Manager::Get();
	layer::RenderManager& RenderManager = Manager.GetRenderManager();

	if (not InOutUniformBlock)
	{
		InOutUniformBlock = mm::New<grlib::Buffer2>(MM_TAG_ALLOC(Mem_Graphics));
		InOutUniformBlock->Initialize(80, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	}

	grlib::BufferWriter Writer(InOutUniformBlock->GetBuffer());

	Writer.Mat44Transpose(mm::Mat44::Mul(InWorldMatrix, RenderManager.GetViewProjMatrix()));
	Writer.Vec4(InPriorityOffset, 0.0f, 0.0f, 0.0f);

	InOutUniformBlock->Flush();
}

void layer::ObjUtil::UpdateUniformBlockMatrix(grlib::BufferWriter& Writer, const layer::Matrix& InMatrix, float InDepth, bool bInWorldSpace)
{
	if (bInWorldSpace)
	{
		Writer.Vec4(InMatrix.S.X, -InMatrix.U.X, InDepth, InMatrix.O.X);
		Writer.Vec4(InMatrix.S.Y, -InMatrix.U.Y, 0.0f, InMatrix.O.Y);
	}
	else
	{
		layer::Matrix Matrix = layer::ObjUtil::CombineMatrix(InMatrix, layer::Manager::Get().GetRenderManager().GetScreenSpaceMatrix());

		Writer.Vec4(Matrix.S.X, Matrix.U.X, InDepth, Matrix.O.X);
		Writer.Vec4(Matrix.S.Y, Matrix.U.Y, 0.0f, Matrix.O.Y);
	}
}

void layer::ObjUtil::UpdateUniformBlockColor(grlib::BufferWriter& Writer, const layer::Color& InColor)
{
	Writer.Vec4(InColor.Mul.R, InColor.Mul.G, InColor.Mul.B, InColor.Mul.A);
	Writer.Vec4(InColor.Add.R, InColor.Add.G, InColor.Add.B, 0.0f);
}

void layer::ObjUtil::UpdateUniformBlockUvParams(grlib::BufferWriter& Writer, const layer::UvParams& InUvParams, bool bInFlipHor, bool bInFlipVert)
{
	float OffsetU = InUvParams.OffsetU;
	float OffsetV = InUvParams.OffsetV;
	float ScaleU = InUvParams.ScaleU;
	float ScaleV = InUvParams.ScaleV;

	if (bInFlipHor)
	{
		OffsetU += 1.0f;
		ScaleU = -ScaleU;
	}

	if (bInFlipVert)
	{
		OffsetV += 1.0f;
		ScaleV = -ScaleV;
	}

	if (InUvParams.Rotation == 0.0f)
	{
		Writer.Vec4(ScaleU, 0.0f, 0.0f, OffsetU);
		Writer.Vec4(0.0f, ScaleV, 0.0f, OffsetV);
	}
	else
	{
		float Sin;
		float Cos;

		mm::Math::SinCos(InUvParams.Rotation, Sin, Cos);

		float CenterU = ScaleU * 0.5f + OffsetU;
		float CenterV = ScaleV * 0.5f + OffsetV;
		float AdjustU = CenterU - Sin * CenterV - Cos * CenterU;
		float AdjustV = CenterV + Sin * CenterU - Cos * CenterV;

		Writer.Vec4(ScaleU * Cos, ScaleV * Sin, 0.0f, OffsetV * Sin + OffsetU * Cos + AdjustU);
		Writer.Vec4(-ScaleU * Sin, ScaleV * Cos, 0.0f, OffsetV * Cos - OffsetU * Sin + AdjustV);
	}
}
