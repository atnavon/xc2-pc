#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataDevelop : public mm::NoInstance
{
public:
	static void SetLevel(uint32 InZoneId, uint32 InLevel);
	static uint32 GetLevel(uint32 InZoneId);
	static void SetPoint(uint32 InZoneId, uint32 InPoint);
	static uint32 GetPoint(uint32 InZoneId);
};

MM_NAMESPACE_END()
