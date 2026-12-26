#include "TextureReadBuffer.h"

#include "Helpers.h"
#include "PipelineVk.h"
#include "Texture.h"

#include <Volk/volk.h>

void grlib::TextureReadBuffer::Initialize(uint32 InSize)
{
	InitializeBase(nullptr, InSize, grlib::BufferUsageFlag_TextureRead, grlib::BufferAccessFlag_Read);
}

void grlib::TextureReadBuffer::Read(grlib::Texture* InTexture, uint32 InOffset, uint32 InLevel)
{
	VkDeviceMemoryImageCopyKHR Region = {};

	Region.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_IMAGE_COPY_KHR;
	Region.addressRange.address = DeviceAddressVk + InOffset;
	Region.addressRange.size = Size - InOffset;
	Region.addressFlags = DeviceAddressFlagsVk;
	Region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	Region.imageSubresource.mipLevel = InLevel;
	Region.imageSubresource.baseArrayLayer = 0;
	Region.imageSubresource.layerCount = 1;
	Region.imageLayout = VK_IMAGE_LAYOUT_GENERAL;
	Region.imageExtent.width = mm::Math::Max(InTexture->GetWidth() >> InLevel, 1);
	Region.imageExtent.height = mm::Math::Max(InTexture->GetHeight() >> InLevel, 1);
	Region.imageExtent.depth = mm::Math::Max(InTexture->GetDepth() >> InLevel, 1);

	VkCopyDeviceMemoryImageInfoKHR CopyInfo = {};

	CopyInfo.sType = VK_STRUCTURE_TYPE_COPY_DEVICE_MEMORY_IMAGE_INFO_KHR;
	CopyInfo.image = InTexture->GetImageVk();
	CopyInfo.regionCount = 1;
	CopyInfo.pRegions = &Region;

	VkMemoryBarrier2 MemoryBarrierInfo = {};

	MemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
	MemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
	MemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
	MemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
	MemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.memoryBarrierCount = 1;
	DependencyInfo.pMemoryBarriers = &MemoryBarrierInfo;

	vkCmdPipelineBarrier2(grlib::PipelineVk::GetTailCommandBuffer(), &DependencyInfo);

	vkCmdCopyImageToMemoryKHR(grlib::PipelineVk::GetTailCommandBuffer(), &CopyInfo);
}

void grlib::TextureReadBuffer::Read(grlib::Texture* InTexture, uint32 InOffset, uint32 InLevel, uint32 InX, uint32 InY, uint32 InZ, uint32 InWidth, uint32 InHeight, uint32 InDepth)
{
	VkDeviceMemoryImageCopyKHR Region = {};

	Region.sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_IMAGE_COPY_KHR;
	Region.addressRange.address = DeviceAddressVk + InOffset;
	Region.addressRange.size = Size - InOffset;
	Region.addressFlags = DeviceAddressFlagsVk;
	Region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	Region.imageSubresource.mipLevel = InLevel;
	Region.imageSubresource.baseArrayLayer = 0;
	Region.imageSubresource.layerCount = 1;
	Region.imageLayout = VK_IMAGE_LAYOUT_GENERAL;
	Region.imageOffset.x = InX;
	Region.imageOffset.y = InY;
	Region.imageOffset.z = InZ;
	Region.imageExtent.width = InWidth;
	Region.imageExtent.height = InHeight;
	Region.imageExtent.depth = InDepth;

	VkCopyDeviceMemoryImageInfoKHR CopyInfo = {};

	CopyInfo.sType = VK_STRUCTURE_TYPE_COPY_DEVICE_MEMORY_IMAGE_INFO_KHR;
	CopyInfo.image = InTexture->GetImageVk();
	CopyInfo.regionCount = 1;
	CopyInfo.pRegions = &Region;

	VkMemoryBarrier2 MemoryBarrierInfo = {};

	MemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
	MemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
	MemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
	MemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
	MemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.memoryBarrierCount = 1;
	DependencyInfo.pMemoryBarriers = &MemoryBarrierInfo;

	vkCmdPipelineBarrier2(grlib::PipelineVk::GetTailCommandBuffer(), &DependencyInfo);

	vkCmdCopyImageToMemoryKHR(grlib::PipelineVk::GetTailCommandBuffer(), &CopyInfo);
}

const void* grlib::TextureReadBuffer::GetBuffer() const
{
	return GetBaseBuffer();
}

uint32 grlib::TextureReadBuffer::GetSize()
{
	return GetBaseSize();
}
