#include "Buffer1.h"

uint32 grlib::Buffer1::GetStorageSize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags)
{
	return InSize;
}

void grlib::Buffer1::Initialize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	InitializeBase(nullptr, InSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer1::Initialize(const void* InData, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	InitializeBase(InData, InSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer1::Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	InitializeBase(InBuffer, nullptr, InOffset, InSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer1::Initialize(grlib::BaseBuffer* InBuffer, const void* InData, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	InitializeBase(InBuffer, InData, InOffset, InSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer1::Flush()
{
	FlushBase(0, Size);
}

void grlib::Buffer1::Flush(uint32 InOffset, uint32 InSize)
{
	FlushBase(InOffset, InSize);
}

void grlib::Buffer1::BindUniformBlock(uint32 InLocation) const
{
	BindBaseUniformBlock(InLocation, 0, Size);
}

void grlib::Buffer1::BindUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseUniformBlock(InLocation, InOffset, InSize);
}

void grlib::Buffer1::BindStorageBuffer(uint32 InLocation) const
{
	BindBaseStorageBuffer(InLocation, 0, Size);
}

void grlib::Buffer1::BindStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseStorageBuffer(InLocation, InOffset, InSize);
}

void grlib::Buffer1::BindVertexBuffer(uint32 InLocation, uint32 InStride) const
{
	BindBaseVertexBuffer(InLocation, 0, InStride);
}

void grlib::Buffer1::BindVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	BindBaseVertexBuffer(InLocation, InOffset, InStride);
}

void grlib::Buffer1::BindVertexBufferInstanced(uint32 InLocation, uint32 InStride) const
{
	BindBaseVertexBufferInstanced(InLocation, 0, InStride);
}

void grlib::Buffer1::BindVertexBufferInstanced(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	BindBaseVertexBufferInstanced(InLocation, InOffset, InStride);
}

#ifndef SWITCH2_EDITION
void grlib::Buffer1::BindStreamOut(uint32 InLocation) const
{
	BindBaseStreamOut(InLocation, 0, Size);
}

void grlib::Buffer1::BindStreamOut(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseStreamOut(InLocation, InOffset, InSize);
}
#endif

void* grlib::Buffer1::GetBuffer()
{
	return GetBaseBuffer();
}

uint32 grlib::Buffer1::GetSize() const
{
	return Size;
}
