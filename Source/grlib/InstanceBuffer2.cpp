#include "InstanceBuffer2.h"

void grlib::InstanceBuffer2::Initialize(uint32 InSize, grlib::BufferAccessFlags InAccessFlags)
{
	BlockSize = InSize;

	InitializeBase(nullptr, InSize * 2, grlib::BufferUsageFlag_Vertex, InAccessFlags);
}

void grlib::InstanceBuffer2::Begin()
{
	BlockOffset = BlockSize * grlib::DblNow;
	WrittenSize = 0;
	FlushedSize = 0;
}

void* grlib::InstanceBuffer2::BeginWrite(uint32* OutOffset, uint32 Alignment)
{
	if (Alignment)
	{
		WrittenSize = mm::Math::AlignUp(WrittenSize, Alignment);
	}

	if (OutOffset)
	{
		*OutOffset = WrittenSize;
	}

	return mm::Mem::Offset(GetBaseBuffer(), BlockOffset + WrittenSize);
}

void grlib::InstanceBuffer2::EndWrite(uint32 InSize)
{
	WrittenSize += InSize;

	MM_ASSERT(WrittenSize <= BlockSize);
}

void grlib::InstanceBuffer2::Flush()
{
	uint32 UnflushedSize = WrittenSize - FlushedSize;

	if (UnflushedSize)
	{
		FlushBase(BlockOffset + FlushedSize, UnflushedSize);
		FlushedSize = WrittenSize;
	}
}

void grlib::InstanceBuffer2::BindVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	BindBaseVertexBufferInstanced(InLocation, BlockOffset + InOffset, InStride);
}
