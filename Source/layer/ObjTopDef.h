#pragma once

#include "layer.h"

#include "ObjDraw.h"
#include "SortObj.h"

MM_NAMESPACE(layer)

class ObjTopDef : public layer::ObjDraw
{
public:
	explicit ObjTopDef(const void* InBinData);
	virtual ~ObjTopDef() override;
	virtual void InitResources() override;
	virtual void Update(layer::SortManager& InSortManager, layer::View* InView) override;
	virtual void UpdateBegin(layer::UpdateInfo& InUpdateInfo, layer::View* InView) override;
	virtual void UpdateEnd(layer::UpdateInfo& InUpdateInfo, layer::View* InView) override;
	virtual void UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor) override;
	virtual void Render() override;
	virtual void AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D) override;
	void UpdateFirst();
	void CreateDefWork();

private:
	layer::SortObj SortObj;
};

MM_NAMESPACE_END()
