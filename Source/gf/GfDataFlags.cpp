#include "GfDataFlags.h"

#include "GfDataManager.h"
#include "GfEventManager.h"
#include "GfSaveData.h"

void GfDataFlags::Clear()
{
	GfGameData& GameData = GfDataManager::GetGameData();

	mm::Mem::ZeroN(&GameData.Flags, 1);
}

void GfDataFlags::SetSize(uint32 InSize, uint32 InIndex, uint32 InValue)
{
	uint32 PrevValue = GetSize(InSize, InIndex);

	SetSize(GfDataManager::GetGameData().Flags, InSize, InIndex, InValue);

	if (InSize == 16 and InIndex == GfFlag16_Scenario)
	{
		GfEventManager::CallScenarioFlagChange(InValue, PrevValue);
	}
}

void GfDataFlags::SetSize(GfFlagsData& InFlagsData, uint32 InSize, uint32 InIndex, uint32 InValue)
{
	switch (InSize)
	{
		case 1:
		{
			uint32 Word = InIndex >> 5;
			uint32 Mask = 0x1;
			uint32 Shift = 1 * (InIndex & 0x1F);

			MM_ASSERT((InValue & Mask) == InValue);

			InFlagsData.Flags1[Word] = (InFlagsData.Flags1[Word] & ~(Mask << Shift)) | (InValue << Shift);

			break;
		}
		case 2:
		{
			uint32 Word = InIndex >> 4;
			uint32 Mask = 0x3;
			uint32 Shift = 2 * (InIndex & 0xF);

			MM_ASSERT((InValue & Mask) == InValue);

			InFlagsData.Flags2[Word] = (InFlagsData.Flags2[Word] & ~(Mask << Shift)) | (InValue << Shift);

			break;
		}
		case 4:
		{
			uint32 Word = InIndex >> 3;
			uint32 Mask = 0xF;
			uint32 Shift = 4 * (InIndex & 0x7);

			MM_ASSERT((InValue & Mask) == InValue);

			InFlagsData.Flags4[Word] = (InFlagsData.Flags4[Word] & ~(Mask << Shift)) | (InValue << Shift);

			break;
		}
		case 8:
		{
			MM_ASSERT((InValue & UINT8_MAX) == InValue);

			InFlagsData.Flags8[InIndex] = InValue;

			break;
		}
		case 16:
		{
			MM_ASSERT((InValue & UINT16_MAX) == InValue);

			InFlagsData.Flags16[InIndex] = InValue;

			break;
		}
		case 32:
		{
			MM_ASSERT((InValue & UINT32_MAX) == InValue);

			InFlagsData.Flags32[InIndex] = InValue;

			break;
		}
		default:
		{
			MM_UNREACHABLE();
		}
	}
}

void GfDataFlags::Set(GfFlag1 InFlag, uint8 InValue)
{
	SetSize(1, InFlag, mm::Math::Min(InValue, 1));
}

void GfDataFlags::Set(GfFlag1 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(1, InFlag + InIndex, mm::Math::Min(InValue, 1));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag1 InFlag, uint8 InValue)
{
	SetSize(InFlagsData, 1, InFlag, mm::Math::Min(InValue, 1));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag1 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(InFlagsData, 1, InFlag + InIndex, mm::Math::Min(InValue, 1));
}

void GfDataFlags::Set(GfFlag2 InFlag, uint8 InValue)
{
	SetSize(2, InFlag, mm::Math::Min(InValue, 3));
}

void GfDataFlags::Set(GfFlag2 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(2, InFlag + InIndex, mm::Math::Min(InValue, 3));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag2 InFlag, uint8 InValue)
{
	SetSize(InFlagsData, 2, InFlag, mm::Math::Min(InValue, 3));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag2 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(InFlagsData, 2, InFlag + InIndex, mm::Math::Min(InValue, 3));
}

void GfDataFlags::Set(GfFlag4 InFlag, uint8 InValue)
{
	SetSize(4, InFlag, mm::Math::Min(InValue, 15));
}

void GfDataFlags::Set(GfFlag4 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(4, InFlag + InIndex, mm::Math::Min(InValue, 15));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag4 InFlag, uint8 InValue)
{
	SetSize(InFlagsData, 4, InFlag, mm::Math::Min(InValue, 15));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag4 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(InFlagsData, 4, InFlag + InIndex, mm::Math::Min(InValue, 15));
}

void GfDataFlags::Set(GfFlag8 InFlag, uint8 InValue)
{
	SetSize(8, InFlag, mm::Math::Min(InValue, UINT8_MAX));
}

void GfDataFlags::Set(GfFlag8 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(8, InFlag + InIndex, mm::Math::Min(InValue, UINT8_MAX));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag8 InFlag, uint8 InValue)
{
	SetSize(InFlagsData, 8, InFlag, mm::Math::Min(InValue, UINT8_MAX));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag8 InFlag, uint32 InIndex, uint8 InValue)
{
	SetSize(InFlagsData, 8, InFlag + InIndex, mm::Math::Min(InValue, UINT8_MAX));
}

