#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfMapNavi : public mm::NoCopy
{
public:
	GfMapNavi();
	~GfMapNavi();
	void Initialize(GfAssetHandle InAssetHandle);
	void Finalize();

private:
	bool bInitialized = false;
};

MM_NAMESPACE_END()
