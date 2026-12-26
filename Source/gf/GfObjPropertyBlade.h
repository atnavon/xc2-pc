#pragma once

#include "gf.h"

#include "GfObjProperty.h"
#include "GfObjPropertyCharacter.h"
#include "GfObjPropertyPc.h"

MM_NAMESPACE(gf)

class GfObjPropertyBlade : public GfObjProperty
{
public:
	explicit GfObjPropertyBlade(GfObjHandle InObjHandle);
	~GfObjPropertyBlade();

	uint32 Kizuna = 0;
	float CoolTimeRatio = 0.0f;
	float SpAttackRecastRate = 0.0f;
	uint8 SpAttackLevel = 0;
	bool bFightComboOpportunity = false;
	bool bElementalComboOpportunity = false;

private:
	GfObjPropertyCharacter CharacterStorage;
	GfObjPropertyPc PcStorage;
};

MM_NAMESPACE_END()
