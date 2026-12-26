#include "Buffer3.h"

uint32 grlib::Buffer3::GetStorageSize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags)
{
	uint32 AlignedSize = GetAlignedSize(InSize, InUsageFlags);

	return AlignedSize + AlignedSize + InSize;
}

void grlib::Buffer3::Initialize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	uint32 AlignedSize = GetAlignedSize(InSize, InUsageFlags);

	BlockSize = InSize;
	BlockOffsets_Tri[0] = 0;
	BlockOffsets_Tri[1] = AlignedSize;
	BlockOffsets_Tri[2] = AlignedSize + AlignedSize;

	InitializeBase(nullptr, AlignedSize + AlignedSize + BlockSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer3::Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	uint32 AlignedSize = GetAlignedSize(InSize, InUsageFlags);

	BlockSize = InSize;
	BlockOffsets_Tri[0] = 0;
	BlockOffsets_Tri[1] = AlignedSize;
	BlockOffsets_Tri[2] = AlignedSize + AlignedSize;

	InitializeBase(InBuffer, nullptr, InOffset, AlignedSize + AlignedSize + BlockSize, InUsageFlags, InAccessFlags);
}

void grlib::Buffer3::Flush()
{
	FlushBase(BlockOffsets_Tri[grlib::TriNow], BlockSize);
}

void grlib::Buffer3::Flush(uint32 InOffset, uint32 InSize)
{
	FlushBase(BlockOffsets_Tri[grlib::TriNow] + InOffset, InSize);
}

void grlib::Buffer3::FlushOld()
{
	FlushBase(BlockOffsets_Tri[grlib::TriPrev], BlockSize);
}

void grlib::Buffer3::FlushOld(uint32 InOffset, uint32 InSize)
{
	FlushBase(BlockOffsets_Tri[grlib::TriPrev] + InOffset, InSize);
}

void grlib::Buffer3::BindUniformBlock(uint32 InLocation) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Tri[grlib::TriNow], BlockSize);
}

void grlib::Buffer3::BindUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Tri[grlib::TriNow] + InOffset, InSize);
}

void grlib::Buffer3::BindOldUniformBlock(uint32 InLocation) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Tri[grlib::TriPrev], BlockSize);
}

void grlib::Buffer3::BindOldUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseUniformBlock(InLocation, BlockOffsets_Tri[grlib::TriPrev] + InOffset, InSize);
}

void grlib::Buffer3::BindStorageBuffer(uint32 InLocation) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Tri[grlib::TriNow], BlockSize);
}

void grlib::Buffer3::BindStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Tri[grlib::TriNow] + InOffset, InSize);
}

void grlib::Buffer3::BindOldStorageBuffer(uint32 InLocation) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Tri[grlib::TriPrev], BlockSize);
}

void grlib::Buffer3::BindOldStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	BindBaseStorageBuffer(InLocation, BlockOffsets_Tri[grlib::TriPrev] + InOffset, InSize);
}

void* grlib::Buffer3::GetBuffer()
{
	return mm::Mem::Offset(GetBaseBuffer(), BlockOffsets_Tri[grlib::TriNow]);
}

void* grlib::Buffer3::GetOldBuffer()
{
	return mm::Mem::Offset(GetBaseBuffer(), BlockOffsets_Tri[grlib::TriPrev]);
}

uint32 grlib::Buffer3::GetSize() const
{
	return BlockSize;
}
