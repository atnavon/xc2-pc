#pragma once

#include "btl.h"

#include "ArtsSlotData.h"

#include "mm/InlineBitmap.h"

MM_NAMESPACE(btl)

class ArtsPaletteData : public mm::NoCopy
{
public:
	ArtsPaletteData();
	~ArtsPaletteData();
	void Initialize(GfObjHandle InObjHandle, bool bInBlade);
	void AddAllRecast(float InValue, bool bInPercent);
	bool AddArtsRecast(float InValue, bool bInRate, uint32 InExceptSlotIndex);
	void AddSupportRecast(float InValue, bool bInPercent);
	void SetFightCombo(btl::FightComboType InFightComboType);
	void ResetAllRecast();
	void ResetArtsRecast(bool bInStart);
	void ResetSpAttackRecast();
	void ResetSupportRecast();
	btl::ArtsSlotData& GetSlot(uint32 InIndex, bool bInAutoAttack = false);
	const btl::ArtsSlotData& GetSlot(uint32 InIndex, bool bInAutoAttack = false) const;
	btl::ArtsSlotData& GetSupportSlot(uint32 InIndex);
	const btl::ArtsSlotData& GetSupportSlot(uint32 InIndex) const;
	void GetHealArtsInfo(float InRecastRateMin, bool& bOutHeal, bool& bOutPotion) const;
	btl::FightComboTypeBitmap GetFightComboBitmap(float InRecastRateMin) const;
	bool IsBlade() const;
	bool IsFightCombo(btl::FightComboType InFightComboType) const;

private:
	GfObjHandle ObjHandle;
	bool bBlade = false;
	btl::ArtsSlotData Slots[btl::ARTS_SLOT_MAX];
	btl::ArtsSlotData AutoAttackSlots[btl::AUTO_ATTACK_MAX];
	btl::ArtsSlotData SupportSlots[btl::ARTS_SUPPORT_SLOT_MAX];
	btl::ArtsSlotData SpAttackSlot;
	btl::FightComboTypeBitmap FightComboBitmap;
};

MM_NAMESPACE_END()
