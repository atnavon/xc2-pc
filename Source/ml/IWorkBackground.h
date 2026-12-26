#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class IWorkBackground
{
public:
	virtual ~IWorkBackground() = default;
	virtual void IWorkBackground_SetBackground(bool bInBackground) = 0;
};

MM_NAMESPACE_END()
