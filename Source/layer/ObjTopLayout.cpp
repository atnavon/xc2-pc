#include "ObjTopLayout.h"

#include "AccLayoutBinary.h"
#include "Manager.h"
#include "ObjBinary.h"
#include "ObjManager.h"
#include "ObjTopTex.h"
#include "ObjUtil.h"
#include "RenderManager.h"
#include "SortManager.h"

#include "grlib/Buffer2.h"
#include "grlib/Debug.h"
#include "grlib/State.h"

layer::ObjTopLayout::ObjTopLayout()
	: SortObj(this)
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Layout %p", this);
#endif
	Type = layer::Type_Layout;
	ObjFlags.Set(layer::ObjFlag_Disp);
}

layer::ObjTopLayout::ObjTopLayout(const void* InBinData)
	: SortObj(this)
{
#if MM_DEBUG
	DebugName = mm::Str32::Format("Layout %p", this);
#endif
	Type = layer::Type_Layout;
	ObjFlags.Set(layer::ObjFlag_Disp);

	const layer::bin::Layout* BinLayoutData = mm::Cast<layer::bin::Layout>(InBinData);
	const layer::bin::LayoutSlot* BinSlots = mm::Mem::Offset<layer::bin::LayoutSlot>(BinLayoutData, BinLayoutData->SlotsOffset);
	layer::AccLayoutBinary LayoutBinary(BinLayoutData);

	for (uint32 i = 0; i < BinLayoutData->SlotCount; ++i)
	{
		if (BinSlots[i].Flags & layer::bin::LayoutSlotFlag_Resource)
		{
			const layer::bin::LayoutResourceData* BinResourceData = mm::Mem::Offset<layer::bin::LayoutResourceData>(BinLayoutData, BinLayoutData->ResourceDataOffset);
			const layer::bin::LayoutResource* BinResources = mm::Mem::Offset<layer::bin::LayoutResource>(BinLayoutData, BinResourceData->ResourcesOffset);
			layer::Obj* Obj = layer::ObjManager::CreateStaticObj(mm::Mem::Offset(BinLayoutData, BinResources[BinSlots[i].ResourceIndex].DataOffset));

			LayoutBinary.AttachObj(i, Obj);

			Objs.Add(Obj);
		}
	}

	RenderParams.PixelPos = mm::Vec2i16::Zero;
	RenderParams.PixelSize = mm::Vec2i16::Zero;
}

layer::ObjTopLayout::~ObjTopLayout()
{
}

void layer::ObjTopLayout::InitResources()
{
	for (layer::Obj* Obj : Objs)
	{
		Obj->InitResources();
	}
}

void layer::ObjTopLayout::Update(layer::SortManager& InSortManager, layer::View* InView)
{
	UpdateFirst();

	layer::UpdateInfo UpdateInfo;

	if (ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		UpdateInfo.bRender = false;
		UpdateInfo.Space = Space;
		UpdateInfo.BlendMode = PendingBlendMode;
		UpdateInfo.MaskObj = nullptr;

		UpdateDispOffLayout(UpdateInfo, InView);
	}
	else
	{
		UpdateInfo.bRender = true;
		UpdateInfo.Space = Space;
		UpdateInfo.BlendMode = PendingBlendMode;
		UpdateInfo.WorldMatrix = WorldMatrices_Dbl[WorldMatrixDblNow];
		UpdateInfo.MaskObj = PendingMaskObj;

		layer::ObjUtil::ResetClip(UpdateInfo.ClipRect);

		UpdateSpace(UpdateInfo);
		UpdateBeginLayout(UpdateInfo, InView);

		layer::Matrix FinalMatrix;

		if (Space == layer::Space_World3D)
		{
			FinalMatrix = layer::ObjUtil::CalcLayoutSpace3DTransRotScaleMatrix(Transform);
		}
		else
		{
			FinalMatrix = layer::ObjUtil::CalcLayoutTransRotScaleMatrix(Transform, RenderParams);
		}

		UpdateInfo.Matrix = &FinalMatrix;
		UpdateInfo.Color = &Color;

		UpdateEndLayout(UpdateInfo, InView);

		layer::ObjUtil::ResetClip(ClipRect);
		layer::ObjUtil::CalcLayoutClip(ClipRect, FinalMatrix, RenderParams);

		AddRenderList(InSortManager, true);
	}
}

