#pragma once

#include "gf.h"

#include "gmk/Acc.h"

MM_NAMESPACE(gf)

struct GfGmkLocatorParams
{
	gmk::Obj* GmkObj = nullptr;
	bool bCurMap = false;
};

class GfGmkLocator
{
public:
	static bool IsShop(gmk::Obj* InGmkObj);
	static bool IsShopMinstrel(gmk::Obj* InGmkObj);

	GfGmkLocator();
	~GfGmkLocator();
	void Create(const GfGmkLocatorParams& InParams);
	void Dispose();
	gmk::Obj* GetGmkObj() const;
	uint32 GetPositionCount() const;
	mm::Vec3 GetPosition(uint32 InIndex) const;

private:
	GfGmkLocatorParams Params;
	gmk::Acc GmkAcc;
};

MM_NAMESPACE_END()
