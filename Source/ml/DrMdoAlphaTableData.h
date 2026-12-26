#pragma once

#include "ml.h"

#include "grlib/InstanceBuffer2.h"

#include "mm/Bitmap.h"

MM_NAMESPACE(ml)

class DrMdoAlphaTableData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, uint32 InEntryCount);
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoAlphaTableData* Create(mm::PackedBufferBuilder& InBuilder, uint32 InEntryCount);
	static ml::DrMdoAlphaTableData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Update();
	void Update(float InAlpha, const ml::DrMdoLodData* InLodData, const ml::DrMdoPartData* InPartData);
	void SetAlpha(uint32 InIndex, float InAlpha);
	void SetFadingOut(uint32 InIndex, bool bInFadingOut);
	float GetAlpha(uint32 InIndex) const;
	bool IsFadingOut(uint32 InIndex) const;
	grlib::InstanceBuffer2* GetInstanceBuffer();

private:
	const ml::bin::DrMdoAlphaTableEntry* BinEntries = nullptr;
	float* AlphaValues = nullptr;
	uint32 EntryCount = 0;
	mm::Bitmap32 FadingOutBitmap;
	grlib::InstanceBuffer2 InstanceBuffer;
};

MM_NAMESPACE_END()
