#include "DrMdoOcclusionData.h"

#include "DrMdoModelBinary.h"
#include "DrOccQueryObjGroup.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferArray.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoOcclusionData::~DrMdoOcclusionData()
{
	Finalize();
}

void ml::DrMdoOcclusionData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Occlusion))
	{
		return;
	}

	const ml::bin::DrMdoBillboardOcclusionData* BinOcclusionData = mm::Mem::Offset<ml::bin::DrMdoBillboardOcclusionData>(InBinModelData, InBinModelData->BillboardOcclusionDataOffset);

	InBuilder.Reserve<ml::DrMdoOcclusionData>();
	InBuilder.Reserve<mm::Mat44>(BinOcclusionData->OcclusionVolumeCount);
	InBuilder.Reserve<float>(BinOcclusionData->OcclusionVolumeCount);
	mm::Bitmap32::Reserve(InBuilder, BinOcclusionData->OcclusionVolumeCount);
	InBuilder.Reserve<grlib::BufferArray2>();
	InBuilder.Reserve<ml::DrOccQueryObjGroup>();
}

ml::DrMdoOcclusionData* ml::DrMdoOcclusionData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Occlusion))
	{
		return nullptr;
	}

	const ml::bin::DrMdoBillboardOcclusionData* BinOcclusionData = mm::Mem::Offset<ml::bin::DrMdoBillboardOcclusionData>(InBinModelData, InBinModelData->BillboardOcclusionDataOffset);

	ml::DrMdoOcclusionData* OcclusionData = InBuilder.Add<ml::DrMdoOcclusionData>();

	OcclusionData->BinVolumes = mm::Mem::Offset<ml::bin::DrMdoOcclusionVolume>(InBinModelData, BinOcclusionData->OcclusionVolumesOffset);
	OcclusionData->VolumeCount = BinOcclusionData->OcclusionVolumeCount;
	OcclusionData->Matrices = InBuilder.AddMany<mm::Mat44>(BinOcclusionData->OcclusionVolumeCount);
	OcclusionData->Ratios = InBuilder.AddMany<float>(BinOcclusionData->OcclusionVolumeCount);
	OcclusionData->ActiveVolumeBitmap.Initialize(InBuilder, BinOcclusionData->OcclusionVolumeCount);
	OcclusionData->UniformBlockArray = InBuilder.Add<grlib::BufferArray2>();
	OcclusionData->QueryGroup = InBuilder.Add<ml::DrOccQueryObjGroup>();

	for (uint32 i = 0; i < BinOcclusionData->OcclusionVolumeCount; ++i)
	{
		const ml::bin::DrMdoOcclusionVolume* BinVolume = &OcclusionData->BinVolumes[i];

		OcclusionData->Matrices[i] = BinVolume->Matrix;
	}

	OcclusionData->UniformBlockArray->Initialize(OcclusionData->VolumeCount, sizeof(float), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	OcclusionData->UniformBlockArray->SetDebugName("Occlusion");

	return OcclusionData;
}

void ml::DrMdoOcclusionData::Finalize()
{
	mm::SafeDestruct(UniformBlockArray);
}

void ml::DrMdoOcclusionData::SetVolumeMatrix(uint32 InIndex, const mm::Mat44& InMatrix)
{
	MM_ASSERT(InIndex < VolumeCount);

	Matrices[InIndex] = InMatrix;
}

void ml::DrMdoOcclusionData::SetVolumeOcclusionRatio(uint32 InIndex, float InRatio)
{
	MM_ASSERT(InIndex < VolumeCount);

	Ratios[InIndex] = InRatio;
}

uint32 ml::DrMdoOcclusionData::GetVolumeCount() const
{
	return VolumeCount;
}

const ml::bin::DrMdoOcclusionVolume* ml::DrMdoOcclusionData::GetBinVolume(uint32 InIndex) const
{
	MM_ASSERT(InIndex < VolumeCount);

	return &BinVolumes[InIndex];
}

float ml::DrMdoOcclusionData::GetVolumeOcclusionRatio(uint32 InIndex) const
{
	MM_ASSERT(InIndex < VolumeCount);

	return Ratios[InIndex];
}

const mm::Mat44* ml::DrMdoOcclusionData::GetVolumeMatrices()
{
	return Matrices;
}

mm::Bitmap32& ml::DrMdoOcclusionData::GetActiveVolumeBitmap()
{
	return ActiveVolumeBitmap;
}

grlib::BufferArray2* ml::DrMdoOcclusionData::GetUniformBlockArray()
{
	return UniformBlockArray;
}

ml::DrOccQueryObjGroup* ml::DrMdoOcclusionData::GetQueryGroup()
{
	return QueryGroup;
}
