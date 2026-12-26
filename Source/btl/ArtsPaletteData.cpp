#include "ArtsPaletteData.h"

#include "ArtsData.h"

btl::ArtsPaletteData::ArtsPaletteData()
{
}

btl::ArtsPaletteData::~ArtsPaletteData()
{
}

void btl::ArtsPaletteData::Initialize(GfObjHandle InObjHandle, bool bInBlade)
{
	ObjHandle = InObjHandle;
	bBlade = bInBlade;
	FightComboBitmap.Clear();
}

void btl::ArtsPaletteData::AddAllRecast(float InValue, bool bInPercent)
{
	AddArtsRecast(InValue, bInPercent, NO_INDEX);
	AddSupportRecast(InValue, bInPercent);
}

bool btl::ArtsPaletteData::AddArtsRecast(float InValue, bool bInRate, uint32 InExceptSlotIndex)
{
	bool bAnyReady = false;

	if (bBlade)
	{
		if (bInRate)
		{
			for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
			{
				btl::ArtsSlotData& Slot = Slots[i];

				if (not Slot.IsValid())
				{
					break;
				}

				if (InValue < 0.0f or not Slot.IsRecastReady())
				{
					Slot.AddRecast(InValue, true);

					bAnyReady = Slot.IsRecastReady();

					break;
				}
			}
		}
		else
		{
			for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
			{
				btl::ArtsSlotData& Slot = Slots[i];

				if (not Slot.IsValid())
				{
					break;
				}

				if (InValue < 0.0f or not Slot.IsRecastReady())
				{
					float AddedValue = Slot.AddRecast(InValue, false);

					bAnyReady |= Slot.IsRecastReady();

					if (InValue == AddedValue or AddedValue == 0.0f)
					{
						break;
					}

					InValue = InValue - AddedValue;
				}
			}
		}
	}
	else
	{
		for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
		{
			if (i != InExceptSlotIndex)
			{
				btl::ArtsSlotData& Slot = Slots[i];

				if (Slot.IsValid() and (InValue < 0.0f or not Slot.IsRecastReady()))
				{
					Slot.AddRecast(InValue, bInRate);

					bAnyReady |= Slot.IsRecastReady();
				}
			}
		}
	}

	return bAnyReady;
}

void btl::ArtsPaletteData::AddSupportRecast(float InValue, bool bInPercent)
{
	for (uint32 i = 0; i < btl::ARTS_SUPPORT_SLOT_MAX; ++i)
	{
		SupportSlots[i].AddRecast(InValue, bInPercent);
	}
}

void btl::ArtsPaletteData::SetFightCombo(btl::FightComboType InFightComboType)
{
	FightComboBitmap.Set(InFightComboType);
}

void btl::ArtsPaletteData::ResetAllRecast()
{
	ResetArtsRecast(false);
	ResetSpAttackRecast();
	ResetSupportRecast();
}

void btl::ArtsPaletteData::ResetArtsRecast(bool bInStart)
{
	for (uint32 i = 0; i < btl::ARTS_SLOT_MAX; ++i)
	{
		Slots[i].ResetRecast(bInStart);
	}
}

void btl::ArtsPaletteData::ResetSpAttackRecast()
{
	SpAttackSlot.ResetRecast(false);
}

void btl::ArtsPaletteData::ResetSupportRecast()
{
	for (uint32 i = 0; i < btl::ARTS_SUPPORT_SLOT_MAX; ++i)
	{
		SupportSlots[i].ResetRecast(false);
	}
}

btl::ArtsSlotData& btl::ArtsPaletteData::GetSlot(uint32 InIndex, bool bInAutoAttack)
{
	if (bInAutoAttack)
	{
		return AutoAttackSlots[InIndex];
	}

	if (InIndex == btl::ARTS_SLOT_BLADE_SP_ATTACK)
	{
		return SpAttackSlot;
	}

	return Slots[InIndex];
}

const btl::ArtsSlotData& btl::ArtsPaletteData::GetSlot(uint32 InIndex, bool bInAutoAttack) const
{
	if (bInAutoAttack)
	{
		return AutoAttackSlots[InIndex];
	}

	if (InIndex == btl::ARTS_SLOT_BLADE_SP_ATTACK)
	{
		return SpAttackSlot;
	}

	return Slots[InIndex];
}

btl::ArtsSlotData& btl::ArtsPaletteData::GetSupportSlot(uint32 InIndex)
{
	return SupportSlots[InIndex];
}

const btl::ArtsSlotData& btl::ArtsPaletteData::GetSupportSlot(uint32 InIndex) const
{
	return SupportSlots[InIndex];
}

void btl::ArtsPaletteData::GetHealArtsInfo(float InRecastRateMin, bool& bOutHeal, bool& bOutPotion) const
{
	bOutHeal = false;
	bOutPotion = false;

	for (uint32 i = 0; i < btl::ARTS_SLOT_MAX + btl::AUTO_ATTACK_MAX; ++i)
	{
		const btl::ArtsSlotData& Slot = i < btl::ARTS_SLOT_MAX ? Slots[i] : AutoAttackSlots[i - btl::ARTS_SLOT_MAX];

		if (not Slot.IsValid() or Slot.GetRecastRate() < InRecastRateMin)
		{
			continue;
		}

		const btl::ArtsData& ArtsData = Slot.GetArtsData();

		if (ArtsData.GetArtsType() == GfArtsType_Heal)
		{
			bOutHeal = true;
			bOutPotion = false;

			return;
		}

		if (not bOutPotion and ArtsData.CheckHealArts(Slot.GetLevel()))
		{
			bOutPotion = true;
		}
	}
}

btl::FightComboTypeBitmap btl::ArtsPaletteData::GetFightComboBitmap(float InRecastRateMin) const
{
	if (InRecastRateMin <= 0.0f)
	{
		return FightComboBitmap;
	}

	btl::FightComboTypeBitmap Bitmap;

	for (uint32 i = 0; i < btl::ARTS_SLOT_MAX + btl::AUTO_ATTACK_MAX; ++i)
	{
		const btl::ArtsSlotData& Slot = i < btl::ARTS_SLOT_MAX ? Slots[i] : AutoAttackSlots[i - btl::ARTS_SLOT_MAX];

		if (not Slot.IsValid() or Slot.GetRecastRate() < InRecastRateMin)
		{
			continue;
		}

		btl::FightComboType FightComboType = Slot.GetArtsData().GetFightCombo();

		if (FightComboType != btl::FightComboType_None)
		{
			Bitmap.Set(FightComboType);
		}
	}

	return Bitmap;
}

bool btl::ArtsPaletteData::IsBlade() const
{
	return bBlade;
}

bool btl::ArtsPaletteData::IsFightCombo(btl::FightComboType InFightComboType) const
{
	return FightComboBitmap.Test(InFightComboType);
}
