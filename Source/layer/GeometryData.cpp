#include "GeometryData.h"

#include "GeometryManager.h"
#include "ObjBinary.h"

#include "grlib/Buffer1.h"
#include "grlib/IndexBuffer.h"
#include "grlib/VertexBuffer.h"

#include "mm/PackedBufferBuilder.h"

layer::GeometryData::GeometryData(const layer::bin::GeometryData* InBinData, layer::GeometryManager* InManager)
{
	Manager = InManager;

	Initialize(InBinData);
}

layer::GeometryData::~GeometryData()
{
	Finalize();
}

uint32 layer::GeometryData::AddRef()
{
	RefCount++;

	return RefCount;
}

uint32 layer::GeometryData::DecRef()
{
	if (RefCount > 0)
	{
		--RefCount;
	}

	return RefCount;
}

void layer::GeometryData::Initialize(const layer::bin::GeometryData* InBinData)
{
	Finalize();

	BinData = InBinData;
	BinVertexBuffers = mm::Mem::Offset<layer::bin::VertexBuffer>(InBinData, InBinData->VertexBuffersOffset);
	BinIndexBuffers = mm::Mem::Offset<layer::bin::IndexBuffer>(InBinData, InBinData->IndexBuffersOffset);
	VertexBufferCount = InBinData->VertexBufferCount;
	IndexBufferCount = InBinData->IndexBufferCount;

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<grlib::Buffer1>();
	Builder.Reserve<grlib::VertexBuffer>(InBinData->VertexBufferCount);
	Builder.Reserve<grlib::IndexBuffer>(InBinData->IndexBufferCount);

	WorkBuffer = Builder.Allocate(MM_TAG_ALLOC(Mem_Graphics));

	DataBuffer = Builder.Add<grlib::Buffer1>();
	VertexBuffers = Builder.AddMany<grlib::VertexBuffer>(InBinData->VertexBufferCount);
	IndexBuffers = Builder.AddMany<grlib::IndexBuffer>(InBinData->IndexBufferCount);

	DataBuffer->Initialize(mm::Mem::Offset(InBinData, InBinData->RawDataOffset), InBinData->RawDataSize, grlib::BufferUsageFlag_Vertex | grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_None);

	static uint32 VertexStrideTable[] =
	{
		12,
		20,
		16,
		24,
	};

	for (uint32 i = 0; i < InBinData->VertexBufferCount; ++i)
	{
		const layer::bin::VertexBuffer* BinVertexBuffer = &BinVertexBuffers[i];

		VertexBuffers[i].Initialize(DataBuffer, BinVertexBuffer->Offset, BinVertexBuffer->Count, VertexStrideTable[BinVertexBuffer->Type]);
	}

	for (uint32 i = 0; i < InBinData->IndexBufferCount; ++i)
	{
		const layer::bin::IndexBuffer* BinIndexBuffer = &BinIndexBuffers[i];

		IndexBuffers[i].Initialize(DataBuffer, BinIndexBuffer->Offset, BinIndexBuffer->Count, grlib::PrimitiveType_TriangleList, grlib::IndexType_Int16);
	}
}

void layer::GeometryData::Finalize()
{
	if (not WorkBuffer)
	{
		return;
	}

	mm::SafeDestruct(DataBuffer);
	mm::SafeDestructN(VertexBuffers, VertexBufferCount);
	mm::SafeDestructN(IndexBuffers, IndexBufferCount);
	mm::SafeFree(Mem_Graphics, WorkBuffer);

	VertexBufferCount = 0;
	IndexBufferCount = 0;
}

void layer::GeometryData::Release()
{
	Manager->ReleaseGeometryData(this);
}

void layer::GeometryData::Begin()
{
	BoundVertexBufferIndex = NO_INDEX;
}

void layer::GeometryData::BindVertexBuffer(uint32 InIndex)
{
	MM_ASSERT(InIndex < VertexBufferCount);

	if (BoundVertexBufferIndex == InIndex)
	{
		return;
	}

	BoundVertexBufferIndex = InIndex;
	VertexBuffers[InIndex].BindVertexBuffer(0, 0);
}

void layer::GeometryData::DrawIndexBuffer(uint32 InIndex)
{
	MM_ASSERT(InIndex < IndexBufferCount);

	IndexBuffers[InIndex].Draw();
}

const layer::bin::GeometryData* layer::GeometryData::GetBinData()
{
	return BinData;
}
