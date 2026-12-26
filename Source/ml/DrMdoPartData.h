#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoPartData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoPartData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	uint32 GetPartCount() const;
	uint32 GetPartIndex(const char* InName) const;
	ml::DrMdoPart& GetPart(uint32 InIndex);
	const ml::DrMdoPart& GetPart(uint32 InIndex) const;
	void Update(bool bInCameraOverlap);

private:
	ml::DrMdoPart* Parts = nullptr;
	uint32 PartCount = 0;
};

MM_NAMESPACE_END()
