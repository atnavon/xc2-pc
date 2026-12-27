#include "Obj.h"

#include "Manager.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "SecondTextureParams.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferWriter.h"
#include "grlib/ColorTarget.h"

layer::Obj::Obj()
{
	ObjFlags.Set(layer::ObjFlag_ActionLoop);
	SamplerType = layer::SamplerType_LinearClamp;
}

layer::Obj::~Obj()
{
	mm::Delete(Mem_Graphics, WorldSpaceUniformBlock);
	mm::Delete(Mem_Work, PendingSecondTextureParams_Dbl[0]);
	mm::Delete(Mem_Work, PendingSecondTextureParams_Dbl[1]);
	mm::Delete(Mem_Work, SecondTextureParams);
}

void layer::Obj::Release()
{
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_Release);
	Type = layer::Type_None;
}

void layer::Obj::InitResources()
{
}

void layer::Obj::Update(layer::SortManager& InSortManager, layer::View* InView)
{
	UpdateSetup();
	UpdateControlSpeed();
	UpdateTransform();
	UpdateAnimation();

	if (ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		return;
	}

	BlendMode = PendingBlendMode;
	UpdateSpace(Space, WorldMatrices_Dbl[WorldMatrixDblNow]);

	layer::Matrix FinalMatrix;

	if (Space == layer::Space_World3D)
	{
		FinalMatrix = layer::ObjUtil::CalcSpace3DTransRotScaleMatrix(Transform, RenderParams);
	}
	else
	{
		FinalMatrix = layer::ObjUtil::CalcTransRotScaleMatrix(Transform, RenderParams);
	}

	UpdateParams(InView, FinalMatrix, Color);
	AddRenderList(InSortManager, true);
}

void layer::Obj::UpdateBegin(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	UpdateSetup();
	UpdateControlSpeed();
	UpdateTransform();
	UpdateAnimation();

	if (not InUpdateInfo.bRender or ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		ObjFlags.Set(layer::ObjFlag_SkipRender);

		return;
	}

	if (InUpdateInfo.Space != layer::Space_Screen2D)
	{
		UpdateSpace(InUpdateInfo.Space, mm::Mat44::Mul(WorldMatrices_Dbl[WorldMatrixDblNow], InUpdateInfo.WorldMatrix));
	}
	else
	{
		UpdateSpace(Space, WorldMatrices_Dbl[WorldMatrixDblNow]);
	}

	if (PendingBlendMode != layer::BlendMode_Swf)
	{
		BlendMode = PendingBlendMode;
	}
	else
	{
		BlendMode = InUpdateInfo.BlendMode;
	}

	if (Space == layer::Space_World3D)
	{
		Matrix = layer::ObjUtil::CalcSpace3DTransRotScaleMatrix(Transform, RenderParams);
	}
	else
	{
		Matrix = layer::ObjUtil::CalcTransRotScaleMatrix(Transform, RenderParams);
	}

	if (bSwf)
	{
		layer::ObjUtil::CalcSwfClip(InUpdateInfo.ClipRect, Matrix, RenderParams);
	}
	else
	{
		layer::ObjUtil::CalcClip(InUpdateInfo.ClipRect, Matrix, RenderParams);
	}
}

void layer::Obj::UpdateEnd(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	if (ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		return;
	}

	layer::Matrix FinalMatrix = layer::ObjUtil::CombineMatrix(Matrix, *InUpdateInfo.Matrix);
	layer::Color FinalColor = layer::ObjUtil::CombineColor(Color, *InUpdateInfo.Color);

	UpdateParams(InView, FinalMatrix, FinalColor);

	if (PendingMaskObj)
	{
		MaskObj = PendingMaskObj;
	}
	else
	{
		MaskObj = InUpdateInfo.MaskObj;
	}
}

void layer::Obj::Render()
{
}

void layer::Obj::UpdateSetup()
{
}

void layer::Obj::UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor)
{
}

void layer::Obj::AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D)
{
}

layer::RenderGroups layer::Obj::GetRenderGroups(layer::RenderGroup InParentGroup) const
{
	return layer::RenderGroups(GetRenderGroup(InParentGroup));
}

