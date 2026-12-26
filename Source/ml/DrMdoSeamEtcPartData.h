#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoSeamEtcPartData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamEtcPartData* InBinData);

	void Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamEtcPartData* InBinData);
	uint32 GetPartCount() const;
	ml::DrMdoSeamEtcPart& GetPart(uint32 InPartIndex);
	const ml::DrMdoSeamEtcPart& GetPart(uint32 InPartIndex) const;

private:
	const ml::bin::DrMdoSeamEtcPartData* BinData = nullptr;
	ml::DrMdoSeamEtcPart* Parts = nullptr;
	uint32 PartCount = 0;
};

MM_NAMESPACE_END()
