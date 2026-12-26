#include "DrMdoLodData.h"

#include "DrMdoLodGroup.h"
#include "DrMdoLodLevel.h"
#include "DrMdoModelBinary.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoLodData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	InBuilder.Reserve<ml::DrMdoLodData>();

	uint32 LevelCount = 1;
	uint32 GroupCount = 1;

	if (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Lod)
	{
		const ml::bin::DrMdoLodData* BinLodData = mm::Mem::Offset<ml::bin::DrMdoLodData>(InBinModelData, InBinModelData->LodDataOffset);

		LevelCount += BinLodData->LevelCount;
		GroupCount += BinLodData->GroupCount;
	}

	InBuilder.Reserve<ml::DrMdoLodLevel>(LevelCount);
	InBuilder.Reserve<ml::DrMdoLodGroup>(GroupCount);
}

ml::DrMdoLodData* ml::DrMdoLodData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	uint32 LevelCount = 1;
	uint32 GroupCount = 1;

	if (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Lod)
	{
		const ml::bin::DrMdoLodData* BinLodData = mm::Mem::Offset<ml::bin::DrMdoLodData>(InBinModelData, InBinModelData->LodDataOffset);

		LevelCount += BinLodData->LevelCount;
		GroupCount += BinLodData->GroupCount;
	}

	ml::DrMdoLodData* LodData = InBuilder.Add<ml::DrMdoLodData>();

	LodData->bReset = true;
	LodData->Levels = InBuilder.AddMany<ml::DrMdoLodLevel>(LevelCount);
	LodData->Groups = InBuilder.AddMany<ml::DrMdoLodGroup>(GroupCount);
	LodData->LevelCount = LevelCount;
	LodData->GroupCount = GroupCount;

	if (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Lod)
	{
		const ml::bin::DrMdoLodData* BinLodData = mm::Mem::Offset<ml::bin::DrMdoLodData>(InBinModelData, InBinModelData->LodDataOffset);

		for (uint32 i = 1; i < LevelCount; ++i)
		{
			const ml::bin::DrMdoLodLevel* BinLevel = mm::Mem::Offset<ml::bin::DrMdoLodLevel>(BinLodData, BinLodData->LevelsOffset, i - 1);

			LodData->Levels[i].Initialize(BinLevel);
		}

		for (uint32 i = 1; i < GroupCount; ++i)
		{
			const ml::bin::DrMdoLodGroup* BinGroup = mm::Mem::Offset<ml::bin::DrMdoLodGroup>(BinLodData, BinLodData->GroupsOffset, i - 1);

			LodData->Groups[i].Initialize(LodData->Levels + BinGroup->FirstLevelIndex + 1, BinGroup->LevelCount, false, false);
		}

		LodData->Groups[0].Initialize(LodData->Levels, 1, true, BinLodData->Flags & ml::bin::DrMdoLodDataFlag_DefaultHighDetail);
	}
	else
	{
		LodData->Groups[0].Initialize(LodData->Levels, 1, true, true);
	}

	return LodData;
}

void ml::DrMdoLodData::Update(ml::DrMdoLodUpdateParams& InUpdateParams)
{
	if (bReset)
	{
		bReset = false;

		InUpdateParams.bReset = true;
	}

	DispBitmap = 0;

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		Groups[i].Update(InUpdateParams, DispBitmap);
	}

	if (GroupCount == 1)
	{
		DispBitmap |= 1;
	}

	bHighDetail = false;

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		if (Groups[i].IsHighDetail())
		{
			bHighDetail = true;

			break;
		}
	}
}

bool ml::DrMdoLodData::IsHighDetail() const
{
	return bHighDetail;
}

uint32 ml::DrMdoLodData::GetDispBitmap() const
{
	return DispBitmap;
}

const ml::DrMdoLodLevel& ml::DrMdoLodData::GetLevel(uint32 InIndex) const
{
	return Levels[InIndex];
}
