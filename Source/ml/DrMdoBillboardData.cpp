#include "DrMdoBillboardData.h"

#include "DrMdoModelBinary.h"

#include "grlib/Buffer2.h"
#include "grlib/BufferArray.h"
#include "grlib/BufferWriter.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoBillboardData::~DrMdoBillboardData()
{
	Finalize();
}

void ml::DrMdoBillboardData::Reserve(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Billboard))
	{
		return;
	}

	InBuilder.Reserve<ml::DrMdoBillboardData>();
	InBuilder.Reserve<grlib::BufferArray2>();
}

ml::DrMdoBillboardData* ml::DrMdoBillboardData::Create(mm::PackedBufferBuilder& InBuilder, const ml::bin::DrMdoModelData* InBinModelData)
{
	if (not (InBinModelData->Flags & ml::bin::DrMdoModelDataFlag_Billboard))
	{
		return nullptr;
	}

	const ml::bin::DrMdoBillboardOcclusionData* BinBillboardData = mm::Mem::Offset<ml::bin::DrMdoBillboardOcclusionData>(InBinModelData, InBinModelData->BillboardOcclusionDataOffset);

	ml::DrMdoBillboardData* BillboardData = InBuilder.Add<ml::DrMdoBillboardData>();

	BillboardData->BinGroups = mm::Mem::Offset<ml::bin::DrMdoBillboardGroup>(InBinModelData, BinBillboardData->BillboardGroupsOffset);
	BillboardData->BinBillboards = mm::Mem::Offset<ml::bin::DrMdoBillboard>(InBinModelData, BinBillboardData->BillboardsOffset);
	BillboardData->GroupCount = BinBillboardData->GroupCount;
	BillboardData->BillboardCount = BinBillboardData->BillboardCount;
	BillboardData->UniformBlockArray = InBuilder.Add<grlib::BufferArray2>();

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
	BillboardData->UniformBlockArray->SetDebugName("Billboard");

	return BillboardData;
}

void ml::DrMdoBillboardData::Finalize()
{
	mm::SafeDestruct(UniformBlockArray);
}

void ml::DrMdoBillboardData::Update(const mm::Mat44& InWorldMatrix, const mm::Mat44* InNodeMatrices)
{
	float Scale = mm::Vec3::Length(mm::Mat44::GetForward(InWorldMatrix));

	for (uint32 i = 0; i < GroupCount; ++i)
	{
		const ml::bin::DrMdoBillboardGroup* BinGroup = &BinGroups[i];
		grlib::Buffer2* UniformBlock = UniformBlockArray->Get(i);
		grlib::BufferWriter Writer(UniformBlock->GetBuffer());

		for (uint32 j = 0; j < BinGroup->BillboardCount; ++j)
		{
			const ml::bin::DrMdoBillboard* BinBillboard = &BinBillboards[BinGroup->FirstBillboardIndex + j];

			mm::Vec3 NodeCenter = BinBillboard->Center;
			float NodeScale = Scale;

			if (BinBillboard->Flags & ml::bin::DrMdoBillboardFlag_Node)
			{
				const mm::Mat44& NodeMatrix = InNodeMatrices[BinBillboard->NodeIndex];

				NodeCenter = mm::Mat44::TransformPos(NodeMatrix, NodeCenter);
				NodeScale *= mm::Vec3::Length(mm::Mat44::GetForward(NodeMatrix));
			}

			Writer.Vec3(NodeCenter);
			Writer.Float(NodeScale);
		}

		UniformBlock->Flush();
	}
}

void ml::DrMdoBillboardData::BindUniformBlock(uint32 InGroupIndex, uint32 InLocation)
{
	UniformBlockArray->Get(InGroupIndex)->BindUniformBlock(InLocation);
}
