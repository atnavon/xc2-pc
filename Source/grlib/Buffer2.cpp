#include "Buffer2.h"

uint32 grlib::Buffer2::GetStorageSize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags)
{
	uint32 AlignedSize = GetAlignedSize(InSize, InUsageFlags);

	return AlignedSize + InSize;
}

void grlib::Buffer2::Initialize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	uint32 AlignedSize = GetAlignedSize(InSize, InUsageFlags);

	BlockSize = InSize;
	BlockOffsets_Dbl[0] = 0;
	BlockOffsets_Dbl[1] = AlignedSize;

	InitializeBase(nullptr, AlignedSize + BlockSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer2::Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	uint32 AlignedSize = GetAlignedSize(InSize, InUsageFlags);

	BlockSize = InSize;
	BlockOffsets_Dbl[0] = 0;
	BlockOffsets_Dbl[1] = AlignedSize;

	InitializeBase(InBuffer, nullptr, InOffset, AlignedSize + BlockSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer2::Flush()
{
	FlushBase(BlockOffsets_Dbl[grlib::DblNow], BlockSize);
}

void grlib::Buffer2::Flush(uint32 InOffset, uint32 InSize)
{
	FlushBase(BlockOffsets_Dbl[grlib::DblNow] + InOffset, InSize);
}

void grlib::Buffer2::FlushOld()
{
	FlushBase(BlockOffsets_Dbl[grlib::DblPrev], BlockSize);
}

void grlib::Buffer2::FlushOld(uint32 InOffset, uint32 InSize)
{
	FlushBase(BlockOffsets_Dbl[grlib::DblPrev] + InOffset, InSize);
}

void grlib::Buffer2::BindUniformBlock(uint32 InLocation) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Dbl[grlib::DblNow], BlockSize);
}

void grlib::Buffer2::BindUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Dbl[grlib::DblNow] + InOffset, InSize);
}

void grlib::Buffer2::BindOldUniformBlock(uint32 InLocation) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Dbl[grlib::DblPrev], BlockSize);
}

void grlib::Buffer2::BindOldUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Dbl[grlib::DblPrev] + InOffset, InSize);
}

void grlib::Buffer2::BindStorageBuffer(uint32 InLocation) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Dbl[grlib::DblNow], BlockSize);
}

void grlib::Buffer2::BindStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Dbl[grlib::DblNow] + InOffset, InSize);
}

void grlib::Buffer2::BindOldStorageBuffer(uint32 InLocation) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Dbl[grlib::DblPrev], BlockSize);
}

void grlib::Buffer2::BindOldStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Dbl[grlib::DblPrev] + InOffset, InSize);
}

void grlib::Buffer2::BindVertexBuffer(uint32 InLocation, uint32 InStride) const
{
	BindBaseVertexBuffer(InLocation, BlockOffsets_Dbl[grlib::DblNow], InStride);
}

void grlib::Buffer2::BindVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	BindBaseVertexBuffer(InLocation, BlockOffsets_Dbl[grlib::DblNow] + InOffset, InStride);
}

void grlib::Buffer2::BindVertexBufferInstanced(uint32 InLocation, uint32 InStride) const
{
	BindBaseVertexBufferInstanced(InLocation, BlockOffsets_Dbl[grlib::DblNow], InStride);
}

void grlib::Buffer2::BindVertexBufferInstanced(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	BindBaseVertexBufferInstanced(InLocation, BlockOffsets_Dbl[grlib::DblNow] + InOffset, InStride);
}

void* grlib::Buffer2::GetBuffer()
{
	return mm::Mem::Offset(GetBaseBuffer(), BlockOffsets_Dbl[grlib::DblNow]);
}

void* grlib::Buffer2::GetOldBuffer()
{
	return mm::Mem::Offset(GetBaseBuffer(), BlockOffsets_Dbl[grlib::DblPrev]);
}

uint32 grlib::Buffer2::GetSize() const
{
	return BlockSize;
}
