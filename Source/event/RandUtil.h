#pragma once

#include "event.h"

MM_NAMESPACE(event)

class RandUtil : public mm::NoInstance
{
public:
	static uint32 FindRandId(uint32 InTypeId);
	static event::ObjectCharacter* FindCharacter(uint32 InGameObjId);
};

MM_NAMESPACE_END()
