#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoPosBillboardData : public mm::NoCopy
{
public:
	~DrMdoPosBillboardData();
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoPosBillboardData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Finalize();
	void BindUniformBlock(uint32 InGroupIndex, uint32 InLocation);

private:
	grlib::BufferArray1* UniformBlockArray = nullptr;
	const ml::bin::DrMdoBillboardGroup* BinGroups = nullptr;
	const ml::bin::DrMdoBillboard* BinBillboards = nullptr;
	uint32 GroupCount = 0;
	uint32 BillboardCount = 0;
};

MM_NAMESPACE_END()
