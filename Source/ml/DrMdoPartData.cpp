#include "DrMdoPartData.h"

#include "DrManager.h"
#include "DrMdoModelBinary.h"
#include "DrMdoPart.h"

#include "mm/PackedBufferBuilder.h"

void ml::DrMdoPartData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not InBinModelData->PartCount)
	{
		return;
	}

	InBuilder.Reserve<ml::DrMdoPartData>();
	InBuilder.Reserve<ml::DrMdoPart>(InBinModelData->PartCount);
}

ml::DrMdoPartData* ml::DrMdoPartData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not InBinModelData->PartCount)
	{
		return nullptr;
	}

	ml::DrMdoPartData* PartData = InBuilder.Add<ml::DrMdoPartData>();

	PartData->Parts = InBuilder.AddMany<ml::DrMdoPart>(InBinModelData->PartCount);
	PartData->PartCount = InBinModelData->PartCount;

	const ml::bin::DrMdoModelPart* BinParts = mm::Mem::Offset<ml::bin::DrMdoModelPart>(InBinModelData, InBinModelData->PartsOffset);

	for (uint32 i = 0; i < InBinModelData->PartCount; ++i)
	{
		const ml::bin::DrMdoModelPart* BinPart = &BinParts[i];
		ml::DrMdoPart& Part = PartData->Parts[i];

		Part.SetName(mm::Mem::Offset<char>(InBinModelData, BinPart->NameOffset));
		Part.SetBoneName(mm::Mem::Offset<char>(InBinModelData, BinPart->BoneNameOffset));

		if (BinPart->Flags & ml::bin::DrMdoModelPartFlag_StartDispOff)
		{
			Part.ResetAlpha(0);
		}
		else
		{
			Part.ResetAlpha(1);
		}

		Part.SetVolumeFadeMeshIndex(mm::Flag::ExtractValue(BinPart->Flags, ml::bin::DrMdoModelPartFlag_VolumeFadeMeshMask));

		if (BinPart->Flags & ml::bin::DrMdoModelPartFlag_HideOnCameraOverlap)
		{
			Part.SetHideOnCameraOverlap(true);
		}
	}

	return PartData;
}

uint32 ml::DrMdoPartData::GetPartCount() const
{
	return PartCount;
}

uint32 ml::DrMdoPartData::GetPartIndex(const char* InName) const
{
	for (uint32 i = 0; i < PartCount; ++i)
	{
		if (mm::String::Equals(Parts[i].GetName(), InName))
		{
			return i;
		}
	}

	return NO_INDEX;
}

ml::DrMdoPart& ml::DrMdoPartData::GetPart(uint32 InIndex)
{
	MM_ASSERT(InIndex < PartCount);

	return Parts[InIndex];
}

const ml::DrMdoPart& ml::DrMdoPartData::GetPart(uint32 InIndex) const
{
	MM_ASSERT(InIndex < PartCount);

	return Parts[InIndex];
}

void ml::DrMdoPartData::Update(bool bInCameraOverlap)
{
	for (uint32 i = 0; i < PartCount; ++i)
	{
		Parts[i].Update(bInCameraOverlap);
	}
}
