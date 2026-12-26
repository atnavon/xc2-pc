#include "SortObj.h"

#include "Obj.h"

layer::SortObj::SortObj(layer::Obj* InObj)
{
	Obj = InObj;
}

void layer::SortObj::Render()
{
	Obj->Render();
}

void layer::SortObj::UpdateRenderGroups(layer::RenderGroup InParentGroup)
{
	RenderGroups = Obj->GetRenderGroups(InParentGroup);
}

void layer::SortObj::SetNext(layer::SortObj* InSortObj)
{
	NextSortObj = InSortObj;
}

layer::SortObj* layer::SortObj::GetNext()
{
	return NextSortObj;
}

const layer::RenderGroups& layer::SortObj::GetRenderGroups() const
{
	return RenderGroups;
}
