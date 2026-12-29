#include "BaseBuffer.h"

#include "Debug.h"
#include "Helpers.h"
#include "PipelineVk.h"
#include "State.h"

#include <vma/vk_mem_alloc.h>
#include <Volk/volk.h>

uint32 grlib::BaseBuffer::GetAlignedSize(uint32 InSize, grlib::BufferUsageFlags InUsageFlags)
{
	if (InUsageFlags & grlib::BufferUsageFlag_Uniform)
	{
		InSize = mm::Math::AlignUp(InSize, grlib::State::GetUniformBlockAlignment());
	}

	if (InUsageFlags & grlib::BufferUsageFlag_Storage)
	{
		InSize = mm::Math::AlignUp(InSize, grlib::State::GetStorageBufferAlignment());
	}

	return InSize;
}

grlib::BaseBuffer::~BaseBuffer()
{
	Finalize();
}

void grlib::BaseBuffer::InitializeBase(const void* InData, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	Finalize();

	Offset = 0;
	Size = InSize;
	UsageFlags = InUsageFlags;
	AccessFlags = InAccessFlags;
	bOwned = true;
	bCoherent = false;

	DeviceAddressFlagsVk = VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR;

	VkBufferCreateInfo BufferCreateInfo = {};

	BufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	BufferCreateInfo.size = InSize;
	BufferCreateInfo.usage = VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

	if (InUsageFlags & grlib::BufferUsageFlag_Uniform)
	{
		BufferCreateInfo.usage |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
	}

	if (InUsageFlags & grlib::BufferUsageFlag_Storage)
	{
		BufferCreateInfo.usage |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;

		DeviceAddressFlagsVk |= VK_ADDRESS_COMMAND_STORAGE_BUFFER_USAGE_BIT_KHR;
	}

	if (InUsageFlags & grlib::BufferUsageFlag_Vertex)
	{
		BufferCreateInfo.usage |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
	}

	if (InUsageFlags & grlib::BufferUsageFlag_Index)
	{
		BufferCreateInfo.usage |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
	}

#ifndef SWITCH2_EDITION
	if (InUsageFlags & grlib::BufferUsageFlag_StreamOut)
	{
		BufferCreateInfo.usage |= VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT;

		DeviceAddressFlagsVk |= VK_ADDRESS_COMMAND_TRANSFORM_FEEDBACK_BUFFER_USAGE_BIT_KHR;
	}
#endif

	if (InUsageFlags & grlib::BufferUsageFlag_TextureRead)
	{
		BufferCreateInfo.usage |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
	}

	VmaAllocationCreateInfo AllocationCreateInfo = {};

	AllocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO;

	if (InAccessFlags & grlib::BufferAccessFlag_Read)
	{
		AllocationCreateInfo.flags |= VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT;
		AllocationCreateInfo.requiredFlags |= VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
		AllocationCreateInfo.preferredFlags |= VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT;
	}
	else if (InData or (InAccessFlags & grlib::BufferAccessFlag_Write))
	{
		AllocationCreateInfo.flags |= VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
		AllocationCreateInfo.requiredFlags |= VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
		AllocationCreateInfo.preferredFlags |= VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
	}

	VmaAllocationInfo AllocationInfo;

	vmaCreateBuffer(grlib::PipelineVk::GetAllocator(), &BufferCreateInfo, &AllocationCreateInfo, &BufferVk, &AllocationVk, &AllocationInfo);

	if (BufferCreateInfo.usage & VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT)
	{
		VkBufferDeviceAddressInfo DeviceAddressInfo = {};

		DeviceAddressInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
		DeviceAddressInfo.buffer = BufferVk;

		DeviceAddressVk = vkGetBufferDeviceAddress(grlib::PipelineVk::GetDevice(), &DeviceAddressInfo);
	}

	VkMemoryPropertyFlags MemporyPropertyFlags = {};

	vmaGetAllocationMemoryProperties(grlib::PipelineVk::GetAllocator(), AllocationVk, &MemporyPropertyFlags);

	if (MemporyPropertyFlags & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)
	{
		bCoherent = true;
	}

	Address = AllocationInfo.pMappedData;

	if (InData)
	{
		mm::Mem::Copy(Address, InData, Size);

		if (not bCoherent)
		{
			vmaFlushAllocation(grlib::PipelineVk::GetAllocator(), AllocationVk, Offset, InSize);
		}
	}
}

