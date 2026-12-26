#include "DrMdoSeamEtcPartData.h"

#include "DrManager.h"
#include "DrMdoCtlSeamBinary.h"
#include "DrMdoSeamEtcPart.h"

void ml::DrMdoSeamEtcPartData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamEtcPartData* InBinData)
{
	InBuilder.Reserve<ml::DrMdoSeamEtcPart>(InBinData->PartCount);
}

void ml::DrMdoSeamEtcPartData::Initialize(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoSeamEtcPartData* InBinData)
{
	MM_ASSERT(InBinData->Version == 1);

	BinData = InBinData;
	PartCount = InBinData->PartCount;
	Parts = InBuilder.AddManyUninitializedFunc<ml::DrMdoSeamEtcPart>(InBinData->PartCount, [InBinData](void* InBuffer, uint16 InIndex)
	{
		const ml::bin::DrMdoSeamEtcPart* BinPart = mm::Mem::Offset<ml::bin::DrMdoSeamEtcPart>(InBinData, InBinData->PartsOffset, InIndex);

		new (InBuffer) ml::DrMdoSeamEtcPart(BinPart);
	});
}

uint32 ml::DrMdoSeamEtcPartData::GetPartCount() const
{
	return PartCount;
}

ml::DrMdoSeamEtcPart& ml::DrMdoSeamEtcPartData::GetPart(uint32 InPartIndex)
{
	MM_ASSERT(BinData);
	MM_ASSERT(InPartIndex < PartCount);

	return Parts[InPartIndex];
}

const ml::DrMdoSeamEtcPart& ml::DrMdoSeamEtcPartData::GetPart(uint32 InPartIndex) const
{
	MM_ASSERT(BinData);
	MM_ASSERT(InPartIndex < PartCount);

	return Parts[InPartIndex];
}
