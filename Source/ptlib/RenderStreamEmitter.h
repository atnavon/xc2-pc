#pragma once

#include "ptlib.h"

#include "grlib/VertexBuffer.h"

MM_NAMESPACE(ptlib)

class RenderStreamEmitter : public mm::NoCopy
{
public:
	RenderStreamEmitter();
	~RenderStreamEmitter();
	void Initialize(uint32 InElementCount, bool bInSprite);
	void Finalize();
	void* Lock();
	void Unlock(uint32 InCount);
	grlib::VertexFetch* GetVertexFetch();
	grlib::VertexBuffer* GetVertexBuffer();
	uint32 GetVertexOffset() const;
	uint32 GetVertexStride() const;

private:
	grlib::VertexFetch* VertexFetch = nullptr;
	grlib::VertexBuffer VertexBuffer;
	uint32 VertexOffset = 0;
	uint32 VertexStride = 0;
	bool bSprite = false;
};

MM_NAMESPACE_END()
