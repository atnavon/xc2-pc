#pragma once

#include "gf.h"

#include "GfObjProperty.h"
#include "GfObjPropertyCharacter.h"

#include "mm/InlineVector.h"

MM_NAMESPACE(gf)

enum GfEnemyAttributeFlag : uint8
{
	GfEnemyAttributeFlag_Resistant,
	GfEnemyAttributeFlag_Target,
	GfEnemyAttributeFlag_Burst,
	GfEnemyAttributeFlag_COUNT,
};

MM_ENUM_BITMAP(GfEnemyAttributeFlag, GfEnemyAttributeFlags);

struct GfEnemyAttributeInfo
{
	GfEnemyAttributeFlags Flags;
	uint8 Hp = 0;
};

class GfObjPropertyEnemy : public GfObjProperty
{
public:
	explicit GfObjPropertyEnemy(GfObjHandle InObjHandle);
	~GfObjPropertyEnemy();

	bool bScout = false;
	bool bDead = false;
	bool bAngry = false;
	bool bElementalAwake = false;
	bool bFightComboSuspend = false;
	bool bElementalComboSuspend = false;
	bool bChainAttack = false;
	btl::ArtsDataType ArtsType;
	uint16 ArtsId = 0;
	uint16 ArtsNameId = 0;
	uint16 PartyGmkObjId = 0;
	btl::FightComboType FightComboType = btl::FightComboType_None;
	float FightComboTime = 0.0f;
	btl::ElementalEffectType ElementalEffectType = btl::ElementalEffectType_None;
	uint8 ElementalComboId = 0;
	uint8 ElementalComboStage = 0;
	float ElementalComboTimeRatio = 0.0f;
	GfAttribute WeakAttribute = GfAttribute_None;
	mm::InlineVector<GfAttribute, GfAttribute_COUNT> ChainAttackResistantAttributes;
	GfEnemyAttributeInfo AttributeInfos[GfAttribute_COUNT];

private:
	GfObjPropertyCharacter CharacterStorage;
};

MM_NAMESPACE_END()
