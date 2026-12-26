#include "InstanceBuffer1.h"

void grlib::InstanceBuffer1::Initialize(uint32 InSize, grlib::BufferAccessFlags InAccessFlags)
{
	InitializeBase(nullptr, InSize, grlib::BufferUsageFlag_Vertex, InAccessFlags);
}

void grlib::InstanceBuffer1::Begin()
{
	WrittenSize = 0;
	FlushedSize = 0;
}

void* grlib::InstanceBuffer1::BeginWrite(uint32* OutOffset, uint32 Alignment)
{
	if (Alignment)
	{
		WrittenSize = mm::Math::AlignUp(WrittenSize, Alignment);
	}

	if (OutOffset)
	{
		*OutOffset = WrittenSize;
	}

	return mm::Mem::Offset(GetBaseBuffer(), WrittenSize);
}

void grlib::InstanceBuffer1::EndWrite(uint32 InSize)
{
	WrittenSize += InSize;

	MM_ASSERT(WrittenSize <= Size);
}

void grlib::InstanceBuffer1::Flush()
{
	uint32 UnflushedSize = WrittenSize - FlushedSize;

	if (UnflushedSize)
	{
		FlushBase(FlushedSize, UnflushedSize);
		FlushedSize = WrittenSize;
	}
}

void grlib::InstanceBuffer1::BindVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	BindBaseVertexBufferInstanced(InLocation, InOffset, InStride);
}
