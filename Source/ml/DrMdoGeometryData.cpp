#include "DrMdoGeometryData.h"

#include "DrManager.h"
#include "DrMdoGeometryBinary.h"
#include "DrStreamingList.h"

#include "grlib/Buffer1.h"
#include "grlib/BufferArray.h"
#include "grlib/IndexBuffer.h"
#include "grlib/VertexBuffer.h"

#include "mm/PackedBufferBuilder.h"

ml::DrMdoGeometryData::DrMdoGeometryData(const ml::bin::DrMdoGeometryData* InBinData)
{
	Initialize(InBinData);
}

ml::DrMdoGeometryData::DrMdoGeometryData(ml::DrStreamingList* InStreamingList)
{
	StreamingList = InStreamingList;

	Initialize(mm::Cast<ml::bin::DrMdoGeometryData>(InStreamingList->GetGeometryResource().Buffer));
}

ml::DrMdoGeometryData::~DrMdoGeometryData()
{
	Finalize();
}

uint32 ml::DrMdoGeometryData::AddRef()
{
	RefCount++;

	return RefCount;
}

uint32 ml::DrMdoGeometryData::DecRef()
{
	if (RefCount > 0)
	{
		--RefCount;
	}

	return RefCount;
}

void ml::DrMdoGeometryData::Initialize(const ml::bin::DrMdoGeometryData* InBinData)
{
	BinGeometryData = InBinData;

	VertexBufferCount = BinGeometryData->VertexBufferCount;
	IndexBufferCount = BinGeometryData->IndexBufferCount;
	EtcVertexBufferCount = BinGeometryData->EtcVertexBufferCount;

	if (BinGeometryData->ExtBufferInfosOffset)
	{
		BinExtBufferInfos = mm::Mem::Offset<ml::bin::DrMdoExtBufferInfo>(BinGeometryData, BinGeometryData->ExtBufferInfosOffset);
	}
	else
	{
		BinExtBufferInfos = nullptr;
	}

	if (BinGeometryData->MorphDataOffset)
	{
		const ml::bin::DrMdoMorphData* BinMorphData = mm::Mem::Offset<ml::bin::DrMdoMorphData>(BinGeometryData, BinGeometryData->MorphDataOffset);

		BinMorphBuffers = mm::Mem::Offset<ml::bin::DrMdoMorphBuffer>(BinGeometryData, BinMorphData->BuffersOffset);
	}
	else
	{
		BinMorphBuffers = nullptr;
	}

	mm::PackedBufferBuilder WorkBuilder;

	WorkBuilder.Reserve<grlib::Buffer1>();
	WorkBuilder.Reserve<grlib::VertexBuffer>(VertexBufferCount);
	WorkBuilder.Reserve<grlib::VertexBuffer>(EtcVertexBufferCount);

	if (BinGeometryData->ParticleMeshDataOffset)
	{
		WorkBuilder.Reserve<grlib::VertexBuffer>();
		WorkBuilder.Reserve<grlib::Buffer1>();
	}

	WorkBuilder.Reserve<grlib::IndexBuffer>(IndexBufferCount);

	WorkBuffer = WorkBuilder.Allocate(MM_TAG_ALLOC(ml::DrManager::Get().GetClassMem()));

	BaseBuffer = WorkBuilder.Add<grlib::Buffer1>();
	VertexBuffers = WorkBuilder.AddMany<grlib::VertexBuffer>(VertexBufferCount);
	EtcVertexBuffers = WorkBuilder.AddMany<grlib::VertexBuffer>(EtcVertexBufferCount);

	if (BinGeometryData->ParticleMeshDataOffset)
	{
		ParticleMeshVertexBuffer = WorkBuilder.Add<grlib::VertexBuffer>();
		ParticleMeshUniformBlock = WorkBuilder.Add<grlib::Buffer1>();
	}
	else
	{
		ParticleMeshVertexBuffer = nullptr;
		ParticleMeshUniformBlock = nullptr;
	}

	IndexBuffers = WorkBuilder.AddMany<grlib::IndexBuffer>(IndexBufferCount);

	const void* BinRawData = mm::Mem::Offset(BinGeometryData, BinGeometryData->DataOffset);

	BaseBuffer->Initialize(BinRawData, BinGeometryData->DataSize, grlib::BufferUsageFlag_Uniform | grlib::BufferUsageFlag_Vertex | grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_None);

	const ml::bin::DrMdoVertexBuffer* BinVertexBuffers = mm::Mem::Offset<ml::bin::DrMdoVertexBuffer>(BinGeometryData, BinGeometryData->VertexBuffersOffset);

	for (uint32 i = 0; i < VertexBufferCount; ++i)
	{
		const ml::bin::DrMdoVertexBuffer* BinVertexBuffer = &BinVertexBuffers[i];

		VertexBuffers[i].Initialize(BaseBuffer, BinVertexBuffer->DataOffset, BinVertexBuffer->DataCount, BinVertexBuffer->DataStride);
	}

	const ml::bin::DrMdoEtcVertexBuffer* BinEtcVertexBuffers = mm::Mem::Offset<ml::bin::DrMdoEtcVertexBuffer>(BinGeometryData, BinGeometryData->EtcVertexBuffersOffset);

	for (uint32 i = 0; i < EtcVertexBufferCount; ++i)
	{
		const ml::bin::DrMdoEtcVertexBuffer* BinEtcVertexBuffer = &BinEtcVertexBuffers[i];

		EtcVertexBuffers[i].Initialize(BaseBuffer, BinEtcVertexBuffer->DataOffset, BinEtcVertexBuffer->DataCount, BinEtcVertexBuffer->DataStride);
	}

	const ml::bin::DrMdoIndexBuffer* BinIndexBuffers = mm::Mem::Offset<ml::bin::DrMdoIndexBuffer>(BinGeometryData, BinGeometryData->IndexBuffersOffset);

	for (uint32 i = 0; i < IndexBufferCount; ++i)
	{
		const ml::bin::DrMdoIndexBuffer* BinIndexBuffer = &BinIndexBuffers[i];

		grlib::PrimitiveType PrimitiveType = grlib::PrimitiveType_TriangleList;
		grlib::IndexType IndexType = grlib::IndexType_Int16;

		switch (BinIndexBuffer->Type)
		{
			case ml::bin::DrMdoIndexType_TriangleList:
				PrimitiveType = grlib::PrimitiveType_TriangleList;
				break;
			case ml::bin::DrMdoIndexType_TriangleStrip:
				PrimitiveType = grlib::PrimitiveType_TriangleStrip;
				break;
			case ml::bin::DrMdoIndexType_QuadList:
				MM_UNREACHABLE();
			default:
				break;
		}

		switch (BinIndexBuffer->Format)
		{
			case ml::bin::DrMdoIndexFormat_Int16:
				IndexType = grlib::IndexType_Int16;
				break;
			case ml::bin::DrMdoIndexFormat_Int32:
				IndexType = grlib::IndexType_Int32;
				break;
			default:
				break;
		}

		IndexBuffers[i].Initialize(BaseBuffer, BinIndexBuffer->DataOffset, BinIndexBuffer->DataCount, PrimitiveType, IndexType);
	}

	if (BinGeometryData->WeightDataOffset)
	{
		BinWeightData = mm::Mem::Offset<ml::bin::DrMdoWeightData>(BinGeometryData, BinGeometryData->WeightDataOffset);
	}
	else
	{
		BinWeightData = nullptr;
	}

	if (BinGeometryData->ParticleMeshDataOffset)
	{
		const ml::bin::DrMdoParticleMeshData* BinParticleMeshData = mm::Mem::Offset<ml::bin::DrMdoParticleMeshData>(BinGeometryData, BinGeometryData->ParticleMeshDataOffset);

		ParticleMeshVertexBuffer->Initialize(BaseBuffer, BinParticleMeshData->VertexDataOffset, BinParticleMeshData->VertexDataCount, BinParticleMeshData->VertexDataStride);
		ParticleMeshUniformBlock->Initialize(BaseBuffer, BinParticleMeshData->UniformDataOffset, BinParticleMeshData->UniformDataSize, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_None);
	}
}

