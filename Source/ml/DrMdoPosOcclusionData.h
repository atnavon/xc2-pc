#pragma once

#include "ml.h"

MM_NAMESPACE(ml)

class DrMdoPosOcclusionData : public mm::NoCopy
{
public:
	static void Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	static ml::DrMdoPosOcclusionData* Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData);
	const ml::bin::DrMdoOcclusionVolume* GetBinVolume(uint32 InIndex) const;
	void SetEtcBufferIndex(uint32 InIndex);
	uint32 GetEtcBufferIndex() const;

private:
	const ml::bin::DrMdoOcclusionVolume* BinVolumes = nullptr;
	uint32 VolumeCount = 0;
	uint32 EtcBufferIndex = NO_INDEX;
};

MM_NAMESPACE_END()
