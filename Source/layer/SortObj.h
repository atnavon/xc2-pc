#pragma once

#include "layer.h"

#include "Obj.h"

MM_NAMESPACE(layer)

class SortObj : public mm::NoCopy
{
public:
	explicit SortObj(layer::Obj* InObj);
	virtual ~SortObj() = default;
	virtual void Render();
	void UpdateRenderGroups(layer::RenderGroup InParentGroup);
	void SetNext(layer::SortObj* InSortObj);
	layer::SortObj* GetNext();
	const layer::RenderGroups& GetRenderGroups() const;

private:
	layer::SortObj* NextSortObj = nullptr;
	layer::Obj* Obj = nullptr;
	layer::RenderGroups RenderGroups;
};

MM_NAMESPACE_END()
