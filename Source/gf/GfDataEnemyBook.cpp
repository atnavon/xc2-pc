#include "GfDataEnemyBook.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfDataFlags.h"

void GfDataEnemyBook::SetAttackFlag(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return;
	}

	uint32 BookId = CHR_EnArrange_BookID(InArrangeId);

	if (not BookId)
	{
		return;
	}

	if (GfDataFlags::Get(GfFlag1_EnemyBookAttack_Start, BookId))
	{
		return;
	}

	GfDataFlags::Set(GfFlag1_EnemyBookAttack_Start, BookId, 1);

	for (uint32 i = 0; i < 1000; ++i)
	{
		if (not GfDataFlags::Get(GfFlag16_EnemyBookAttackArrangeId_Start, i))
		{
			GfDataFlags::Set(GfFlag16_EnemyBookAttackArrangeId_Start, i, InArrangeId);

			break;
		}
	}
}

void GfDataEnemyBook::IncDefeatCount(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return;
	}

	uint32 BookId = CHR_EnArrange_BookID(InArrangeId);

	if (not BookId)
	{
		return;
	}

	uint32 DefeatCount = GfDataFlags::Get(GfFlag32_EnemyBookDefeatCount, BookId);

	if (DefeatCount != UINT32_MAX)
	{
		GfDataFlags::Set(GfFlag32_EnemyBookDefeatCount, BookId, DefeatCount + 1);
	}
}

void GfDataEnemyBook::IncDeadCount(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return;
	}

	uint32 BookId = CHR_EnArrange_BookID(InArrangeId);

	if (not BookId)
	{
		return;
	}

	uint32 DeadCount = GfDataFlags::Get(GfFlag32_EnemyBookDeadCount, BookId);

	if (DeadCount != UINT32_MAX)
	{
		GfDataFlags::Set(GfFlag32_EnemyBookDeadCount, BookId, DeadCount + 1);
	}
}

uint32 GfDataEnemyBook::GetDefeatCount(uint32 InArrangeId)
{
	if (not InArrangeId)
	{
		return 0;
	}

	uint32 BookId = CHR_EnArrange_BookID(InArrangeId);

	if (not BookId)
	{
		return 0;
	}

	return GfDataFlags::Get(GfFlag32_EnemyBookDefeatCount, BookId);
}
