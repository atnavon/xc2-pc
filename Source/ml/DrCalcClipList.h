#pragma once

#include "ml.h"

#include "mm/Bitmap.h"

MM_NAMESPACE(ml)

class DrCalcClipList : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const void* InBase, uint32 InOffset);
	static ml::DrCalcClipList* Create(mm::PackedBufferBuilder& InBuilder, const void* InBase, uint32 InOffset);
	void Update(const ml::DrCalcClipManager& InClipManager);
	bool IsGroupActive(uint32 InIndex) const;

private:
	const void* BinBase = nullptr;
	const ml::bin::DrCalcClipListGroup* BinGroups = nullptr;
	uint32 GroupCount = 0;
	mm::Bitmap32 GroupsBitmap;
};

MM_NAMESPACE_END()
