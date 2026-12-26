#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfGameUtilCloudSea : public mm::NoInstance
{
public:
	static GfCloudSeaType GetType();
	static void SetType(GfCloudSeaType InType);
	static bool IsEnableChangeInn();
};

MM_NAMESPACE_END()