void layer::ObjTopLayout::UpdateBegin(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	UpdateFirst();

	layer::UpdateInfo ChildUpdateInfo;

	if (not InUpdateInfo.bRender or ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		ObjFlags.Set(layer::ObjFlag_SkipRender);

		ChildUpdateInfo.bRender = false;
		ChildUpdateInfo.MaskObj = nullptr;

		UpdateDispOffLayout(ChildUpdateInfo, InView);
	}
	else
	{
		ChildUpdateInfo.bRender = true;
		layer::ObjUtil::ResetClip(ChildUpdateInfo.ClipRect);

		if (PendingMaskObj)
		{
			ChildUpdateInfo.MaskObj = PendingMaskObj;
		}
		else
		{
			ChildUpdateInfo.MaskObj = InUpdateInfo.MaskObj;
		}

		layer::Space ChildSpace;

		if (InUpdateInfo.Space != layer::Space_Screen2D)
		{
			ChildSpace = InUpdateInfo.Space;
			ChildUpdateInfo.Space = ChildSpace;
			ChildUpdateInfo.WorldMatrix = mm::Mat44::Mul(WorldMatrices_Dbl[WorldMatrixDblNow], InUpdateInfo.WorldMatrix);
		}
		else
		{
			ChildSpace = Space;
			ChildUpdateInfo.Space = ChildSpace;
			ChildUpdateInfo.WorldMatrix = WorldMatrices_Dbl[WorldMatrixDblNow];
		}

		if (PendingBlendMode != layer::BlendMode_Swf)
		{
			ChildUpdateInfo.BlendMode = PendingBlendMode;
		}
		else
		{
			ChildUpdateInfo.BlendMode = InUpdateInfo.BlendMode;
		}

		UpdateSpace(ChildUpdateInfo);
		UpdateBeginLayout(ChildUpdateInfo, InView);

		if (ChildSpace == layer::Space_World3D)
		{
			Matrix = layer::ObjUtil::CalcLayoutSpace3DTransRotScaleMatrix(Transform);
		}
		else
		{
			Matrix = layer::ObjUtil::CalcLayoutTransRotScaleMatrix(Transform, RenderParams);
		}

		layer::ObjUtil::CalcLayoutClip(InUpdateInfo.ClipRect, Matrix, RenderParams);
	}
}

void layer::ObjTopLayout::UpdateEnd(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	if (ObjFlags.Test(layer::ObjFlag_SkipRender))
	{
		return;
	}

	layer::UpdateInfo ChildUpdateInfo;
	layer::Matrix FinalMatrix = layer::ObjUtil::CombineMatrix(Matrix, *InUpdateInfo.Matrix);
	layer::Color FinalColor = layer::ObjUtil::CombineColor(Color, *InUpdateInfo.Color);

	ChildUpdateInfo.bRender = true;
	ChildUpdateInfo.Matrix = &FinalMatrix;
	ChildUpdateInfo.Color = &FinalColor;
	ChildUpdateInfo.BlendMode = PendingBlendMode;

	if (PendingMaskObj)
	{
		ChildUpdateInfo.MaskObj = PendingMaskObj;
	}
	else
	{
		ChildUpdateInfo.MaskObj = InUpdateInfo.MaskObj;
	}

	UpdateEndLayout(ChildUpdateInfo, InView);

	layer::ObjUtil::ResetClip(ClipRect);
	layer::ObjUtil::CalcLayoutClip(ClipRect, FinalMatrix, RenderParams);
}

void layer::ObjTopLayout::Render()
{
#if MM_DEBUG
	GRL_DRAW_SCOPE(DebugName);
#endif

	if (SortManager)
	{
		SortManager->Render();
	}

	if (RenderTarget.Flags.TestAll(layer::LayoutRenderTargetFlag_Active, layer::LayoutRenderTargetFlag_Enable))
	{
		layer::RenderManager& RenderManager = layer::Manager::Get().GetRenderManager();

		RenderManager.SetMaskOff();

		if (RenderTarget.TexObj->IsRender())
		{
			RenderTarget.TexObj->Render();
		}
	}
}

