#include "GfDataNanakoori.h"

#include "GfDataFlags.h"
#include "GfFlags.h"

static constexpr uint16 SpecialMissionIds[] = { 197, 198, 199, 208, 209, 210 };
static constexpr uint16 LiveMissionIds[] = { 193, 194, 195, 196, 203, 204, 205, 206, 207 };
static constexpr uint16 LessonMissionIds[] = { 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192 };

uint32 GetMissionFlagIndex(uint32 InMissionId)
{
	uint32 SpecialIndex = mm::Algo::IndexOf(SpecialMissionIds, InMissionId);

	if (SpecialIndex != NO_INDEX)
	{
		return 1 + SpecialIndex;
	}

	uint32 LiveIndex = mm::Algo::IndexOf(LiveMissionIds, InMissionId);

	if (LiveIndex != NO_INDEX)
	{
		return 21 + LiveIndex;
	}

	uint32 LessonIndex = mm::Algo::IndexOf(LessonMissionIds, InMissionId);

	if (LessonIndex != NO_INDEX)
	{
		return 41 + LessonIndex;
	}

	return NO_INDEX;
}

bool GfDataNanakoori::IsMissionComplete(uint32 InMissionId)
{
	uint32 Index = GetMissionFlagIndex(InMissionId);

	if (Index == NO_INDEX)
	{
		return true;
	}

	return GfDataFlags::GetSize(1, Index);
}

void GfDataNanakoori::SetMissionComplete(uint32 InMissionId)
{
	uint32 Index = GetMissionFlagIndex(InMissionId);

	if (Index == NO_INDEX)
	{
		return;
	}

	if (not GfDataFlags::GetSize(1, Index))
	{
		GfDataFlags::SetSize(1, Index, true);
	}
}

uint32 GfDataNanakoori::GetItemForVocalLevelUp()
{
	return GfPreciousItemId_NanakooriVocal;
}

uint32 GfDataNanakoori::GetItemForVisualLevelUp()
{
	return GfPreciousItemId_NanakooriVisual;
}

uint32 GfDataNanakoori::GetItemForSoulLevelUp()
{
	return GfPreciousItemId_NanakooriSoul;
}

uint32 GfDataNanakoori::GetLevelForNanakoori(uint32 InItemCount)
{
	static constexpr uint32 LevelItemCounts[] = { 1, 3, 9, 17, 30, 50, 75, 99 };

	for (uint32 i = 0; i < mm::CountOf(LevelItemCounts); ++i)
	{
		if (InItemCount < LevelItemCounts[i])
		{
			return i + 1;
		}
	}

	return mm::CountOf(LevelItemCounts) + 1;
}

bool GfDataNanakoori::SetVocalLevel(uint32 InLevel)
{
	uint32 PrevLevel = GfDataFlags::Get(GfFlag8_NanakooriVocalLevel);

	GfDataFlags::Set(GfFlag8_NanakooriVocalLevel, InLevel);

	return PrevLevel != InLevel;
}

bool GfDataNanakoori::SetVisualLevel(uint32 InLevel)
{
	uint32 PrevLevel = GfDataFlags::Get(GfFlag8_NanakooriVisualLevel);

	GfDataFlags::Set(GfFlag8_NanakooriVisualLevel, InLevel);

	return PrevLevel != InLevel;
}

bool GfDataNanakoori::SetSoulLevel(uint32 InLevel)
{
	uint32 PrevLevel = GfDataFlags::Get(GfFlag8_NanakooriSoulLevel);

	GfDataFlags::Set(GfFlag8_NanakooriSoulLevel, InLevel);

	return PrevLevel != InLevel;
}

uint32 GfDataNanakoori::GetVocalLevel()
{
	return GfDataFlags::Get(GfFlag8_NanakooriVocalLevel);
}

uint32 GfDataNanakoori::GetVisualLevel()
{
	return GfDataFlags::Get(GfFlag8_NanakooriVisualLevel);
}

uint32 GfDataNanakoori::GetSoulLevel()
{
	return GfDataFlags::Get(GfFlag8_NanakooriSoulLevel);
}

bool GfDataNanakoori::SetFan(uint32 InFan)
{
	uint32 PrevFan = GfDataFlags::Get(GfFlag16_NanakooriFan);

	GfDataFlags::Set(GfFlag16_NanakooriFan, InFan);

	return PrevFan != InFan;
}

uint32 GfDataNanakoori::GetClearMissionForSpecial()
{
	return mm::Algo::CountWhere(SpecialMissionIds, [](uint16 IterMissionId)
	{
		return GfDataNanakoori::IsMissionComplete(IterMissionId);
	});
}

uint32 GfDataNanakoori::GetClearMissionForLive()
{
	return mm::Algo::CountWhere(LiveMissionIds, [](uint16 IterMissionId)
	{
		return GfDataNanakoori::IsMissionComplete(IterMissionId);
	});
}

uint32 GfDataNanakoori::GetClearMissionForLesson()
{
	return mm::Algo::CountWhere(LessonMissionIds, [](uint16 IterMissionId)
	{
		return GfDataNanakoori::IsMissionComplete(IterMissionId);
	});
}
