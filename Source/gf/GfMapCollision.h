#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfMapCollision : public mm::NoCopy
{
public:
	GfMapCollision();
	~GfMapCollision();
	void Initialize(GfAssetHandle InAssetHandle);
	void Finalize();
	fw::ColiObj* GetCollider();
	bool IsReady() const;

private:
	mm::Ref<fw::ColiObj> ColiObj;
};

MM_NAMESPACE_END()
