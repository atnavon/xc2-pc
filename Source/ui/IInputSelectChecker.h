#pragma once

#include "ui.h"

MM_NAMESPACE(ui)

class IInputSelectChecker
{
public:
	virtual ~IInputSelectChecker() = default;

	virtual bool IInputSelectChecker_IsEnableSelect(ui::ObjHandle InObjHandle, int32 InIndex) = 0;
};

MM_NAMESPACE_END()
