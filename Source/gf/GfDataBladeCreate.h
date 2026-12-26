#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataBladeCreate : public mm::NoInstance
{
public:
	static void SetAppearType(uint8 InType);
	static uint32 GetAppearType();
	static uint32 GetAssureCount();
	static uint32 GetAssurePoint();
	static void AddAssureCount();
	static void ResetAssureCount();
	static void AddAssurePoint(uint32 InPoint);
	static void ResetAssurePoint();
};

MM_NAMESPACE_END()