void ml::DrMdoGeometryData::Finalize()
{
	if (not WorkBuffer)
	{
		return;
	}

	mm::SafeDestructN(VertexBuffers, VertexBufferCount);
	mm::SafeDestructN(EtcVertexBuffers, EtcVertexBufferCount);
	mm::SafeDestructN(IndexBuffers, IndexBufferCount);
	mm::SafeDestruct(ParticleMeshVertexBuffer);
	mm::SafeDestruct(ParticleMeshUniformBlock);
	mm::SafeDestruct(BaseBuffer);
	mm::SafeFree(ml::DrManager::Get().GetClassMem(), WorkBuffer);
}

void ml::DrMdoGeometryData::Update()
{
}

void ml::DrMdoGeometryData::ClearBoundVertexData()
{
	BoundVertexBufferIndex = NO_INDEX;
	BoundEtcVertexBufferIndex = NO_INDEX;
	BoundMorphVertexBufferIndex = NO_INDEX;
}

void ml::DrMdoGeometryData::BindVertexData(uint32 InVertexBufferIndex)
{
	MM_ASSERT(InVertexBufferIndex < VertexBufferCount);

	if (mm::Mem::Update(BoundVertexBufferIndex, InVertexBufferIndex))
	{
		VertexBuffers[InVertexBufferIndex].BindVertexBuffer(0, 0);
	}
}

