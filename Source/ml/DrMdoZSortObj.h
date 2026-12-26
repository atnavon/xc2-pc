#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoZSortObj : public mm::NoCopy
{
public:
	virtual ~DrMdoZSortObj() = default;
	virtual void SetupRender();
	virtual void RenderDepthPrepass();
	virtual void RenderThicknessFirst();
	virtual void RenderThicknessSecond();
	virtual void RenderOpacity();
	virtual void RenderGBufferLast();
	virtual void RenderRefraction();
	virtual void RenderAlpha();
	virtual void RenderSpAlpha();
	ml::DrMdoZSortObj* GetPrev() const;
	ml::DrMdoZSortObj* GetNext() const;
	void SetNext(ml::DrMdoZSortObj* InSortObj);
	void SetPrev(ml::DrMdoZSortObj* InSortObj);

private:
	ml::DrMdoZSortObj* NextSortObj = nullptr;
	ml::DrMdoZSortObj* PrevSortObj = nullptr;
};

MM_NAMESPACE_END()
