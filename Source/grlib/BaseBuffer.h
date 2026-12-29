#pragma once

#include "grlib.h"

MM_NAMESPACE(grlib)

class BaseBuffer : public mm::NoCopy
{
public:
	static uint32 GetAlignedSize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags);
	~BaseBuffer();
	void InitializeBase(const void* InData, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void InitializeBase(grlib::BaseBuffer* InBuffer, const void* InData, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags);
	void Finalize();
	void FlushBase(uint32 InOffset, uint32 InSize);
	void BindBaseUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindBaseStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
	void BindBaseVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const;
	void BindBaseVertexBufferInstanced(uint32 InLocation, uint32 InOffset, uint32 InStride) const;
	void BindBaseIndexBuffer(uint32 InOffset, grlib::IndexType InIndexType) const;
#ifndef SWITCH2_EDITION
	void BindBaseStreamOut(uint32 InLocation, uint32 InOffset, uint32 InSize) const;
#endif
	void SetDebugName(const char* InName);
	void* GetBaseBuffer();
	const void* GetBaseBuffer() const;
	uint32 GetBaseSize() const;

protected:
	VmaAllocation AllocationVk = nullptr;
	VkBuffer BufferVk = nullptr;
	uint64 DeviceAddressVk = 0;
	uint64 DeviceAddressFlagsVk = 0;
	void* Address = nullptr;
	uint32 Offset = 0;
	uint32 Size = 0;
	grlib::BufferUsageFlags UsageFlags = grlib::BufferUsageFlag_None;
	grlib::BufferAccessFlags AccessFlags = grlib::BufferAccessFlag_None;
	bool bOwned = false;
	bool bCoherent = false;
};

MM_NAMESPACE_END()