void layer::Obj::UpdateTransform()
{
	ObjFlags.Clear(layer::ObjFlag_SkipRender);
	ObjFlags.Clear(layer::ObjFlag_Transparent);
	ObjFlags.Clear(layer::ObjFlag_Space3D);
	ObjFlags.Clear(layer::ObjFlag_WorldSpace);

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Priority))
	{
		Priority = PendingPriority_Dbl[layer::DblNow];
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Position))
	{
		Transform.Position = PendingTransform_Dbl[layer::DblNow].Position;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Rotation))
	{
		Transform.Rotation = PendingTransform_Dbl[layer::DblNow].Rotation;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Scale))
	{
		Transform.Scale = PendingTransform_Dbl[layer::DblNow].Scale;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Anchor))
	{
		Transform.Anchor = PendingTransform_Dbl[layer::DblNow].Anchor;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ScreenScale))
	{
		Transform.ScreenPivot = PendingTransform_Dbl[layer::DblNow].ScreenPivot;
		Transform.ScreenScale = PendingTransform_Dbl[layer::DblNow].ScreenScale;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_UVParams))
	{
		UvParams = PendingUvParams_Dbl[layer::DblNow];
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_PixelSize))
	{
		RenderParams.PixelSize = PendingRenderParams_Dbl[layer::DblNow].PixelSize;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_CenterMode))
	{
		RenderParams.CenterMode = PendingRenderParams_Dbl[layer::DblNow].CenterMode;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ColorMul))
	{
		Color.Mul = PendingColor_Dbl[layer::DblNow].Mul;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ColorAdd))
	{
		Color.Add = PendingColor_Dbl[layer::DblNow].Add;
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_DispEnable))
	{
		ObjFlags.Set(layer::ObjFlag_Disp);
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_DispDisable))
	{
		ObjFlags.Clear(layer::ObjFlag_Disp);
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_FlipHorEnable))
	{
		ObjFlags.Set(layer::ObjFlag_FlipHor);
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_FlipHorDisable))
	{
		ObjFlags.Clear(layer::ObjFlag_FlipHor);
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_FlipVertEnable))
	{
		ObjFlags.Set(layer::ObjFlag_FlipVert);
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_FlipVertDisable))
	{
		ObjFlags.Clear(layer::ObjFlag_FlipVert);
	}

	if (not ObjFlags.Test(layer::ObjFlag_Disp))
	{
		ObjFlags.Set(layer::ObjFlag_SkipRender);
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_SecondTextureRelease))
	{
		mm::SafeDelete(Mem_Work, SecondTextureParams);
	}

	if (PendingSecondTextureParams_Dbl[layer::DblNow])
	{
		SecondTextureParams = PendingSecondTextureParams_Dbl[layer::DblNow];
		PendingSecondTextureParams_Dbl[layer::DblNow] = nullptr;
		SecondTextureParams->InitResources();
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_WorldMatrix))
	{
		WorldMatrixDblNow = 1 - WorldMatrixDblNow;
	}

	UpdateFlags_Dbl[layer::DblNow].Clear();
}

void layer::Obj::UpdateParamsUniformBlock(grlib::Buffer2* InUniformBlock, const layer::Matrix& InMatrix, const layer::Color& InColor, grlib::ColorTarget* InOutputTarget)
{
	grlib::BufferWriter Writer(InUniformBlock->GetBuffer());

	layer::ObjUtil::UpdateUniformBlockMatrix(Writer, InMatrix, Depth, ObjFlags.Test(layer::ObjFlag_WorldSpace));
	layer::ObjUtil::UpdateUniformBlockUvParams(Writer, UvParams, ObjFlags.Test(layer::ObjFlag_FlipHor), ObjFlags.Test(layer::ObjFlag_FlipVert));
	layer::ObjUtil::UpdateUniformBlockColor(Writer, InColor);

	if (InOutputTarget)
	{
		Writer.Vec4(1.0f / InOutputTarget->GetWidth(), 1.0f / InOutputTarget->GetHeight(), 0.0f, 0.0f);
	}

	InUniformBlock->Flush();

	if (SecondTextureParams)
	{
		SecondTextureParams->Update();
	}
}

