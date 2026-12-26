#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

struct DrDrawCallbackParams
{
};

class IDrDrawCallback
{
public:
	virtual ~IDrDrawCallback() = default;

	virtual void IDrDrawCallback_Begin()
	{
	}

	virtual void IDrDrawCallback_End()
	{
	}

	virtual void IDrDrawCallback_Resize(const ml::DrDrawWorkInfo* InDrawWorkInfo, ml::DrViewResizeState InState)
	{
	}

	virtual void IDrDrawCallback_Update(const ml::DrDrawWorkInfo* InDrawWorkInfo)
	{
	}

	virtual void IDrDrawCallback_RenderOpacity(const ml::DrDrawWorkInfo* InDrawWorkInfo)
	{
	}

	virtual void IDrDrawCallback_RenderAlpha(const ml::DrDrawWorkInfo* InDrawWorkInfo)
	{
	}

	virtual void IDrDrawCallback_RenderLastAlpha(const ml::DrDrawWorkInfo* InDrawWorkInfo)
	{
	}

	virtual void IDrDrawCallback_RenderBlur(const ml::DrDrawWorkInfo* InDrawWorkInfo)
	{
	}

	virtual void IDrDrawCallback_RenderFinal(const ml::DrDrawWorkInfo* InDrawWorkInfo)
	{
	}

	virtual void IDrDrawCallback_RenderUI(const ml::DrDrawWorkInfo* InDrawWorkInfo)
	{
	}
};

MM_NAMESPACE_END()
