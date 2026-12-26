#include "LayoutData.h"

#include "Obj.h"

#include "layer/AccLayoutBinary.h"

ui::LayoutData* ui::LayoutData::Create(const void* InBinData, ui::LayoutData* InParentLayoutData)
{
	ui::LayoutData* LayoutData = mm::New<ui::LayoutData>(MM_TAG_ALLOC(ui::Mem_Proc), InBinData);

	LayoutData->ParentLayoutData = InParentLayoutData;

	return LayoutData;
}

ui::LayoutData::LayoutData(const void* InBinData)
	: mm::RefObj(ui::Mem_Proc)
{
	BinData = InBinData;
}

ui::LayoutData::~LayoutData()
{
}

bool ui::LayoutData::AttachObj(const char* InSlotName, ui::Obj* InObj)
{
	layer::AccLayoutBinary LayoutBinaryAcc(BinData);

	uint32 SlotIndex = LayoutBinaryAcc.GetSlotIndex(InSlotName);

	if (SlotIndex == NO_INDEX)
	{
		return ParentLayoutData and ParentLayoutData->AttachObj(InSlotName, InObj);
	}

	if (InObj->GetType() == ui::ObjType_Layout)
	{
		mm::Vec2 Position;
		mm::Vec2 Size;

		LayoutBinaryAcc.GetSlotPositionSize(SlotIndex, Position, Size);

		mm::Vec2i16 PixelSize = InObj->GetPixelSize();

		if (PixelSize.X == 1 or PixelSize.Y == 1)
		{
			InObj->SetPosition(mm::Vec2i16(Position.X, Position.Y));
		}
		else
		{
			InObj->SetPositionCenter(mm::Vec2i16(Position.X + (Size.X * 0.5f), Position.Y + (Size.Y * 0.5f)));
			InObj->SetScale(mm::Vec2(Size.X / PixelSize.X, Size.Y / PixelSize.Y));
		}
	}
	else
	{
		LayoutBinaryAcc.AttachObj(SlotIndex, InObj->GetLayerObj());

		InObj->ImportTransform();

		if (InObj->IsCenter())
		{
			InObj->SetPositionCenter(InObj->GetTransform().GetPosition());
		}
	}

	return true;
}

bool ui::LayoutData::GetSlotRect(const char* InSlotName, mm::Recti16& OutRect)
{
	layer::AccLayoutBinary LayoutBinaryAcc(BinData);

	uint32 SlotIndex = LayoutBinaryAcc.GetSlotIndex(InSlotName);

	if (SlotIndex == NO_INDEX)
	{
		return ParentLayoutData and ParentLayoutData->GetSlotRect(InSlotName, OutRect);
	}

	mm::Vec2 Position;
	mm::Vec2 Size;

	LayoutBinaryAcc.GetSlotPositionSize(SlotIndex, Position, Size);

	OutRect.Pos = mm::Vec2i16(Position.X, Position.Y);
	OutRect.Size = mm::Vec2i16(Size.X, Size.Y);

	return true;
}
