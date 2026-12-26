#pragma once

#include "grlib.h"

#include "Buffer2.h"

#include "mm/InlineBitmap.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(grlib)

class SystemContext : public mm::PtrSingleton<grlib::SystemContext>
{
public:
	virtual ~SystemContext() override;
	void Initialize();
	void Finalize();
	void Begin();
	void End();
	void Swap();
	void BeginGlobalUniformBlock(uint32 InSize, uint32& OutOffset, void*& OutAddress);
	void FlushGlobalUniformBlock(uint32 InOffset, uint32 InSize);
	void BindGlobalUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize);
	uint32 AllocQuery();
	void FreeQuery(uint32 InIndex);
	uint32 AllocCpuQueryBuffer();
	void FreeCpuQueryBuffer(uint32 InOffset);
	uint32 GetCpuQueryResultStride();
	uint32 AllocGpuQueryBuffer();
	void FreeGpuQueryBuffer(uint32 InOffset);
	uint32 GetGpuQueryResultStride();

private:
	grlib::Buffer2 GlobalUniformBlock;
	uint32 GlobalUniformBlockCursor = 0;
	mm::InlineBitmap<grlib::QUERY_MAX> UsedQueryBitmap;
	mm::InlineBitmap<grlib::CPU_QUERY_MAX> UsedCpuQueryBufferBitmap;
	mm::InlineBitmap<grlib::GPU_QUERY_MAX> UsedGpuQueryBufferBitmap;
};

MM_NAMESPACE_END()
