#include "DrMdoZSortObj.h"

void ml::DrMdoZSortObj::SetupRender()
{
}

void ml::DrMdoZSortObj::RenderDepthPrepass()
{
}

void ml::DrMdoZSortObj::RenderThicknessFirst()
{
}

void ml::DrMdoZSortObj::RenderThicknessSecond()
{
}

void ml::DrMdoZSortObj::RenderOpacity()
{
}

void ml::DrMdoZSortObj::RenderGBufferLast()
{
}

void ml::DrMdoZSortObj::RenderRefraction()
{
}

void ml::DrMdoZSortObj::RenderAlpha()
{
}

void ml::DrMdoZSortObj::RenderSpAlpha()
{
}

ml::DrMdoZSortObj* ml::DrMdoZSortObj::GetPrev() const
{
	return PrevSortObj;
}

ml::DrMdoZSortObj* ml::DrMdoZSortObj::GetNext() const
{
	return NextSortObj;
}

void ml::DrMdoZSortObj::SetNext(ml::DrMdoZSortObj* InSortObj)
{
	NextSortObj = InSortObj;
}

void ml::DrMdoZSortObj::SetPrev(ml::DrMdoZSortObj* InSortObj)
{
	if (this != InSortObj)
	{
		PrevSortObj = InSortObj;
	}
}