void GfDataFlags::Set(GfFlag16 InFlag, uint16 InValue)
{
	SetSize(16, InFlag, mm::Math::Min(InValue, UINT16_MAX));
}

void GfDataFlags::Set(GfFlag16 InFlag, uint32 InIndex, uint16 InValue)
{
	SetSize(16, InFlag + InIndex, mm::Math::Min(InValue, UINT16_MAX));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag16 InFlag, uint16 InValue)
{
	SetSize(InFlagsData, 16, InFlag, mm::Math::Min(InValue, UINT16_MAX));
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag16 InFlag, uint32 InIndex, uint16 InValue)
{
	SetSize(InFlagsData, 16, InFlag + InIndex, mm::Math::Min(InValue, UINT16_MAX));
}

void GfDataFlags::Set(GfFlag32 InFlag, uint32 InValue)
{
	SetSize(32, InFlag, InValue);
}

void GfDataFlags::Set(GfFlag32 InFlag, uint32 InIndex, uint32 InValue)
{
	SetSize(32, InFlag + InIndex, InValue);
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InValue)
{
	SetSize(InFlagsData, 32, InFlag, InValue);
}

void GfDataFlags::Set(GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InIndex, uint32 InValue)
{
	SetSize(InFlagsData, 32, InFlag + InIndex, InValue);
}

uint32 GfDataFlags::GetSize(uint32 InSize, uint32 InIndex)
{
	return GetSize(GfDataManager::GetGameData().Flags, InSize, InIndex);
}

uint32 GfDataFlags::GetSize(const GfFlagsData& InFlagsData, uint32 InSize, uint32 InIndex)
{
	switch (InSize)
	{
		case 1:
		{
			uint32 Word = InIndex >> 5;
			uint32 Mask = 0x1;
			uint32 Shift = 1 * (InIndex & 0x1F);

			return (InFlagsData.Flags1[Word] & (Mask << Shift)) >> Shift;
		}
		case 2:
		{
			uint32 Word = InIndex >> 4;
			uint32 Mask = 0x3;
			uint32 Shift = 2 * (InIndex & 0xF);

			return (InFlagsData.Flags2[Word] & (Mask << Shift)) >> Shift;
		}
		case 4:
		{
			uint32 Word = InIndex >> 3;
			uint32 Mask = 0xF;
			uint32 Shift = 4 * (InIndex & 0x7);

			return (InFlagsData.Flags4[Word] & (Mask << Shift)) >> Shift;
		}
		case 8:
		{
			return InFlagsData.Flags8[InIndex];
		}
		case 16:
		{
			return InFlagsData.Flags16[InIndex];
		}
		case 32:
		{
			return InFlagsData.Flags32[InIndex];
		}
	}

	MM_UNREACHABLE();
}

uint8 GfDataFlags::Get(GfFlag1 InFlag)
{
	return GetSize(1, InFlag);
}

uint8 GfDataFlags::Get(GfFlag1 InFlag, uint32 InIndex)
{
	return GetSize(1, InFlag + InIndex);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag1 InFlag)
{
	return GetSize(InFlagsData, 1, InFlag);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag1 InFlag, uint32 InIndex)
{
	return GetSize(InFlagsData, 1, InFlag + InIndex);
}

uint8 GfDataFlags::Get(GfFlag2 InFlag)
{
	return GetSize(2, InFlag);
}

uint8 GfDataFlags::Get(GfFlag2 InFlag, uint32 InIndex)
{
	return GetSize(2, InFlag + InIndex);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag2 InFlag)
{
	return GetSize(InFlagsData, 2, InFlag);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag2 InFlag, uint32 InIndex)
{
	return GetSize(InFlagsData, 2, InFlag + InIndex);
}

uint8 GfDataFlags::Get(GfFlag4 InFlag)
{
	return GetSize(4, InFlag);
}

uint8 GfDataFlags::Get(GfFlag4 InFlag, uint32 InIndex)
{
	return GetSize(4, InFlag + InIndex);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag4 InFlag)
{
	return GetSize(InFlagsData, 4, InFlag);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag4 InFlag, uint32 InIndex)
{
	return GetSize(InFlagsData, 4, InFlag + InIndex);
}

uint8 GfDataFlags::Get(GfFlag8 InFlag)
{
	return GetSize(8, InFlag);
}

uint8 GfDataFlags::Get(GfFlag8 InFlag, uint32 InIndex)
{
	return GetSize(8, InFlag + InIndex);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag8 InFlag)
{
	return GetSize(InFlagsData, 8, InFlag);
}

