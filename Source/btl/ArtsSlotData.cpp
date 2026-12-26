#include "ArtsSlotData.h"

#include "BattleGlobal.h"
#include "Character.h"
#include "CharacterManager.h"
#include "DataManager.h"

btl::ArtsSlotData::ArtsSlotData()
{
}

btl::ArtsSlotData::~ArtsSlotData()
{
}

void btl::ArtsSlotData::Initialize(uint32 InArtsId, uint32 InSlotIndex, float InDamageRate)
{
	ArtsId = InArtsId;
	RecastRate = 0.0f;
	DamageRate = InDamageRate;
	SlotIndex = InSlotIndex;
}

void btl::ArtsSlotData::Reset()
{
	ArtsId = 0;
	RecastRate = 0.0f;
	DamageRate = 1.0f;
	SlotIndex = 0;
	ArtsDataType = btl::ArtsDataType_Driver;
	BaseLevel = 0;
	Level = 0;
	CharacterHandle = btl::CharacterHandle();
	bRecastLock = false;
}

void btl::ArtsSlotData::SetCharacter(btl::CharacterHandle InCharacterHandle)
{
	CharacterHandle = InCharacterHandle;
}

void btl::ArtsSlotData::SetDataType(btl::ArtsDataType InType)
{
	ArtsDataType = InType;
}

void btl::ArtsSlotData::SetBaseLevel(uint32 InLevel)
{
	BaseLevel = InLevel;
}

void btl::ArtsSlotData::SetLevel(uint32 InLevel)
{
	Level = InLevel;
}

float btl::ArtsSlotData::AddRecast(float InValue, bool bInRate)
{
	if (not ArtsId)
	{
		return 0.0f;
	}

	if (bRecastLock)
	{
		return 0.0f;
	}

	float RecastAdd = 0.0f;

	if (uint32 RecastMax = Recast[mm::Math::Max(Level, 1) - 1])
	{
		if (bInRate)
		{
			RecastAdd = InValue * RecastMax;
		}
		else
		{
			RecastAdd = InValue;
		}

		float RecastCur = RecastRate * RecastMax;
		float RecastNew = RecastCur + RecastAdd;

		if ((RecastCur + RecastAdd) < RecastMax)
		{
			if (RecastNew > 0.0f)
			{
				RecastRate = RecastNew / RecastMax;

				return RecastAdd;
			}
			else
			{
				RecastRate = 0.0f;

				return -RecastCur;
			}
		}

		RecastAdd = RecastMax - RecastCur;

		RecastRate = 1.0;
	}
	else
	{
		RecastAdd = 0.0f;

		RecastRate = 1.0f;
	}

	if (ArtsDataType == btl::ArtsDataType_Driver)
	{
		if (SlotIndex < GF_DRIVER_ARTS_MAX)
		{
			if (btl::Character* Character = btl::CharacterManager::GetCharacter(CharacterHandle))
			{
				if (Character->IsControlCharacter())
				{
					btl::BattleGlobal::Tutorial(btl::TutorialType_DriverArts);
				}
			}
		}
	}
	else if (ArtsDataType == btl::ArtsDataType_Blade)
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(CharacterHandle))
		{
			if (Character->IsControlCharacterGroup())
			{
				btl::BattleGlobal::Tutorial(btl::TutorialType_BladeArts);

				if (SlotIndex == 2)
				{
					btl::BattleGlobal::Tutorial(btl::TutorialType_SpAttack);
				}
			}
		}
	}

	return RecastAdd;
}

void btl::ArtsSlotData::SetRecastLock(bool bInEnable)
{
	bRecastLock = bInEnable;
}

void btl::ArtsSlotData::SetRecastRate(float InRate)
{
	RecastRate = InRate;
}

void btl::ArtsSlotData::SetRecast(uint32 InLevel, uint32 InValue)
{
	MM_ASSERT(InLevel > 0);

	Recast[InLevel - 1] = InValue;
}

void btl::ArtsSlotData::ResetRecast(bool bInStart)
{
	if (not ArtsId)
	{
		return;
	}

	RecastRate = 0.0f;

	if (not bRecastLock and bInStart)
	{
		if (uint32 StartRecast = GetArtsData().GetStartRecast())
		{
			RecastRate = StartRecast / 100.0f;
		}
	}
}

uint32 btl::ArtsSlotData::GetIndex() const
{
	return SlotIndex;
}

uint32 btl::ArtsSlotData::GetArtsId() const
{
	return ArtsId;
}

btl::ArtsDataType btl::ArtsSlotData::GetArtsDataType() const
{
	return ArtsDataType;
}

const btl::ArtsData& btl::ArtsSlotData::GetArtsData() const
{
	return btl::DataManager::GetArtsData(ArtsDataType, ArtsId);
}

uint8 btl::ArtsSlotData::GetBaseLevel() const
{
	return BaseLevel;
}

uint8 btl::ArtsSlotData::GetLevel() const
{
	return Level;
}

float btl::ArtsSlotData::GetRecastRate() const
{
	return RecastRate;
}

float btl::ArtsSlotData::GetDamageRate() const
{
	return DamageRate;
}

bool btl::ArtsSlotData::IsValid() const
{
	return ArtsId != 0;
}

bool btl::ArtsSlotData::IsRecastReady() const
{
	return IsValid() and RecastRate >= 1.0f;
}

bool btl::ArtsSlotData::IsRecastLock() const
{
	return bRecastLock;
}
