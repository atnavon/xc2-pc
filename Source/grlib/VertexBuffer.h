#pragma once

#include "grlib.h"

#include "BaseBuffer.h"

MM_NAMESPACE(grlib)

class VertexBuffer : public grlib::BaseBuffer
{
public:
	void Initialize(uint32 InCount, uint32 InStride);
	void Initialize(const void* InData, uint32 InCount, uint32 InStride);
	void Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InCount, uint32 InStride);
	void Flush();
	void BindVertexBuffer(uint32 InLocation, uint32 InFirstElement) const;
	void* GetBuffer();
	uint32 GetCount() const;
	uint32 GetStride() const;
	uint32 GetSize() const;

private:
	uint32 Count = 0;
	uint32 Stride = 0;
};

MM_NAMESPACE_END()
