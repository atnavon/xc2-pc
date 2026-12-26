#include "ObjLayout.h"

#include "ObjTopTex.h"
#include "SortManager.h"

#include "grlib/Buffer2.h"
#include "grlib/ColorTarget.h"

layer::ObjLayout::ObjLayout()
{
}

layer::ObjLayout::~ObjLayout()
{
	mm::Delete(Mem_Work, SortManager);

	for (layer::LayoutRenderTarget& IterRenderTarget : PendingAddRenderTargets_Dbl)
	{
		mm::Delete(Mem_Work, IterRenderTarget.TexObj);
		mm::Delete(Mem_Work, IterRenderTarget.ColorTarget);
	}

	mm::Delete(Mem_Work, PendingReleaseRenderTarget.TexObj);
	mm::Delete(Mem_Work, PendingReleaseRenderTarget.ColorTarget);
	mm::Delete(Mem_Work, RenderTarget.TexObj);
	mm::Delete(Mem_Work, RenderTarget.ColorTarget);

	mm::Delete(Mem_Graphics, ViewportUniformBlock);
	mm::Delete(Mem_Graphics, PendingDeleteViewportUniformBlock);
}

void layer::ObjLayout::UpdatePriorityTable()
{
	if (UpdateFlags_Dbl[layer::DblNow].Test(layer::ObjUpdateFlag_NoPriorityTable))
	{
		mm::SafeDelete(Mem_Work, SortManager);

		PriorityTableSize = 0;
		PendingPriorityTableSize_Dbl[layer::DblNow] = 0;
	}
	else
	{
		if (PendingPriorityTableSize_Dbl[layer::DblNow] != 0)
		{
			mm::Delete(Mem_Work, SortManager);

			PriorityTableSize = PendingPriorityTableSize_Dbl[layer::DblNow];
			SortManager = mm::New<layer::SortManager>(MM_TAG_ALLOC(Mem_Work), PriorityTableSize, 0);
			PendingPriorityTableSize_Dbl[layer::DblNow] = 0;
		}

		if (PendingReleaseRenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Release))
		{
			mm::Delete(Mem_Work, PendingReleaseRenderTarget.TexObj);
			mm::Delete(Mem_Work, PendingReleaseRenderTarget.ColorTarget);

			PendingReleaseRenderTarget = layer::LayoutRenderTarget();
		}

		if (PendingAddRenderTargets_Dbl[layer::DblNow].Flags.Test(layer::LayoutRenderTargetFlag_PendingAdd))
		{
			if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
			{
				PendingReleaseRenderTarget = RenderTarget;
				PendingReleaseRenderTarget.Flags.Set(layer::LayoutRenderTargetFlag_Release);
			}

			RenderTarget = PendingAddRenderTargets_Dbl[layer::DblNow];
			PendingAddRenderTargets_Dbl[layer::DblNow] = layer::LayoutRenderTarget();

			RenderTarget.Flags.Clear(layer::LayoutRenderTargetFlag_PendingAdd);
			RenderTarget.Flags.Set(layer::LayoutRenderTargetFlag_Active);
			RenderTarget.ColorTarget->InitializeColorTarget(RenderTarget.Viewport.Width, RenderTarget.Viewport.Height, grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear);
			RenderTarget.TexObj = mm::New<layer::ObjTopTex>(MM_TAG_ALLOC(Mem_Work), RenderTarget.ColorTarget);
		}

		layer::LayoutRenderTargetFlag ReleaseFlag = layer::DblNow == 0 ? layer::LayoutRenderTargetFlag_PendingReleaseEven : layer::LayoutRenderTargetFlag_PendingReleaseOdd;

		if (RenderTarget.Flags.Test(ReleaseFlag))
		{
			PendingReleaseRenderTarget = RenderTarget;
			PendingReleaseRenderTarget.Flags.Set(layer::LayoutRenderTargetFlag_Release);
			RenderTarget = layer::LayoutRenderTarget();
		}
	}
}

void layer::ObjLayout::CreatePriorityTable(uint32 InSize)
{
	PendingPriorityTableSize_Dbl[layer::DblNext] = InSize;
	UpdateFlags_Dbl[layer::DblNext].Clear(layer::ObjUpdateFlag_NoPriorityTable);
}

void layer::ObjLayout::ReleasePriorityTable()
{
	PendingPriorityTableSize_Dbl[layer::DblNext] = 0;
	UpdateFlags_Dbl[layer::DblNext].Set(layer::ObjUpdateFlag_NoPriorityTable);
}

void layer::ObjLayout::CreateRenderTarget(const mm::Recti16& InViewport, const mm::Col4& InClearColor)
{
	layer::LayoutRenderTarget& PendingRenderTarget = PendingAddRenderTargets_Dbl[layer::DblNext];

	mm::SafeDelete(Mem_Work, PendingRenderTarget.TexObj);
	mm::SafeDelete(Mem_Work, PendingRenderTarget.ColorTarget);

	PendingRenderTarget = layer::LayoutRenderTarget();
	PendingRenderTarget.Flags.Set(layer::LayoutRenderTargetFlag_PendingAdd);
	PendingRenderTarget.Flags.Set(layer::LayoutRenderTargetFlag_Enable);
	PendingRenderTarget.Viewport = InViewport;
	PendingRenderTarget.ClearColor = InClearColor;
	PendingRenderTarget.ColorTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(Mem_Work));
}

void layer::ObjLayout::ReleaseRenderTarget()
{
	if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		RenderTarget.Flags.Set(layer::DblNext == 0 ? layer::LayoutRenderTargetFlag_PendingReleaseEven : layer::LayoutRenderTargetFlag_PendingReleaseOdd);
	}
}

void layer::ObjLayout::SetRenderTargetEnable(bool bInEnable)
{
	layer::LayoutRenderTarget* Target = nullptr;

	if (RenderTarget.Flags.Test(layer::LayoutRenderTargetFlag_Active))
	{
		Target = &RenderTarget;
	}
	else if (PendingAddRenderTargets_Dbl[layer::DblNext].Flags.Test(layer::LayoutRenderTargetFlag_PendingAdd))
	{
		Target = &PendingAddRenderTargets_Dbl[layer::DblNext];
	}
	else if (PendingAddRenderTargets_Dbl[layer::DblNow].Flags.Test(layer::LayoutRenderTargetFlag_PendingAdd))
	{
		Target = &PendingAddRenderTargets_Dbl[layer::DblNow];
	}

	if (Target)
	{
		Target->Flags.Set(layer::LayoutRenderTargetFlag_Enable, bInEnable);
	}
}
