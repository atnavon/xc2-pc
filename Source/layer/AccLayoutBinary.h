#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccLayoutBinary : public mm::NoCopy
{
public:
	explicit AccLayoutBinary(const void* InBinData);
	uint32 GetSlotCount();
	uint32 GetSlotIndex(const char* InName);
	const char* GetSlotName(uint32 InSlotIndex);
	void GetSlotPositionSize(uint32 InSlotIndex, mm::Vec2& OutPos, mm::Vec2& OutSize);
	void AttachObj(uint32 InSlotIndex, layer::Obj* InObj);

private:
	const layer::bin::Layout* BinData = nullptr;
	const layer::bin::LayoutSlot* BinSlots = nullptr;
	uint32 SlotCount = 0;
};

MM_NAMESPACE_END()
