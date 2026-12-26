#include "OcclusionQuery.h"

#include "PipelineVk.h"
#include "SystemContext.h"

grlib::OcclusionQuery::OcclusionQuery()
{
}

grlib::OcclusionQuery::~OcclusionQuery()
{
	Finalize();
}

void grlib::OcclusionQuery::Initialize(grlib::OcclusionQueryFlags InFlags)
{
	Finalize();

	Flags = InFlags;
}

void grlib::OcclusionQuery::Finalize()
{
	if (QueryIndex != NO_INDEX)
	{
		grlib::SystemContext::Get().FreeQuery(QueryIndex);

		QueryIndex = NO_INDEX;
	}

	if (CpuQueryBufferOffset != UINT32_MAX)
	{
		grlib::SystemContext::Get().FreeCpuQueryBuffer(CpuQueryBufferOffset);

		CpuQueryBufferOffset = UINT32_MAX;
	}

	if (GpuQueryBufferOffset != UINT32_MAX)
	{
		grlib::SystemContext::Get().FreeGpuQueryBuffer(GpuQueryBufferOffset);

		GpuQueryBufferOffset = UINT32_MAX;
	}

	Flags = grlib::OcclusionQueryFlag_None;
}

void grlib::OcclusionQuery::Reset()
{
	ActiveBitmap = 0;
}

void grlib::OcclusionQuery::Begin()
{
	MM_ASSERT(Flags);

	if (QueryIndex == NO_INDEX)
	{
		QueryIndex = grlib::SystemContext::Get().AllocQuery();
	}

	if (CpuQueryBufferOffset == UINT32_MAX and (Flags & grlib::OcclusionQueryFlag_CpuRead))
	{
		CpuQueryBufferOffset = grlib::SystemContext::Get().AllocCpuQueryBuffer();

		ActiveBitmap = 0;
		BufferIndex = 0;
	}

	if (GpuQueryBufferOffset == UINT32_MAX and (Flags & (grlib::OcclusionQueryFlag_GpuRead | grlib::OcclusionQueryFlag_ConditionalRendering)))
	{
		GpuQueryBufferOffset = grlib::SystemContext::Get().AllocGpuQueryBuffer();
	}

	if (QueryIndex != NO_INDEX)
	{
		grlib::PipelineVk::BeginQuery(QueryIndex, not (Flags & grlib::OcclusionQueryFlag_ConditionalRendering));
	}
}

void grlib::OcclusionQuery::End()
{
	if (QueryIndex != NO_INDEX)
	{
		grlib::PipelineVk::EndQuery(QueryIndex);
	}

	if (QueryIndex != NO_INDEX and CpuQueryBufferOffset != UINT32_MAX)
	{
		grlib::PipelineVk::CopyCpuQueryResult(QueryIndex, CpuQueryBufferOffset + (BufferIndex * grlib::QUERY_RESULT_SIZE));

		mm::Bit::Set(ActiveBitmap, BufferIndex);

		BufferIndex = 1 - BufferIndex;
	}

	if (QueryIndex != NO_INDEX and GpuQueryBufferOffset != UINT32_MAX)
	{
		grlib::PipelineVk::CopyGpuQueryResult(QueryIndex, GpuQueryBufferOffset);
	}
}

void grlib::OcclusionQuery::BeginConditionalRendering()
{
	MM_ASSERT(Flags & grlib::OcclusionQueryFlag_ConditionalRendering);

	grlib::PipelineVk::BeginConditionalRendering(QueryIndex, GpuQueryBufferOffset);
}

void grlib::OcclusionQuery::EndConditionalRendering()
{
	MM_ASSERT(Flags & grlib::OcclusionQueryFlag_ConditionalRendering);

	grlib::PipelineVk::EndConditionalRendering();
}

void grlib::OcclusionQuery::BindUniformBlock(uint32 InLocation)
{
	MM_ASSERT(Flags & grlib::OcclusionQueryFlag_GpuRead);

	if (InLocation == NO_INDEX)
	{
		return;
	}

	grlib::PipelineVk::SetGpuQueryBufferUniformBlock(InLocation, GpuQueryBufferOffset);
}

uint32 grlib::OcclusionQuery::GetSamplesPassed()
{
	MM_ASSERT(Flags & grlib::OcclusionQueryFlag_CpuRead);

	if (mm::Bit::Test(ActiveBitmap, BufferIndex))
	{
		return grlib::PipelineVk::ReadCpuQueryBuffer(CpuQueryBufferOffset + (BufferIndex * grlib::QUERY_RESULT_SIZE));
	}
	else
	{
		return 0;
	}
}
