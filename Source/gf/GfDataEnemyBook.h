#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataEnemyBook : public mm::NoInstance
{
public:
	static void SetAttackFlag(uint32 InArrangeId);
	static void IncDefeatCount(uint32 InArrangeId);
	static void IncDeadCount(uint32 InArrangeId);
	static uint32 GetDefeatCount(uint32 InArrangeId);
};

MM_NAMESPACE_END()
