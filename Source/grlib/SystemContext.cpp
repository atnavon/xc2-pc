#include "SystemContext.h"

#include "State.h"

grlib::SystemContext::~SystemContext()
{
	Finalize();
}

void grlib::SystemContext::Initialize()
{
	GlobalUniformBlock.Initialize(0x700000, grlib::BufferUsageFlag_Uniform, grlib::BufferAccessFlag_Write);
	GlobalUniformBlock.SetDebugName("Global");
}

void grlib::SystemContext::Finalize()
{
	GlobalUniformBlock.Finalize();
}

void grlib::SystemContext::Begin()
{
	GlobalUniformBlockCursor = 0;
}

void grlib::SystemContext::End()
{
}

void grlib::SystemContext::Swap()
{
}

void grlib::SystemContext::BeginGlobalUniformBlock(uint32 InSize, uint32& OutOffset, void*& OutAddress)
{
	uint32 AlignedSize = mm::Math::AlignUp(InSize, grlib::State::GetUniformBlockAlignment());

	MM_ASSERT(GlobalUniformBlockCursor + AlignedSize <= GlobalUniformBlock.GetSize());

	OutAddress = mm::Mem::Offset(GlobalUniformBlock.GetBuffer(), GlobalUniformBlockCursor);
	OutOffset = GlobalUniformBlockCursor;

	GlobalUniformBlockCursor += AlignedSize;
}

void grlib::SystemContext::FlushGlobalUniformBlock(uint32 InOffset, uint32 InSize)
{
	GlobalUniformBlock.Flush(InOffset, InSize);
}

void grlib::SystemContext::BindGlobalUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize)
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	GlobalUniformBlock.BindUniformBlock(InLocation, InOffset, InSize);
}

uint32 grlib::SystemContext::AllocQuery()
{
	uint32 Index;

	if (not UsedQueryBitmap.FindNextFree(Index))
	{
		return NO_INDEX;
	}

	UsedQueryBitmap.Set(Index);

	return Index;
}

void grlib::SystemContext::FreeQuery(uint32 InIndex)
{
	MM_ASSERT(InIndex != NO_INDEX);
	MM_ASSERT(UsedQueryBitmap.Test(InIndex));

	UsedQueryBitmap.Clear(InIndex);
}

uint32 grlib::SystemContext::AllocCpuQueryBuffer()
{
	uint32 Index;

	if (not UsedCpuQueryBufferBitmap.FindNextFree(Index))
	{
		return UINT32_MAX;
	}

	UsedCpuQueryBufferBitmap.Set(Index);

	return Index * GetCpuQueryResultStride();
}

void grlib::SystemContext::FreeCpuQueryBuffer(uint32 InOffset)
{
	MM_ASSERT(InOffset != UINT32_MAX);
	MM_ASSERT((InOffset % GetCpuQueryResultStride()) == 0);

	uint32 Index = InOffset / GetCpuQueryResultStride();

	MM_ASSERT(UsedCpuQueryBufferBitmap.Test(Index));

	UsedCpuQueryBufferBitmap.Clear(Index);
}

uint32 grlib::SystemContext::GetCpuQueryResultStride()
{
	return grlib::QUERY_RESULT_SIZE * 2;
}

uint32 grlib::SystemContext::AllocGpuQueryBuffer()
{
	uint32 Index;

	if (not UsedGpuQueryBufferBitmap.FindNextFree(Index))
	{
		return UINT32_MAX;
	}

	UsedGpuQueryBufferBitmap.Set(Index);

	return Index * GetGpuQueryResultStride();
}

void grlib::SystemContext::FreeGpuQueryBuffer(uint32 InOffset)
{
	MM_ASSERT(InOffset != UINT32_MAX);
	MM_ASSERT((InOffset % GetGpuQueryResultStride()) == 0);

	uint32 Index = InOffset / GetGpuQueryResultStride();

	MM_ASSERT(UsedGpuQueryBufferBitmap.Test(Index));

	UsedGpuQueryBufferBitmap.Clear(Index);
}

uint32 grlib::SystemContext::GetGpuQueryResultStride()
{
	return mm::Math::AlignUp(grlib::QUERY_RESULT_SIZE, grlib::State::GetUniformBlockAlignment());
}
