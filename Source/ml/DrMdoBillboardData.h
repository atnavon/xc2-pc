#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoBillboardData : public mm::NoCopy
{
public:
	~DrMdoBillboardData();
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoBillboardData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	void Finalize();
	void Update(const mm::Mat44& InWorldMatrix, const mm::Mat44* InNodeMatrices);
	void BindUniformBlock(uint32 InGroupIndex, uint32 InLocation);

private:
	grlib::BufferArray2* UniformBlockArray = nullptr;
	const ml::bin::DrMdoBillboardGroup* BinGroups = nullptr;
	const ml::bin::DrMdoBillboard* BinBillboards = nullptr;
	uint32 GroupCount = 0;
	uint32 BillboardCount = 0;
};

MM_NAMESPACE_END()
