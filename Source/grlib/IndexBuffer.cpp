#include "IndexBuffer.h"

#include "Helpers.h"
#include "State.h"

void grlib::IndexBuffer::Initialize(uint32 InCount, grlib::PrimitiveType InPrimitiveType, grlib::IndexType InIndexType)
{
	Count = InCount;
	PrimitiveType = InPrimitiveType;
	IndexType = InIndexType;

	switch (IndexType)
	{
		case grlib::IndexType_Int8:
			Stride = sizeof(uint8);
			break;
		case grlib::IndexType_Int16:
			Stride = sizeof(uint16);
			break;
		case grlib::IndexType_Int32:
			Stride = sizeof(uint32);
			break;
		default:
			MM_ASSERT(false);

			return;
	}

	InitializeBase(nullptr, InCount * Stride, grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_Write);
}

void grlib::IndexBuffer::Initialize(const void* InData, uint32 InCount, grlib::PrimitiveType InPrimitiveType, grlib::IndexType InIndexType)
{
	Count = InCount;
	PrimitiveType = InPrimitiveType;
	IndexType = InIndexType;

	switch (IndexType)
	{
		case grlib::IndexType_Int8:
			Stride = sizeof(uint8);
			break;
		case grlib::IndexType_Int16:
			Stride = sizeof(uint16);
			break;
		case grlib::IndexType_Int32:
			Stride = sizeof(uint32);
			break;
		default:
			MM_ASSERT(false);

			return;
	}

	InitializeBase(InData, InCount * Stride, grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_None);
}

void grlib::IndexBuffer::Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InCount, grlib::PrimitiveType InPrimitiveType, grlib::IndexType InIndexType)
{
	Count = InCount;
	PrimitiveType = InPrimitiveType;
	IndexType = InIndexType;

	switch (IndexType)
	{
		case grlib::IndexType_Int8:
			Stride = sizeof(uint8);
			break;
		case grlib::IndexType_Int16:
			Stride = sizeof(uint16);
			break;
		case grlib::IndexType_Int32:
			Stride = sizeof(uint32);
			break;
		default:
			MM_ASSERT(false);

			return;
	}

	InitializeBase(InBuffer, nullptr, InOffset, InCount * Stride, grlib::BufferUsageFlag_Index, grlib::BufferAccessFlag_None);
}

void grlib::IndexBuffer::Flush()
{
	FlushBase(0, Size);
}

void grlib::IndexBuffer::Draw() const
{
	BindIndexBuffer(0);

	grlib::State::DrawIndexed(PrimitiveType, 0, Count);
}

void grlib::IndexBuffer::Draw(uint32 InFirstIndex, uint32 InIndexCount)
{
	BindIndexBuffer(0);

	grlib::State::DrawIndexed(PrimitiveType, InFirstIndex, InIndexCount);
}

void grlib::IndexBuffer::DrawInstanced(uint32 InInstanceCount) const
{
	BindIndexBuffer(0);

	grlib::State::DrawIndexedInstanced(PrimitiveType, 0, Count, InInstanceCount);
}

void grlib::IndexBuffer::DrawInstanced(uint32 InInstanceCount, uint32 InFirstIndex, uint32 InIndexCount) const
{
	BindIndexBuffer(0);

	grlib::State::DrawIndexedInstanced(PrimitiveType, InFirstIndex, InIndexCount, InInstanceCount);
}

void grlib::IndexBuffer::BindIndexBuffer(uint32 InOffset) const
{
	BindBaseIndexBuffer(InOffset, IndexType);
}

void* grlib::IndexBuffer::GetBuffer()
{
	return GetBaseBuffer();
}

uint32 grlib::IndexBuffer::GetCount() const
{
	return Count;
}

uint32 grlib::IndexBuffer::GetStride() const
{
	return Stride;
}

uint32 grlib::IndexBuffer::GetSize() const
{
	return Size;
}
