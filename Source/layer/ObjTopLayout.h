#pragma once

#include "layer.h"

#include "ObjLayout.h"
#include "SortObj.h"

MM_NAMESPACE(layer)

class ObjTopLayout : public layer::ObjLayout
{
public:
	ObjTopLayout();
	explicit ObjTopLayout(const void* InBinData);
	virtual ~ObjTopLayout() override;
	virtual void InitResources() override;
	virtual void Update(layer::SortManager& InSortManager, layer::View* InView) override;
	virtual void UpdateBegin(layer::UpdateInfo& InUpdateInfo, layer::View* InView) override;
	virtual void UpdateEnd(layer::UpdateInfo& InUpdateInfo, layer::View* InView) override;
	virtual void Render() override;
	virtual void AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D) override;
	virtual layer::RenderGroups GetRenderGroups(layer::RenderGroup InParentGroup) const override;
	void UpdateFirst();
	void UpdateBeginLayout(layer::UpdateInfo& InUpdateInfo, layer::View* InView);
	void UpdateEndLayout(layer::UpdateInfo& InUpdateInfo, layer::View* InView);
	void UpdateDispOffLayout(layer::UpdateInfo& InUpdateInfo, layer::View* InView);
	void UpdateSpace(const layer::UpdateInfo& InUpdateInfo);
	void SetAnchorMode(layer::LayoutAnchorMode InMode);
	void SetViewport(const mm::Recti16 InRect);
	void SetViewportMode(bool bInEnable);
	layer::LayoutAnchorMode GetAnchorMode() const;

private:
	layer::SortObj SortObj;
};

MM_NAMESPACE_END()