void layer::Obj::UpdateSpace(layer::Space InSpace, const mm::Mat44& InWorldMatrix)
{
	if (InSpace == layer::Space_World3D)
	{
		layer::ObjUtil::CalcSpace3DDepth(ViewDistance, Depth, InWorldMatrix);

		ObjFlags.Set(layer::ObjFlag_Space3D);
		ObjFlags.Set(layer::ObjFlag_WorldSpace);

		layer::ObjUtil::UpdateWorldSpaceUniformBlock(WorldSpaceUniformBlock, InWorldMatrix, Priority / 16.0f);
	}
	else if (InSpace == layer::Space_Screen3D)
	{
		layer::ObjUtil::CalcSpace3DDepth(ViewDistance, Depth, InWorldMatrix);

		ObjFlags.Set(layer::ObjFlag_Space3D);
	}
	else
	{
		Depth = 0.0f;
	}

	if (InSpace == layer::Space_World3D)
	{
		ObjFlags.Clear(layer::ObjFlag_ReleaseWorldSpaceUniformBlock);
	}
	else if (ObjFlags.Test(layer::ObjFlag_ReleaseWorldSpaceUniformBlock))
	{
		ObjFlags.Clear(layer::ObjFlag_ReleaseWorldSpaceUniformBlock);

		mm::SafeDelete(Mem_Graphics, WorldSpaceUniformBlock);
	}
	else
	{
		ObjFlags.Set(layer::ObjFlag_ReleaseWorldSpaceUniformBlock);
	}
}

void layer::Obj::UpdateControlSpeed()
{
	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionPauseEnable))
	{
		ObjFlags.Set(layer::ObjFlag_ActionPause);
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionPauseDisable))
	{
		ObjFlags.Clear(layer::ObjFlag_ActionPause);
	}

	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionLoopEnable))
	{
		ObjFlags.Set(layer::ObjFlag_ActionLoop);
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ActionLoopDisable))
	{
		ObjFlags.Clear(layer::ObjFlag_ActionLoop);
	}

	ControlSpeed = PendingControlSpeed;
}

void layer::Obj::UpdateAnimation()
{
	if (Color.Mul.A <= 0.0f and Type != layer::Type_Mask)
	{
		ObjFlags.Set(layer::ObjFlag_Transparent);
	}
}

void layer::Obj::CreateSecondTexture(const void* InBinData)
{
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_SecondTextureRelease);

	mm::Delete(Mem_Work, PendingSecondTextureParams_Dbl[layer::DblNext]);

	PendingSecondTextureParams_Dbl[layer::DblNext] = mm::New<layer::SecondTextureParams>(MM_TAG_ALLOC(Mem_Work), InBinData);
}

void layer::Obj::ReleaseSecondTexture()
{
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_SecondTextureRelease);
}

layer::SecondTextureParams* layer::Obj::GetSecondTexture() const
{
	if (PendingSecondTextureParams_Dbl[layer::DblNext])
	{
		return PendingSecondTextureParams_Dbl[layer::DblNext];
	}

	if (PendingSecondTextureParams_Dbl[layer::DblNow])
	{
		return PendingSecondTextureParams_Dbl[layer::DblNow];
	}

	return SecondTextureParams;
}

void layer::Obj::SetPosition(const mm::Vec2& InPosition)
{
	PendingTransform_Dbl[layer::DblNext].Position = InPosition;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_Position);
}

void layer::Obj::SetScale(const mm::Vec2& InScale)
{
	PendingTransform_Dbl[layer::DblNext].Scale = InScale;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_Scale);
}

void layer::Obj::SetRotation(float InRotation)
{
	PendingTransform_Dbl[layer::DblNext].Rotation = InRotation;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_Rotation);
}

void layer::Obj::SetAnchor(const mm::Vec2& InAnchor)
{
	PendingTransform_Dbl[layer::DblNext].Anchor = InAnchor;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_Anchor);
}

void layer::Obj::SetScreenScale(const mm::Vec2& InPivot, float InScale)
{
	PendingTransform_Dbl[layer::DblNext].ScreenPivot = InPivot;
	PendingTransform_Dbl[layer::DblNext].ScreenScale = InScale;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_ScreenScale);
}

void layer::Obj::SetWorldMatrix(const mm::Mat44& InMatrix)
{
	WorldMatrices_Dbl[1 - WorldMatrixDblNow] = InMatrix;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_WorldMatrix);
}

