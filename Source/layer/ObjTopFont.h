#pragma once

#include "layer.h"

#include "ObjFont.h"

MM_NAMESPACE(layer)

class ObjTopFont : public layer::ObjFont
{
public:
	ObjTopFont();
	virtual ~ObjTopFont() override;
	virtual void Render() override;
	virtual void UpdateSetup() override;
	virtual void UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor) override;
	virtual void AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D) override;

private:
	layer::View* View = nullptr;
};

MM_NAMESPACE_END()