void ml::DrMdoGeometryData::BindEtcVertexData(uint32 InVertexBufferIndex)
{
	const ml::bin::DrMdoExtBufferInfo* BinExtBufferInfo = &BinExtBufferInfos[InVertexBufferIndex];

	MM_ASSERT(BinExtBufferInfo->Flags & ml::bin::DrMdoExtBufferInfoFlag_EtcVertexBuffer);

	uint32 EtcVertexBufferIndex = BinExtBufferInfo->EtcVertexBufferIndex;

	if (mm::Mem::Update(BoundEtcVertexBufferIndex, EtcVertexBufferIndex))
	{
		EtcVertexBuffers[EtcVertexBufferIndex].BindVertexBuffer(1, 0);
	}
}

void ml::DrMdoGeometryData::BindMorphVertexData(uint32 InVertexBufferIndex, grlib::BufferArray1* InMorphBuffers)
{
	const ml::bin::DrMdoExtBufferInfo* BinExtBufferInfo = &BinExtBufferInfos[InVertexBufferIndex];

	MM_ASSERT(BinExtBufferInfo->Flags & ml::bin::DrMdoExtBufferInfoFlag_MorphVertexBuffer);

	uint32 MorphBufferIndex = BinExtBufferInfo->MorphBuffersFirstIndex;

	if (mm::Mem::Update(BoundMorphVertexBufferIndex, MorphBufferIndex))
	{
		InMorphBuffers->Get(MorphBufferIndex)->BindVertexBuffer(2, 0, BinMorphBuffers[MorphBufferIndex].DataStride);
	}
}

void ml::DrMdoGeometryData::DrawIndexData(uint32 InIndexBufferIndex)
{
	MM_ASSERT(InIndexBufferIndex < IndexBufferCount);

	IndexBuffers[InIndexBufferIndex].Draw();
}

void ml::DrMdoGeometryData::DrawIndexDataInstanced(uint32 InIndexBufferIndex, uint32 InInstanceCount)
{
	MM_ASSERT(InIndexBufferIndex < IndexBufferCount);

	IndexBuffers[InIndexBufferIndex].DrawInstanced(InInstanceCount);
}

ml::DrStreamingList* ml::DrMdoGeometryData::GetStreamingList() const
{
	return StreamingList;
}

const ml::bin::DrMdoGeometryData* ml::DrMdoGeometryData::GetBinGeometryData() const
{
	return BinGeometryData;
}

const ml::bin::DrMdoWeightData* ml::DrMdoGeometryData::GetBinWeightData() const
{
	return BinWeightData;
}

const ml::bin::DrMdoWeightGroup* ml::DrMdoGeometryData::GetBinWeightGroup(ml::bin::DrMdoWeightPass InPass, uint32 InLodLevel) const
{
	const ml::bin::DrMdoWeightLod* BinLods = mm::Mem::Offset<ml::bin::DrMdoWeightLod>(BinGeometryData, BinWeightData->LodsOffset, InLodLevel);
	uint32 GroupIndex = BinLods->PassGroupIndices[InPass];

	if (GroupIndex > 0)
	{
		return mm::Mem::Offset<ml::bin::DrMdoWeightGroup>(BinGeometryData, BinWeightData->GroupsOffset, GroupIndex - 1);
	}
	else
	{
		return nullptr;
	}
}

grlib::Buffer1* ml::DrMdoGeometryData::GetBaseBuffer() const
{
	return BaseBuffer;
}

grlib::VertexBuffer* ml::DrMdoGeometryData::GetVertexBuffer(uint32 InIndex) const
{
	MM_ASSERT(InIndex < VertexBufferCount);

	return &VertexBuffers[InIndex];
}

grlib::VertexBuffer* ml::DrMdoGeometryData::GetParticleMeshVertexBuffer() const
{
	return ParticleMeshVertexBuffer;
}

grlib::Buffer1* ml::DrMdoGeometryData::GetParticleMeshUniformBlock() const
{
	return ParticleMeshUniformBlock;
}
