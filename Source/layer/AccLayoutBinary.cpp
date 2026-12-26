#include "AccLayoutBinary.h"

#include "Manager.h"
#include "ObjBinary.h"
#include "ObjUtil.h"

layer::AccLayoutBinary::AccLayoutBinary(const void* InBinData)
{
	BinData = mm::Cast<layer::bin::Layout>(InBinData);
	BinSlots = mm::Mem::Offset<layer::bin::LayoutSlot>(BinData, BinData->SlotsOffset);
	SlotCount = BinData->SlotCount;
}

uint32 layer::AccLayoutBinary::GetSlotCount()
{
	return SlotCount;
}

uint32 layer::AccLayoutBinary::GetSlotIndex(const char* InName)
{
	for (uint32 i = 0; i < SlotCount; ++i)
	{
		const layer::bin::LayoutSlot* BinSlot = &BinSlots[i];
		const char* BinName = mm::Mem::Offset<char>(BinData, BinSlot->NameOffset);

		if (mm::String::Equals(BinName, InName))
		{
			return i;
		}
	}

	return NO_INDEX;
}

const char* layer::AccLayoutBinary::GetSlotName(uint32 InSlotIndex)
{
	MM_ASSERT(InSlotIndex < SlotCount);

	const layer::bin::LayoutSlot* BinSlot = &BinSlots[InSlotIndex];

	return mm::Mem::Offset<char>(BinData, BinSlot->NameOffset);
}

void layer::AccLayoutBinary::GetSlotPositionSize(uint32 InSlotIndex, mm::Vec2& OutPos, mm::Vec2& OutSize)
{
	MM_ASSERT(InSlotIndex < SlotCount);

	const layer::bin::LayoutSlot* BinSlot = &BinSlots[InSlotIndex];

	OutPos.X = BinSlot->PixelLeft;
	OutPos.Y = BinSlot->PixelBottom;
	OutSize.X = BinSlot->PixelRight - BinSlot->PixelLeft;
	OutSize.Y = BinSlot->PixelTop - BinSlot->PixelBottom;
}

void layer::AccLayoutBinary::AttachObj(uint32 InSlotIndex, layer::Obj* InObj)
{
	MM_ASSERT(InSlotIndex < SlotCount);

	const layer::bin::LayoutSlot* BinSlot = &BinSlots[InSlotIndex];
	layer::CenterMode CenterMode = InObj->GetCenterMode();
	mm::Vec2i16 PixelSize = InObj->GetPixelSize();
	mm::Vec2 Pos;
	mm::Vec2 Scale;

	Pos.X = BinSlot->PixelLeft;
	Pos.Y = BinSlot->PixelBottom;
	Scale.X = mm::Math::FDiv(BinSlot->PixelRight - BinSlot->PixelLeft, PixelSize.X);
	Scale.Y = mm::Math::FDiv(BinSlot->PixelTop - BinSlot->PixelBottom, PixelSize.Y);

	if (CenterMode == layer::CenterMode_Center)
	{
		Pos.X += mm::Math::Trunc((BinSlot->PixelRight - BinSlot->PixelLeft) * 0.5f);
		Pos.Y += mm::Math::Trunc((BinSlot->PixelTop - BinSlot->PixelBottom) * 0.5f);
	}
	else if (CenterMode == layer::CenterMode_Down)
	{
		Pos.Y = BinSlot->PixelTop;
	}

	InObj->SetInitialPositionScale(Pos, Scale);
}
