#pragma once

#include "gf.h"

#include "GfComProperty.h"

MM_NAMESPACE(gf)

class GfComPropertyEnemy : public GfComProperty
{
public:
	MM_RTTI_CHILD(GfComPropertyEnemy, GfComProperty);

	GfComPropertyEnemy();
	virtual ~GfComPropertyEnemy() override;
	virtual void Cleanup() override;
	void Setup();
	void Flush();
	void WriteBack();
	bool IsFieldDeadCondMatched() const;
	bool GetWaterHeight(float& OutHeight) const;
	float GetChestHeight() const;
	btl::Character* GetBattleCharacter() const;
	btl::CharacterParameter* GetBattleCharacterParameter() const;

private:
	btl::CharacterHandle BattleCharacterHandle;
	fw::Transform PrevPrevTransform;
	fw::Transform PrevTransform;
	bool bBattle = false;

	friend class GfComBehaviorEnemy;
};

MM_NAMESPACE_END()