void layer::ObjTopLayout::AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D)
{
	if (not IsRender())
	{
		return;
	}

	layer::ObjManager& ObjManager = layer::Manager::Get().GetObjManager();
	layer::SortManager* ChildSortManager = &InSortManager;
	layer::RenderGroup ParentRenderGroup = InSortManager.GetRenderGroup();
	bool bChildAllow3D = false;

	if (SortManager)
	{
		ChildSortManager = SortManager;
		bChildAllow3D = bInAllow3D and not ObjFlags.Test(layer::ObjFlag_Space3D);

		SortManager->BeginUpdate();
	}

	ChildSortManager->SetRenderGroup(GetRenderGroup(ParentRenderGroup));

	for (layer::Obj* Obj : Objs)
	{
		Obj->AddRenderList(*ChildSortManager, bChildAllow3D);
	}

	InSortManager.SetRenderGroup(ParentRenderGroup);

	if (SortManager)
	{
		SortManager->EndUpdate();
	}
	else if (not RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		return;
	}

	if (bInAllow3D and ObjFlags.Test(layer::ObjFlag_Space3D))
	{
		ObjManager.GetSortManager().AddObj3D(&SortObj, ViewDistance);
	}
	else if (not IsClip())
	{
		InSortManager.AddObj2D(&SortObj, Priority);
	}
}

layer::RenderGroups layer::ObjTopLayout::GetRenderGroups(layer::RenderGroup InParentGroup) const
{
	layer::RenderGroups Groups;

	if (SortManager)
	{
		Groups = SortManager->GetRenderGroups();
	}

	if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		Groups.Set(GetRenderGroup(InParentGroup));
	}

	return Groups;
}

void layer::ObjTopLayout::UpdateFirst()
{
	UpdateAddObjs();
	UpdatePriorityTable();
	UpdateControlSpeed();
	UpdateTransform();
	UpdateAnimation();
}

void layer::ObjTopLayout::UpdateBeginLayout(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	layer::ObjManager& ObjManager = layer::Manager::Get().GetObjManager();

	for (auto Iter = Objs.Iter(); Iter; ++Iter)
	{
		layer::Obj* Obj = *Iter;

		if (Obj->IsRelease())
		{
			Iter.RemoveCurrent();

			ObjManager.AddDeleteObj(Obj);
		}
		else
		{
			Obj->UpdateBegin(InUpdateInfo, InView);
		}
	}

	if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		RenderTarget.TexObj->UpdateBegin(InUpdateInfo, InView);
	}

	if (InUpdateInfo.ClipRect.Right == layer::CLIP_MIN)
	{
		RenderParams.PixelPos = mm::Vec2i16::Zero;
		RenderParams.PixelSize = mm::Vec2i16::Zero;
	}
	else
	{
		mm::Vec2 InternalScreenSize = layer::Manager::Get().GetRenderManager().GetInternalScreenSize();

		RenderParams.PixelPos.X = mm::Math::Clamp(mm::Math::Trunc(InUpdateInfo.ClipRect.Left * InternalScreenSize.X), INT16_MIN / 2, INT16_MAX / 2);
		RenderParams.PixelPos.Y = mm::Math::Clamp(mm::Math::Trunc(InUpdateInfo.ClipRect.Bottom * InternalScreenSize.Y), INT16_MIN / 2, INT16_MAX / 2);
		RenderParams.PixelSize.X = mm::Math::Clamp(mm::Math::Trunc(InUpdateInfo.ClipRect.Right * InternalScreenSize.X), INT16_MIN / 2, INT16_MAX / 2) - RenderParams.PixelPos.X;
		RenderParams.PixelSize.Y = mm::Math::Clamp(mm::Math::Trunc(InUpdateInfo.ClipRect.Top * InternalScreenSize.Y), INT16_MIN / 2, INT16_MAX / 2) - RenderParams.PixelPos.Y;
	}

	if (AnchorMode == layer::LayoutAnchorMode_Auto)
	{
		if (mm::Math::Abs(InUpdateInfo.ClipRect.Right) >= 0.001f)
		{
			Transform.Anchor.X = InUpdateInfo.ClipRect.Left / InUpdateInfo.ClipRect.Right;
		}
		else
		{
			Transform.Anchor.X = 0.0f;
		}

		if (mm::Math::Abs(InUpdateInfo.ClipRect.Top) >= 0.001f)
		{
			Transform.Anchor.Y = InUpdateInfo.ClipRect.Bottom / InUpdateInfo.ClipRect.Top;
		}
		else
		{
			Transform.Anchor.Y = 0.0f;
		}
	}
	else if (AnchorMode == layer::LayoutAnchorMode_AutoCenter)
	{
		if (mm::Math::Abs(InUpdateInfo.ClipRect.Right) >= 0.001f)
		{
			Transform.Anchor.X = (InUpdateInfo.ClipRect.Left / InUpdateInfo.ClipRect.Right) + ((1.0f - (InUpdateInfo.ClipRect.Left / InUpdateInfo.ClipRect.Right)) * 0.5f);
		}
		else
		{
			Transform.Anchor.X = 0.0f;
		}

		if (mm::Math::Abs(InUpdateInfo.ClipRect.Top) >= 0.001f)
		{
			Transform.Anchor.Y = (InUpdateInfo.ClipRect.Bottom / InUpdateInfo.ClipRect.Top) + ((1.0f - (InUpdateInfo.ClipRect.Bottom / InUpdateInfo.ClipRect.Top)) * 0.5f);
		}
		else
		{
			Transform.Anchor.Y = 0.0f;
		}
	}
}

