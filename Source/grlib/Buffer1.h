#pragma once

#include "grlib.h"

#include "BaseBuffer.h"

MM_NAMESPACE(grlib)

class Buffer1 : public grlib::BaseBuffer
{
public:
	static uint32 GetStorageSize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags);
	void Initialize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void Initialize(const void* InData, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void Initialize(grlib::BaseBuffer* InBuffer, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void Initialize(grlib::BaseBuffer* InBuffer, const void* InData, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void Flush();
	void Flush(uint32 InOffset, uint32 InSize);
	void BindUniformBlock(uint32 InLocation) const;
	void BindUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindStorageBuffer(uint32 InLocation) const;
	void BindStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindVertexBuffer(uint32 InLocation, uint32 InStride) const;
	void BindVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const;
	void BindVertexBufferInstanced(uint32 InLocation, uint32 InStride) const;
	void BindVertexBufferInstanced(uint32 InLocation, uint32 InOffset, uint32 InStride) const;
#ifndef SWITCH2_EDITION
	void BindStreamOut(uint32 InLocation) const;
	void BindStreamOut(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
#endif
	void* GetBuffer();
	uint32 GetSize() const;
};

MM_NAMESPACE_END()
