#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

class IScriptEvent
{
public:
	virtual ~IScriptEvent() = default;

	virtual void IScriptEvent_ScriptEvent(uint32 InIndex, fw::ScriptState InState) = 0;
};

MM_NAMESPACE_END()