uint8 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag8 InFlag, uint32 InIndex)
{
	return GetSize(InFlagsData, 8, InFlag + InIndex);
}

uint16 GfDataFlags::Get(GfFlag16 InFlag)
{
	return GetSize(16, InFlag);
}

uint16 GfDataFlags::Get(GfFlag16 InFlag, uint32 InIndex)
{
	return GetSize(16, InFlag + InIndex);
}

uint16 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag16 InFlag)
{
	return GetSize(InFlagsData, 16, InFlag);
}

uint16 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag16 InFlag, uint32 InIndex)
{
	return GetSize(InFlagsData, 16, InFlag + InIndex);
}

uint32 GfDataFlags::Get(GfFlag32 InFlag)
{
	return GetSize(32, InFlag);
}

uint32 GfDataFlags::Get(GfFlag32 InFlag, uint32 InIndex)
{
	return GetSize(32, InFlag + InIndex);
}

uint32 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag32 InFlag)
{
	return GetSize(InFlagsData, 32, InFlag);
}

uint32 GfDataFlags::Get(const GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InIndex)
{
	return GetSize(InFlagsData, 32, InFlag + InIndex);
}

void GfDataFlags::Add(GfFlag2 InFlag, int32 InValue)
{
	Set(InFlag, mm::Math::Clamp(Get(InFlag) + InValue, 0, 3));
}

void GfDataFlags::Add(GfFlag2 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlag, InIndex, mm::Math::Clamp(Get(InFlag, InIndex) + InValue, 0, 3));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag2 InFlag, int32 InValue)
{
	Set(InFlagsData, InFlag, mm::Math::Clamp(Get(InFlagsData, InFlag) + InValue, 0, 3));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag2 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlagsData, InFlag, InIndex, mm::Math::Clamp(Get(InFlagsData, InFlag, InIndex) + InValue, 0, 3));
}

void GfDataFlags::Add(GfFlag4 InFlag, int32 InValue)
{
	Set(InFlag, mm::Math::Clamp(Get(InFlag) + InValue, 0, 15));
}

void GfDataFlags::Add(GfFlag4 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlag, InIndex, mm::Math::Clamp(Get(InFlag, InIndex) + InValue, 0, 15));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag4 InFlag, int32 InValue)
{
	Set(InFlagsData, InFlag, mm::Math::Clamp(Get(InFlagsData, InFlag) + InValue, 0, 15));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag4 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlagsData, InFlag, InIndex, mm::Math::Clamp(Get(InFlagsData, InFlag, InIndex) + InValue, 0, 15));
}

void GfDataFlags::Add(GfFlag8 InFlag, int32 InValue)
{
	Set(InFlag, mm::Math::Clamp(Get(InFlag) + InValue, 0, UINT8_MAX));
}

void GfDataFlags::Add(GfFlag8 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlag, InIndex, mm::Math::Clamp(Get(InFlag, InIndex) + InValue, 0, UINT8_MAX));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag8 InFlag, int32 InValue)
{
	Set(InFlagsData, InFlag, mm::Math::Clamp(Get(InFlagsData, InFlag) + InValue, 0, UINT8_MAX));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag8 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlagsData, InFlag, InIndex, mm::Math::Clamp(Get(InFlagsData, InFlag, InIndex) + InValue, 0, UINT8_MAX));
}

void GfDataFlags::Add(GfFlag16 InFlag, int32 InValue)
{
	Set(InFlag, mm::Math::Clamp(Get(InFlag) + InValue, 0, UINT16_MAX));
}

void GfDataFlags::Add(GfFlag16 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlag, InIndex, mm::Math::Clamp(Get(InFlag, InIndex) + InValue, 0, UINT16_MAX));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag16 InFlag, int32 InValue)
{
	Set(InFlagsData, InFlag, mm::Math::Clamp(Get(InFlagsData, InFlag) + InValue, 0, UINT16_MAX));
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag16 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlagsData, InFlag, InIndex, mm::Math::Clamp(Get(InFlagsData, InFlag, InIndex) + InValue, 0, UINT16_MAX));
}

void GfDataFlags::Add(GfFlag32 InFlag, int32 InValue)
{
	Set(InFlag, Get(InFlag) + InValue);
}

void GfDataFlags::Add(GfFlag32 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlag, InIndex, Get(InFlag, InIndex) + InValue);
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag32 InFlag, int32 InValue)
{
	Set(InFlagsData, InFlag, Get(InFlagsData, InFlag) + InValue);
}

void GfDataFlags::Add(GfFlagsData& InFlagsData, GfFlag32 InFlag, uint32 InIndex, int32 InValue)
{
	Set(InFlagsData, InFlag, InIndex, Get(InFlagsData, InFlag, InIndex) + InValue);
}

GfDataFlags::GfDataFlags()
{
}

GfDataFlags::~GfDataFlags()
{
}
