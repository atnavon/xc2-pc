#pragma once

#include "grlib.h"

#include "BaseBuffer.h"

MM_NAMESPACE(grlib)

class IndexBuffer : public grlib::BaseBuffer
{
public:
	void Initialize(uint32 InCount, grlib::PrimitiveType InPrimitiveType, grlib::IndexType InIndexType);
	void Initialize(const void* InData, uint32 InCount, grlib::PrimitiveType InPrimitiveType, grlib::IndexType InIndexType);
	void Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InCount, grlib::PrimitiveType InPrimitiveType, grlib::IndexType InIndexType);
	void Flush();
	void Draw() const;
	void Draw(uint32 InFirstIndex, uint32 InIndexCount);
	void DrawInstanced(uint32 InInstanceCount) const;
	void DrawInstanced(uint32 InInstanceCount, uint32 InFirstIndex, uint32 InIndexCount) const;
	void BindIndexBuffer(uint32 InOffset) const;
	void* GetBuffer();
	uint32 GetCount() const;
	uint32 GetStride() const;
	uint32 GetSize() const;

private:
	uint32 Count = 0;
	grlib::PrimitiveType PrimitiveType = grlib::PrimitiveType_TriangleList;
	grlib::IndexType IndexType = grlib::IndexType_Int8;
	uint32 Stride = 0;
};

MM_NAMESPACE_END()
