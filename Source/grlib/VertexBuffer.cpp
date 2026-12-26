#include "VertexBuffer.h"

void grlib::VertexBuffer::Initialize(uint32 InCount, uint32 InStride)
{
	Count = InCount;
	Stride = InStride;

	InitializeBase(nullptr, InCount * InStride, grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_Write);
}

void grlib::VertexBuffer::Initialize(const void* InData, uint32 InCount, uint32 InStride)
{
	Count = InCount;
	Stride = InStride;

	InitializeBase(InData, InCount * InStride, grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_None);
}

void grlib::VertexBuffer::Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InCount, uint32 InStride)
{
	Count = InCount;
	Stride = InStride;

	InitializeBase(InBuffer, nullptr, InOffset, InCount * InStride, grlib::BufferUsageFlag_Vertex, grlib::BufferAccessFlag_None);
}

void grlib::VertexBuffer::Flush()
{
	FlushBase(0, Size);
}

void grlib::VertexBuffer::BindVertexBuffer(uint32 InLocation, uint32 InFirstElement) const
{
	BindBaseVertexBuffer(InLocation, InFirstElement * Stride, Stride);
}

void* grlib::VertexBuffer::GetBuffer()
{
	return GetBaseBuffer();
}

uint32 grlib::VertexBuffer::GetCount() const
{
	return Count;
}

uint32 grlib::VertexBuffer::GetStride() const
{
	return Stride;
}

uint32 grlib::VertexBuffer::GetSize() const
{
	return Size;
}