void grlib::BaseBuffer::InitializeBase(grlib::BaseBuffer* InBuffer, const void* InData, uint32 InOffset, uint32 InSize, grlib::BufferUsageFlags InUsageFlags, grlib::BufferAccessFlags InAccessFlags)
{
	Finalize();

	MM_ASSERT(InBuffer->bOwned);
	MM_ASSERT((InBuffer->UsageFlags & InUsageFlags) == InUsageFlags);
	MM_ASSERT((InBuffer->AccessFlags & InAccessFlags) == InAccessFlags);
	MM_ASSERT(InOffset == GetAlignedSize(InOffset, InUsageFlags));
	MM_ASSERT((InOffset + InSize) <= InBuffer->Size);

	AllocationVk = InBuffer->AllocationVk;
	BufferVk = InBuffer->BufferVk;
	DeviceAddressVk = InBuffer->DeviceAddressVk + InOffset;
	DeviceAddressFlagsVk = InBuffer->DeviceAddressFlagsVk;

	Offset = InOffset;
	Size = InSize;
	UsageFlags = InUsageFlags;
	AccessFlags = InAccessFlags;
	bOwned = false;
	bCoherent = InBuffer->bCoherent;
	Address = mm::Mem::Offset(InBuffer->Address, Offset);

	if (InData)
	{
		MM_ASSERT(InBuffer->AccessFlags == grlib::BufferAccessFlag_Write);

		mm::Mem::Copy(Address, InData, Size);

		if (not bCoherent)
		{
			vmaFlushAllocation(grlib::PipelineVk::GetAllocator(), AllocationVk, Offset, InSize);
		}
	}
}

void grlib::BaseBuffer::Finalize()
{
	if (BufferVk)
	{
		if (bOwned)
		{
			grlib::PipelineVk::DelayedFree(BufferVk, AllocationVk);
		}

		BufferVk = nullptr;
		AllocationVk = nullptr;
		DeviceAddressVk = 0;
		DeviceAddressFlagsVk = 0;
	}

	Address = nullptr;
	Offset = 0;
	Size = 0;
	UsageFlags = grlib::BufferUsageFlag_None;
	AccessFlags = grlib::BufferAccessFlag_None;
	bOwned = false;
	bCoherent = false;
}

void grlib::BaseBuffer::FlushBase(uint32 InOffset, uint32 InSize)
{
	MM_ASSERT(AccessFlags & grlib::BufferAccessFlag_Write);

	if (not bCoherent)
	{
		vmaFlushAllocation(grlib::PipelineVk::GetAllocator(), AllocationVk, Offset + InOffset, InSize);
	}
}

void grlib::BaseBuffer::BindBaseUniformBlock(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(UsageFlags & grlib::BufferUsageFlag_Uniform);

	MM_ASSERT(BufferVk);

	grlib::PipelineVk::SetUniformBlock(InLocation, DeviceAddressVk + InOffset);
}

void grlib::BaseBuffer::BindBaseStorageBuffer(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(UsageFlags & grlib::BufferUsageFlag_Storage);

	MM_ASSERT(BufferVk);

	grlib::PipelineVk::SetStorageBuffer(InLocation, DeviceAddressVk + InOffset);
}

void grlib::BaseBuffer::BindBaseVertexBuffer(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(UsageFlags & grlib::BufferUsageFlag_Vertex);

	MM_ASSERT(BufferVk);

	grlib::PipelineVk::SetVertexBuffer(InLocation, DeviceAddressVk + InOffset, Size - InOffset, DeviceAddressFlagsVk, InStride, false);
}

void grlib::BaseBuffer::BindBaseVertexBufferInstanced(uint32 InLocation, uint32 InOffset, uint32 InStride) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(UsageFlags & grlib::BufferUsageFlag_Vertex);

	MM_ASSERT(BufferVk);

	grlib::PipelineVk::SetVertexBuffer(InLocation, DeviceAddressVk + InOffset, Size - InOffset, DeviceAddressFlagsVk, InStride, true);
}

void grlib::BaseBuffer::BindBaseIndexBuffer(uint32 InOffset, grlib::IndexType InIndexType) const
{
	MM_ASSERT(UsageFlags & grlib::BufferUsageFlag_Index);

	MM_ASSERT(BufferVk);

	grlib::PipelineVk::SetIndexBuffer(DeviceAddressVk + InOffset, Size - InOffset, DeviceAddressFlagsVk, grlib::GetIndexTypeVk(InIndexType));
}

#ifndef SWITCH2_EDITION
void grlib::BaseBuffer::BindBaseStreamOut(uint32 InLocation, uint32 InOffset, uint32 InSize) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(UsageFlags & grlib::BufferUsageFlag_StreamOut);

	MM_ASSERT(BufferVk);

	grlib::PipelineVk::SetStreamOutBuffer(InLocation, DeviceAddressVk + InOffset, Size - InOffset, DeviceAddressFlagsVk);
}
#endif

void grlib::BaseBuffer::SetDebugName(const char* InName)
{
	vmaSetAllocationName(grlib::PipelineVk::GetAllocator(), AllocationVk, InName);

	grlib::Debug::SetObjectName(VK_OBJECT_TYPE_BUFFER, BufferVk, InName);
}

void* grlib::BaseBuffer::GetBaseBuffer()
{
	MM_ASSERT(Address);

	return Address;
}

const void* grlib::BaseBuffer::GetBaseBuffer() const
{
	MM_ASSERT(Address);

	return Address;
}

uint32 grlib::BaseBuffer::GetBaseSize() const
{
	return Size;
}
