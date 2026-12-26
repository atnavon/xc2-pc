#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

class ArtsSlotData
{
public:
	ArtsSlotData();
	~ArtsSlotData();
	void Initialize(uint32 InArtsId, uint32 InSlotIndex, float InDamageRate);
	void Reset();
	void SetCharacter(btl::CharacterHandle InCharacterHandle);
	void SetDataType(btl::ArtsDataType InType);
	void SetBaseLevel(uint32 InLevel);
	void SetLevel(uint32 InLevel);
	float AddRecast(float InValue, bool bInRate);
	void SetRecastLock(bool bInEnable);
	void SetRecastRate(float InRate);
	void SetRecast(uint32 InLevel, uint32 InValue);
	void ResetRecast(bool bInStart);
	uint32 GetIndex() const;
	uint32 GetArtsId() const;
	btl::ArtsDataType GetArtsDataType() const;
	const btl::ArtsData& GetArtsData() const;
	uint8 GetBaseLevel() const;
	uint8 GetLevel() const;
	float GetRecastRate() const;
	float GetDamageRate() const;
	bool IsValid() const;
	bool IsRecastReady() const;
	bool IsRecastLock() const;

private:
	uint16 ArtsId = 0;
	uint8 SlotIndex = 0;
	btl::CharacterHandle CharacterHandle;
	btl::ArtsDataType ArtsDataType;
	uint8 BaseLevel = 0;
	uint8 Level = 0;
	bool bRecastLock = false;
	float RecastRate = 0.0f;
	float DamageRate = 1.0f;
	uint16 Recast[btl::ARTS_LEVEL_MAX_WITH_AWAKENING];
};

MM_NAMESPACE_END()
