#pragma once

#include "gf.h"

#include "GfSingleton.h"
#include "IGfEvent.h"

#include "mm/Vector.h"

MM_NAMESPACE(gf)

struct GfFieldDamageInfo
{
	uint16 ConditionId = 0;
	uint16 AttributeId = 0;
	float Interval = 0.0f;
	uint8 PlayerDamageRate = 0;
	uint8 EnemyDamageRate = 0;
};

class GfFieldDamageManager : public GfSingleton<GfFieldDamageManager>, public IGfEvent
{
public:
	static const GfFieldDamageInfo* FindInfo(uint32 InAttributeId);
	static uint32 CalculateDamage(uint32 InHpMax, uint32 InDamageRate, float InReduceRate);
	static bool ApplyDamage(GfObjHandle InObjHandle, uint32 InDamageRate);

	GfFieldDamageManager();
	virtual ~GfFieldDamageManager() override;
	virtual void IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams) override;

private:
	mm::Vector<GfFieldDamageInfo> Infos;
};

MM_NAMESPACE_END()
