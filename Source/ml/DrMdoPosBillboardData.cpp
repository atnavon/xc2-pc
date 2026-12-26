#include "DrMdoPosBillboardData.h"

#include "DrMdoModelBinary.h"

#include "grlib/Buffer1.h"
#include "grlib/BufferArray.h"
#include "grlib/BufferWriter.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoPosBillboardData::~DrMdoPosBillboardData()
{
	Finalize();
}

void ml::DrMdoPosBillboardData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Billboard))
	{
		return;
	}

	InBuilder.Reserve<ml::DrMdoPosBillboardData>();
	InBuilder.Reserve<grlib::BufferArray1>();
}

ml::DrMdoPosBillboardData* ml::DrMdoPosBillboardData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Billboard))
	{
		return nullptr;
	}

	const ml::bin::DrMdoBillboardOcclusionData* BinBillboardData = mm::Mem::Offset<ml::bin::DrMdoBillboardOcclusionData>(InBinModelData, InBinModelData->BillboardOcclusionDataOffset);

	ml::DrMdoPosBillboardData* BillboardData = InBuilder.Add<ml::DrMdoPosBillboardData>();

	BillboardData->BinGroups = mm::Mem::Offset<ml::bin::DrMdoBillboardGroup>(InBinModelData, BinBillboardData->BillboardGroupsOffset);
	BillboardData->BinBillboards = mm::Mem::Offset<ml::bin::DrMdoBillboard>(InBinModelData, BinBillboardData->BillboardsOffset);
	BillboardData->GroupCount = BinBillboardData->GroupCount;
	BillboardData->BillboardCount = BinBillboardData->BillboardCount;
	BillboardData->UniformBlockArray = InBuilder.Add<grlib::BufferArray1>();

	for (uint32 i = 0; i < BillboardData->GroupCount; ++i)
	{
		const ml::bin::DrMdoBillboardGroup* BinGroup = &BillboardData->BinGroups[i];

		BillboardData->UniformBlockArray->ReserveBuffer(BinGroup->BillboardCount * 4 * sizeof(float), grlib::BufferUsageFlag_Uniform);
	}

	BillboardData->UniformBlockArray->BeginInitialize(BillboardData->GroupCount, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);

	for (uint32 i = 0; i < BillboardData->GroupCount; ++i)
	{
		const ml::bin::DrMdoBillboardGroup* BinGroup = &BillboardData->BinGroups[i];

		BillboardData->UniformBlockArray->AddBuffer(BinGroup->BillboardCount * 4 * sizeof(float), grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	}

	BillboardData->UniformBlockArray->EndInitialize();

	for (uint32 i = 0; i < BillboardData->GroupCount; ++i)
	{
		const ml::bin::DrMdoBillboardGroup* BinGroup = &BillboardData->BinGroups[i];
		grlib::BufferWriter Writer(BillboardData->UniformBlockArray->Get(i)->GetBuffer());

		for (uint32 j = 0; j < BinGroup->BillboardCount; ++j)
		{
			const ml::bin::DrMdoBillboard* BinBillboard = &BillboardData->BinBillboards[BinGroup->FirstBillboardIndex + j];

			Writer.Vec3(BinBillboard->Center);
			Writer.Float(1.0f);
		}
	}

	BillboardData->UniformBlockArray->Flush();
	BillboardData->UniformBlockArray->SetDebugName("Billboard");

	return BillboardData;
}

void ml::DrMdoPosBillboardData::Finalize()
{
	mm::SafeDestruct(UniformBlockArray);
}

void ml::DrMdoPosBillboardData::BindUniformBlock(uint32 InGroupIndex, uint32 InLocation)
{
	UniformBlockArray->Get(InGroupIndex)->BindUniformBlock(InLocation);
}
