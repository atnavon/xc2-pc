#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

struct GfFieldDamageParams
{
	bool bApplyDamage = true;
};

class GfFieldEnemyDamage
{
public:
	void Create(const GfFieldDamageParams& InParams);
	void Dispose();
	void Update(GfObjHandle InObjHandle, uint32 InDamageId, float InDeltaTime);

private:
	const GfFieldDamageInfo* Info = nullptr;
	uint32 DamageId = NO_INDEX;
	float Elapsed = 0.0f;
	bool bApplyDamage = true;
	bool bEnable = false;
};

MM_NAMESPACE_END()
