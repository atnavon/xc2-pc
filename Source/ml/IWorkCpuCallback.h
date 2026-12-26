#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class IWorkCpuCallback
{
public:
	virtual ~IWorkCpuCallback() = default;

	virtual void IWorkCpuCallback_BeginFrame()
	{
	}

	virtual void IWorkCpuCallback_EndFrame()
	{
	}
};

MM_NAMESPACE_END()
