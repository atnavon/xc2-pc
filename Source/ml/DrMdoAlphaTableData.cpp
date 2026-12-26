#include "DrMdoAlphaTableData.h"

#include "DrMdoLodData.h"
#include "DrMdoLodLevel.h"
#include "DrMdoModelBinary.h"
#include "DrMdoPart.h"
#include "DrMdoPartData.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoAlphaTableData::Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InEntryCount)
{
	InBuilder.Reserve<ml::DrMdoAlphaTableData>();
	InBuilder.Reserve<float>(InEntryCount);
	mm::Bitmap32::Reserve(InBuilder, InEntryCount);
}

void ml::DrMdoAlphaTableData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_AlphaTable))
	{
		return;
	}

	const ml::bin::DrMdoAlphaTableData* BinAlphaTableData = mm::Mem::Offset<ml::bin::DrMdoAlphaTableData>(InBinModelData, InBinModelData->AlphaTableDataOffset);

	InBuilder.Reserve<ml::DrMdoAlphaTableData>();
	InBuilder.Reserve<float>(BinAlphaTableData->EntryCount);
	mm::Bitmap32::Reserve(InBuilder, BinAlphaTableData->EntryCount);
}

ml::DrMdoAlphaTableData* ml::DrMdoAlphaTableData::Create(mm::PackedBufferBuilder& InBuilder, uint32 InEntryCount)
{
	ml::DrMdoAlphaTableData* AlphaTableData = InBuilder.Add<ml::DrMdoAlphaTableData>();

	AlphaTableData->BinEntries = nullptr;
	AlphaTableData->EntryCount = InEntryCount;
	AlphaTableData->AlphaValues = InBuilder.AddManyUninitialized<float>(InEntryCount);
	AlphaTableData->FadingOutBitmap.Initialize(InBuilder, InEntryCount);
	AlphaTableData->InstanceBuffer.Initialize(AlphaTableData->EntryCount * sizeof(float), grlib::BufferAccessFlag_Write);

	mm::Mem::SetN(AlphaTableData->AlphaValues, 1.0f, AlphaTableData->EntryCount);

	return AlphaTableData;
}

ml::DrMdoAlphaTableData* ml::DrMdoAlphaTableData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	const ml::bin::DrMdoAlphaTableData* BinAlphaTableData = mm::Mem::Offset<ml::bin::DrMdoAlphaTableData>(InBinModelData, InBinModelData->AlphaTableDataOffset);
	const ml::bin::DrMdoAlphaTableEntry* BinAlphaTableEntries = mm::Mem::Offset<ml::bin::DrMdoAlphaTableEntry>(BinAlphaTableData, BinAlphaTableData->EntriesOffset);

	ml::DrMdoAlphaTableData* AlphaTableData = InBuilder.Add<ml::DrMdoAlphaTableData>();

	AlphaTableData->BinEntries = BinAlphaTableEntries;
	AlphaTableData->EntryCount = BinAlphaTableData->EntryCount;
	AlphaTableData->AlphaValues = InBuilder.AddManyUninitialized<float>(BinAlphaTableData->EntryCount);
	AlphaTableData->FadingOutBitmap.Initialize(InBuilder, BinAlphaTableData->EntryCount);
	AlphaTableData->InstanceBuffer.Initialize(AlphaTableData->EntryCount * sizeof(float), grlib::BufferAccessFlag_Write);
	AlphaTableData->InstanceBuffer.SetDebugName("Alpha table");

	mm::Mem::SetN(AlphaTableData->AlphaValues, 1.0f, AlphaTableData->EntryCount);

	return AlphaTableData;
}

void ml::DrMdoAlphaTableData::Update()
{
	InstanceBuffer.Begin();

	float* InstanceData = mm::Cast<float>(InstanceBuffer.BeginWrite());

	for (uint32 i = 0; i < EntryCount; ++i)
	{
		float Value = AlphaValues[i];

		if (FadingOutBitmap.Test(i))
		{
			Value = 1 - Value;
		}

		*(InstanceData++) = Value;
	}

	InstanceBuffer.EndWrite(EntryCount * sizeof(float));
	InstanceBuffer.Flush();
}

void ml::DrMdoAlphaTableData::Update(float InAlpha, const ml::DrMdoLodData* InLodData, const ml::DrMdoPartData* InPartData)
{
	for (uint32 i = 0; i < EntryCount; ++i)
	{
		const ml::bin::DrMdoAlphaTableEntry* BinEntry = &BinEntries[i];
		const ml::DrMdoLodLevel& LodLevel = InLodData->GetLevel(BinEntry->LodLevel);

		if (LodLevel.IsMainFadingOut())
		{
			FadingOutBitmap.Set(i);
		}
		else
		{
			FadingOutBitmap.Clear(i);
		}

		float AlphaValue = LodLevel.GetAlpha() * InAlpha;

		if (InPartData and BinEntry->PartIndexPlusOne)
		{
			const ml::DrMdoPart& Part = InPartData->GetPart(BinEntry->PartIndexPlusOne - 1);

			if (Part.IsDisp())
			{
				AlphaValue *= Part.GetAlpha();
			}
			else
			{
				AlphaValue = 0;
			}
		}

		AlphaValues[i] = AlphaValue;
	}

	Update();
}

void ml::DrMdoAlphaTableData::SetAlpha(uint32 InIndex, float InAlpha)
{
	MM_ASSERT(InIndex < EntryCount);

	AlphaValues[InIndex] = InAlpha;
}

void ml::DrMdoAlphaTableData::SetFadingOut(uint32 InIndex, bool bInFadingOut)
{
	MM_ASSERT(InIndex < EntryCount);

	if (bInFadingOut)
	{
		FadingOutBitmap.Set(InIndex);
	}
	else
	{
		FadingOutBitmap.Clear(InIndex);
	}
}

float ml::DrMdoAlphaTableData::GetAlpha(uint32 InIndex) const
{
	MM_ASSERT(InIndex < EntryCount);

	return AlphaValues[InIndex];
}

bool ml::DrMdoAlphaTableData::IsFadingOut(uint32 InIndex) const
{
	MM_ASSERT(InIndex < EntryCount);

	return FadingOutBitmap.Test(InIndex);
}

grlib::InstanceBuffer2* ml::DrMdoAlphaTableData::GetInstanceBuffer()
{
	return &InstanceBuffer;
}