void layer::ObjTopLayout::UpdateEndLayout(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	layer::View* LayoutView = InView;

	mm::SafeDelete(Mem_Graphics, PendingDeleteViewportUniformBlock);

	if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		layer::ObjUtil::CalcLayoutView(View, ViewportUniformBlock, RenderTarget.Viewport, InUpdateInfo.Matrix);

		View.RenderTarget = RenderTarget.ColorTarget;
		View.ClearColor = RenderTarget.ClearColor;
		View.Flags.Clear();

		LayoutView = &View;
	}
	else if (ObjFlags.Test(layer::ObjFlag_Viewport))
	{
		layer::ObjUtil::CalcLayoutView(View, ViewportUniformBlock, Viewport, InUpdateInfo.Matrix);

		View.RenderTarget = nullptr;
		View.Flags.Clear();

		LayoutView = &View;
	}
	else
	{
		PendingDeleteViewportUniformBlock = ViewportUniformBlock;
		ViewportUniformBlock = nullptr;
	}

	for (layer::Obj* Obj : Objs)
	{
		Obj->UpdateEnd(InUpdateInfo, LayoutView);
	}

	if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		RenderTarget.TexObj->UpdateEnd(InUpdateInfo, InView);
	}
}

void layer::ObjTopLayout::UpdateDispOffLayout(layer::UpdateInfo& InUpdateInfo, layer::View* InView)
{
	layer::ObjManager& ObjManager = layer::Manager::Get().GetObjManager();

	for (auto Iter = Objs.Iter(); Iter; ++Iter)
	{
		layer::Obj* Obj = *Iter;

		if (Obj->IsRelease())
		{
			Iter.RemoveCurrent();

			ObjManager.AddDeleteObj(Obj);
		}
		else
		{
			Obj->UpdateBegin(InUpdateInfo, InView);
		}
	}

	if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		RenderTarget.TexObj->UpdateBegin(InUpdateInfo, InView);
	}
}

void layer::ObjTopLayout::UpdateSpace(const layer::UpdateInfo& InUpdateInfo)
{
	if (InUpdateInfo.Space == layer::Space_World3D)
	{
		layer::ObjUtil::CalcSpace3DDepth(ViewDistance, Depth, InUpdateInfo.WorldMatrix);

		ObjFlags.Set(layer::ObjFlag_Space3D);
		ObjFlags.Set(layer::ObjFlag_WorldSpace);
	}
	else if (InUpdateInfo.Space == layer::Space_Screen3D)
	{
		layer::ObjUtil::CalcSpace3DDepth(ViewDistance, Depth, InUpdateInfo.WorldMatrix);

		ObjFlags.Set(layer::ObjFlag_Space3D);
	}
	else
	{
		Depth = 0.0f;
	}
}

void layer::ObjTopLayout::SetAnchorMode(layer::LayoutAnchorMode InMode)
{
	AnchorMode = InMode;
}

void layer::ObjTopLayout::SetViewport(const mm::Recti16 InRect)
{
	Viewport.X = InRect.X;
	Viewport.Y = InRect.Y;
	Viewport.Width = InRect.Width;
	Viewport.Height = InRect.Height;
}

void layer::ObjTopLayout::SetViewportMode(bool bInEnable)
{
	if (bInEnable)
	{
		ObjFlags.Set(layer::ObjFlag_Viewport);
	}
	else
	{
		ObjFlags.Clear(layer::ObjFlag_Viewport);
	}
}

layer::LayoutAnchorMode layer::ObjTopLayout::GetAnchorMode() const
{
	return AnchorMode;
}
