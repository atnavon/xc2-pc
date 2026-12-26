#pragma once

#include "layer.h"

#include "Obj.h"
#include "SortObj.h"

#include "grlib/Buffer2.h"

MM_NAMESPACE(layer)

class ObjTopTex : public layer::Obj
{
public:
	explicit ObjTopTex(grlib::Texture* InTexture);
	virtual ~ObjTopTex() override;
	virtual void Render() override;
	virtual void UpdateParams(layer::View* InView, const layer::Matrix& InMatrix, const layer::Color& InColor) override;
	virtual void AddRenderList(layer::SortManager& InSortManager, bool bInAllow3D) override;
	void Initialize();

private:
	layer::SortObj SortObj;
	layer::View* View = nullptr;
	grlib::Buffer2 ParamsUniformBlock;
	grlib::Texture* Texture = nullptr;
};

MM_NAMESPACE_END()