void layer::Obj::SetInitialPositionScale(const mm::Vec2& InPosition, const mm::Vec2& InScale)
{
	if (Type == layer::Type_Font)
	{
		Transform.Position = InPosition;
		PendingTransform_Dbl[0].Position = InPosition;
		PendingTransform_Dbl[1].Position = InPosition;
	}
	else if (ObjFlags.Test(layer::ObjFlag_Number))
	{
		mm::Vec2 Position(InPosition.X + RenderParams.PixelSize.X * InScale.X, InPosition.Y);
		mm::Vec2 Scale(InScale.Y);

		Transform.Position = Position;
		PendingTransform_Dbl[0].Position = Position;
		PendingTransform_Dbl[1].Position = Position;
		Transform.Scale = Scale;
		PendingTransform_Dbl[0].Scale = Scale;
		PendingTransform_Dbl[1].Scale = Scale;
	}
	else
	{
		Transform.Position = InPosition;
		PendingTransform_Dbl[0].Position = InPosition;
		PendingTransform_Dbl[1].Position = InPosition;

		Transform.Scale = InScale;
		PendingTransform_Dbl[0].Scale = InScale;
		PendingTransform_Dbl[1].Scale = InScale;
	}
}

void layer::Obj::SetColorMul(const mm::Col4& InColor)
{
	PendingColor_Dbl[layer::DblNext].Mul = InColor;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_ColorMul);
}

void layer::Obj::SetColorAdd(const mm::Col3& InColor)
{
	PendingColor_Dbl[layer::DblNext].Add = InColor;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_ColorAdd);
}

void layer::Obj::SetDisp(bool bInEnable)
{
	if (bInEnable)
	{
		UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_DispEnable);
		UpdateFlags_Dbl[layer::DblNext].Clear(layer::ObjUpdateFlag_DispDisable);
	}
	else
	{
		UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_DispDisable);
		UpdateFlags_Dbl[layer::DblNext].Clear(layer::ObjUpdateFlag_DispEnable);
	}
}

void layer::Obj::SetPriority(uint16 InPriority)
{
	PendingPriority_Dbl[layer::DblNext] = InPriority;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_Priority);
}

void layer::Obj::SetBlendMode(layer::BlendMode InMode)
{
	PendingBlendMode = InMode;
}

void layer::Obj::SetSamplerType(layer::SamplerType InType)
{
	SamplerType = InType;
}

void layer::Obj::SetCenterMode(layer::CenterMode InMode)
{
	PendingRenderParams_Dbl[layer::DblNext].CenterMode = InMode;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_CenterMode);
}

void layer::Obj::SetPixelSize(const mm::Vec2i16& InSize)
{
	PendingRenderParams_Dbl[layer::DblNext].PixelSize = InSize;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_PixelSize);
}

void layer::Obj::SetMask(layer::ObjTopMask* InMaskObj)
{
	PendingMaskObj = InMaskObj;
}

void layer::Obj::SetSpace(layer::Space InSpace)
{
	Space = InSpace;
}

void layer::Obj::SetRenderGroup(layer::RenderGroup InGroup)
{
	RenderGroup = InGroup;
}

void layer::Obj::SetFlipHor(bool bInFlip)
{
	if (bInFlip)
	{
		UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_FlipHorEnable);
		UpdateFlags_Dbl[layer::DblNext].Clear(layer::ObjUpdateFlag_FlipHorDisable);
	}
	else
	{
		UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_FlipHorDisable);
		UpdateFlags_Dbl[layer::DblNext].Clear(layer::ObjUpdateFlag_FlipHorEnable);
	}
}

void layer::Obj::SetFlipVert(bool bInFlip)
{
	if (bInFlip)
	{
		UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_FlipVertEnable);
		UpdateFlags_Dbl[layer::DblNext].Clear(layer::ObjUpdateFlag_FlipVertDisable);
	}
	else
	{
		UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_FlipVertDisable);
		UpdateFlags_Dbl[layer::DblNext].Clear(layer::ObjUpdateFlag_FlipVertEnable);
	}
}

void layer::Obj::SetDebugName(const char* InName)
{
#if MM_DEBUG
	DebugName = InName;
#endif
}

