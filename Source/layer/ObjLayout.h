#pragma once

#include "layer.h"

#include "ObjList.h"

MM_NAMESPACE(layer)

enum LayoutAnchorMode : uint8
{
	LayoutAnchorMode_None,
	LayoutAnchorMode_Auto,
	LayoutAnchorMode_AutoCenter,
};

enum LayoutRenderTargetFlag : uint8
{
	LayoutRenderTargetFlag_PendingAdd,
	LayoutRenderTargetFlag_Release,
	LayoutRenderTargetFlag_Active,
	LayoutRenderTargetFlag_Enable,
	LayoutRenderTargetFlag_PendingReleaseEven,
	LayoutRenderTargetFlag_PendingReleaseOdd,
	LayoutRenderTargetFlag_COUNT,
};

MM_ENUM_BITMAP(LayoutRenderTargetFlag, LayoutRenderTargetFlags);

struct LayoutRenderTarget
{
	layer::LayoutRenderTargetFlags Flags;
	mm::Recti16 Viewport = mm::Recti16::Zero;
	mm::Col4 ClearColor = mm::Col4::Transparent;
	grlib::ColorTarget* ColorTarget = nullptr;
	layer::ObjTopTex* TexObj = nullptr;
};

class ObjLayout : public layer::ObjList
{
public:
	ObjLayout();
	virtual ~ObjLayout() override;
	void UpdatePriorityTable();
	void CreatePriorityTable(uint32 InSize);
	void ReleasePriorityTable();
	void CreateRenderTarget(const mm::Recti16& InViewport, const mm::Col4& InClearColor);
	void ReleaseRenderTarget();
	void SetRenderTargetEnable(bool bInEnable);

protected:
	layer::LayoutRenderTarget PendingAddRenderTargets_Dbl[2];
	layer::LayoutRenderTarget PendingReleaseRenderTarget;
	layer::LayoutRenderTarget RenderTarget;
	layer::SortManager* SortManager = nullptr;
	uint16 PendingPriorityTableSize_Dbl[2] = {};
	uint16 PriorityTableSize = 0;
	layer::LayoutAnchorMode AnchorMode = layer::LayoutAnchorMode_None;
	mm::Recti16 Viewport = mm::Recti16::Zero;
	layer::View View;
	grlib::Buffer2* ViewportUniformBlock = nullptr;
	grlib::Buffer2* PendingDeleteViewportUniformBlock = nullptr;
};

MM_NAMESPACE_END()
