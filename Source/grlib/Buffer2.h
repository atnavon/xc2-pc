#pragma once

#include "grlib.h"

#include "BaseBuffer.h"

MM_NAMESPACE(grlib)

class Buffer2 : public grlib::BaseBuffer
{
public:
	static uint32 GetStorageSize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags);
	void Initialize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void Flush();
	void Flush(uint32 InOffset, uint32 InSize);
	void FlushOld();
	void FlushOld(uint32 InOffset, uint32 InSize);
	void BindUniformBlock(uint32 InLocation) const;
	void BindUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindOldUniformBlock(uint32 InLocation) const;
	void BindOldUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindStorageBuffer(uint32 InLocation) const;
	void BindStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindOldStorageBuffer(uint32 InLocation) const;
	void BindOldStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindVertexBuffer(uint32 InLocation, uint32 InStride) const;
	void BindVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const;
	void BindVertexBufferInstanced(uint32 InLocation, uint32 InStride) const;
	void BindVertexBufferInstanced(uint32 InLocation, uint32 InOffset, uint32 InStride) const;
	void* GetBuffer();
	void* GetOldBuffer();
	uint32 GetSize() const;

private:
	uint32 BlockOffsets_Dbl[2] = {};
	uint32 BlockSize = 0;
};

MM_NAMESPACE_END()