bool layer::Obj::IsRelease() const
{
	return UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Release);
}

bool layer::Obj::IsDisp() const
{
	return ObjFlags.Test(layer::ObjFlag_Disp);
}

bool layer::Obj::IsRender() const
{
	return not ObjFlags.TestAny(layer::ObjFlag_SkipRender, layer::ObjFlag_Transparent);
}

bool layer::Obj::IsClip() const
{
	if (ClipRect.Right <= 0.0f)
	{
		return true;
	}

	if (ClipRect.Top <= 0.0f)
	{
		return true;
	}

	if (ClipRect.Left >= 1.0f)
	{
		return true;
	}

	if (ClipRect.Bottom >= 1.0f)
	{
		return true;
	}

	return false;
}

mm::Vec2 layer::Obj::GetPosition() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_Position))
	{
		return PendingTransform_Dbl[layer::DblNext].Position;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Position))
	{
		return PendingTransform_Dbl[layer::DblNow].Position;
	}
	else
	{
		return Transform.Position;
	}
}

mm::Vec2 layer::Obj::GetScale() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_Scale))
	{
		return PendingTransform_Dbl[layer::DblNext].Scale;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Scale))
	{
		return PendingTransform_Dbl[layer::DblNow].Scale;
	}
	else
	{
		return Transform.Scale;
	}
}

float layer::Obj::GetRotation() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_Rotation))
	{
		return PendingTransform_Dbl[layer::DblNext].Rotation;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Rotation))
	{
		return PendingTransform_Dbl[layer::DblNow].Rotation;
	}
	else
	{
		return Transform.Rotation;
	}
}

mm::Vec2 layer::Obj::GetAnchor() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_Anchor))
	{
		return PendingTransform_Dbl[layer::DblNext].Anchor;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Anchor))
	{
		return PendingTransform_Dbl[layer::DblNow].Anchor;
	}
	else
	{
		return Transform.Anchor;
	}
}

const mm::Mat44& layer::Obj::GetWorldMatrix() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_WorldMatrix))
	{
		return WorldMatrices_Dbl[1 - WorldMatrixDblNow];
	}
	else
	{
		return WorldMatrices_Dbl[WorldMatrixDblNow];
	}
}

mm::Col4 layer::Obj::GetColorMul() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_ColorMul))
	{
		return PendingColor_Dbl[layer::DblNext].Mul;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ColorMul))
	{
		return PendingColor_Dbl[layer::DblNow].Mul;
	}
	else
	{
		return Color.Mul;
	}
}

mm::Col3 layer::Obj::GetColorAdd() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_ColorAdd))
	{
		return PendingColor_Dbl[layer::DblNext].Add;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_ColorAdd))
	{
		return PendingColor_Dbl[layer::DblNow].Add;
	}
	else
	{
		return Color.Add;
	}
}

uint16 layer::Obj::GetPriority() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_Priority))
	{
		return PendingPriority_Dbl[layer::DblNext];
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_Priority))
	{
		return PendingPriority_Dbl[layer::DblNow];
	}
	else
	{
		return Priority;
	}
}

layer::BlendMode layer::Obj::GetBlendMode() const
{
	return PendingBlendMode;
}

layer::CenterMode layer::Obj::GetCenterMode() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_CenterMode))
	{
		return PendingRenderParams_Dbl[layer::DblNext].CenterMode;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_CenterMode))
	{
		return PendingRenderParams_Dbl[layer::DblNow].CenterMode;
	}
	else
	{
		return RenderParams.CenterMode;
	}
}

mm::Vec2i16 layer::Obj::GetPixelSize() const
{
	if (UpdateFlags_Dbl[layer::DblNext].Test(layer::ObjUpdateFlag_PixelSize))
	{
		return PendingRenderParams_Dbl[layer::DblNext].PixelSize;
	}
	else if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_PixelSize))
	{
		return PendingRenderParams_Dbl[layer::DblNow].PixelSize;
	}
	else
	{
		return RenderParams.PixelSize;
	}
}

layer::RenderGroup layer::Obj::GetRenderGroup(layer::RenderGroup InParentGroup) const
{
	return InParentGroup != layer::RenderGroup_UI ? InParentGroup : RenderGroup;
}
