#include "DrCalcClipList.h"

#include "DrCalcClipListBinary.h"
#include "DrCalcClipManager.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrCalcClipList::Reserve(mm::PackedBufferBuilder& InBuilder, const void* InBase, uint32 InOffset)
{
	const ml::bin::DrCalcClipList* BinClipList = mm::Mem::Offset<ml::bin::DrCalcClipList>(InBase, InOffset);

	InBuilder.Reserve<ml::DrCalcClipList>();
	mm::Bitmap32::Reserve(InBuilder, BinClipList->GroupCount);
}

ml::DrCalcClipList* ml::DrCalcClipList::Create(mm::PackedBufferBuilder& InBuilder, const void* InBase, uint32 InOffset)
{
	const ml::bin::DrCalcClipList* BinClipList = mm::Mem::Offset<ml::bin::DrCalcClipList>(InBase, InOffset);
	ml::DrCalcClipList* ClipList = InBuilder.Add<ml::DrCalcClipList>();

	ClipList->BinBase = InBase;
	ClipList->BinGroups = mm::Mem::Offset<ml::bin::DrCalcClipListGroup>(InBase, BinClipList->GroupsOffset);
	ClipList->GroupCount = BinClipList->GroupCount;
	ClipList->GroupsBitmap.Initialize(InBuilder, BinClipList->GroupCount);

	return ClipList;
}

void ml::DrCalcClipList::Update(const ml::DrCalcClipManager& InClipManager)
{
	GroupsBitmap.Clear();

	const mm::Bitmap32& VolumeGroupsBitmap = InClipManager.GetVolumeGroupsBitmap();

	if (VolumeGroupsBitmap.GetCapacity() == 0)
	{
		return;
	}

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		const ml::bin::DrCalcClipListGroup* BinGroup = &BinGroups[i];
		uint16 Priority = 0;
		bool bPass = false;

		for (uint32 j = 0; j < BinGroup->ItemCount; ++j)
		{
			const ml::bin::DrCalcClipListItem* BinItem = mm::Mem::Offset<ml::bin::DrCalcClipListItem>(BinBase, BinGroup->ItemsOffset, j);

			if (Priority > BinItem->Priority)
			{
				break;
			}

			bPass |= BinItem->PassState == 1;

			if (VolumeGroupsBitmap.Test(BinItem->VolumeGroupIndex))
			{
				Priority = BinItem->Priority;
				bPass = BinItem->PassState == 0;
			}
		}

		if (bPass)
		{
			GroupsBitmap.Set(i);
		}
	}
}

bool ml::DrCalcClipList::IsGroupActive(uint32 InIndex) const
{
	return GroupsBitmap.Test(InIndex);
}
