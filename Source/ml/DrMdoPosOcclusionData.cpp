#include "DrMdoPosOcclusionData.h"

#include "DrMdoModelBinary.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoPosOcclusionData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Occlusion))
	{
		return;
	}

	InBuilder.Reserve<ml::DrMdoPosOcclusionData>();
}

ml::DrMdoPosOcclusionData* ml::DrMdoPosOcclusionData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Occlusion))
	{
		return nullptr;
	}

	const ml::bin::DrMdoBillboardOcclusionData* BinOcclusionData = mm::Mem::Offset<ml::bin::DrMdoBillboardOcclusionData>(InBinModelData, InBinModelData->BillboardOcclusionDataOffset);

	ml::DrMdoPosOcclusionData* OcclusionData = InBuilder.Add<ml::DrMdoPosOcclusionData>();

	OcclusionData->BinVolumes = mm::Mem::Offset<ml::bin::DrMdoOcclusionVolume>(InBinModelData, BinOcclusionData->OcclusionVolumesOffset);
	OcclusionData->VolumeCount = BinOcclusionData->OcclusionVolumeCount;

	return OcclusionData;
}

const ml::bin::DrMdoOcclusionVolume* ml::DrMdoPosOcclusionData::GetBinVolume(uint32 InIndex) const
{
	MM_ASSERT(InIndex < VolumeCount);

	return &BinVolumes[InIndex];
}

void ml::DrMdoPosOcclusionData::SetEtcBufferIndex(uint32 InIndex)
{
	EtcBufferIndex = InIndex;
}

uint32 ml::DrMdoPosOcclusionData::GetEtcBufferIndex() const
{
	return EtcBufferIndex;
}
