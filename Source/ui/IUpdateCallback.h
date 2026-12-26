#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class IUpdateCallback
{
public:
	virtual ~IUpdateCallback() = default;

	virtual void IUpdateCallback_BeginUpdate(float InDeltaTime)
	{
	}

	virtual void IUpdateCallback_EndUpdate(float InDeltaTime)
	{
	}

	virtual void IUpdateCallback_BeginApply()
	{
	}

	virtual void IUpdateCallback_EndApply()
	{
	}
};

MM_NAMESPACE_END()
