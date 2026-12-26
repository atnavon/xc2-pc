#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfAssetUtil : public mm::NoInstance
{
public:
	static void DestroyObj(GfAssetHandle InAssetHandle, bool bInDestroyMultiBind);
	static bool IsDestroyObj(GfAssetHandle InAssetHandle);
};

MM_NAMESPACE_END()
