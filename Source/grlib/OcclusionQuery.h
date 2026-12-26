#pragma once

#include "grlib.h"

#include "Debug.h"

MM_NAMESPACE(grlib)

enum OcclusionQueryFlags : uint8
{
	OcclusionQueryFlag_None = 0x0,
	OcclusionQueryFlag_CpuRead = 0x1,
	OcclusionQueryFlag_GpuRead = 0x2,
	OcclusionQueryFlag_ConditionalRendering = 0x4,
};

class OcclusionQuery : public mm::NoCopy
{
public:
	OcclusionQuery();
	~OcclusionQuery();
	void Initialize(grlib::OcclusionQueryFlags InFlags);
	void Finalize();
	void Reset();
	void Begin();
	void End();
	void BeginConditionalRendering();
	void EndConditionalRendering();
	void BindUniformBlock(uint32 InLocation);
	uint32 GetSamplesPassed();

private:
	uint32 QueryIndex = NO_INDEX;
	uint32 CpuQueryBufferOffset = UINT32_MAX;
	uint32 GpuQueryBufferOffset = UINT32_MAX;
	grlib::OcclusionQueryFlags Flags = grlib::OcclusionQueryFlag_None;
	uint8 ActiveBitmap = 0;
	uint8 BufferIndex = 0;
};

MM_NAMESPACE_END()
