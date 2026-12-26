#pragma once

#include "grlib.h"

#include "BaseBuffer.h"

MM_NAMESPACE(grlib)

class InstanceBuffer2 : public grlib::BaseBuffer
{
public:
	void Initialize(uint32 InSize, grlib::BufferAccessFlags InAccessFlags);
	void Begin();
	void* BeginWrite(uint32* OutOffset = nullptr, uint32 Alignment = 0);
	void EndWrite(uint32 InSize);
	void Flush();
	void BindVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const;

private:
	uint32 BlockSize = 0;
	uint32 BlockOffset = 0;
	uint32 WrittenSize = 0;
	uint32 FlushedSize = 0;
};

MM_NAMESPACE_END()
