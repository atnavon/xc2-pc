#include "PipelineVk.h"

#include "Debug.h"
#include "Helpers.h"

#include "mm/InlineVector.h"
#include "mm/Lock.h"

#include <vma/vk_mem_alloc.h>
#include <Volk/volk.h>

template <typename TType, uint32 TSize>
static bool CacheUpdate(TType(&InBoundState)[TSize], const TType(&InState)[TSize], uint32 InDirtyFlag)
{
	if (InDirtyFlag & 0x2)
	{
		mm::Mem::UpdateN(InBoundState, InState, TSize);

		return true;
	}
	else if (InDirtyFlag & 0x1)
	{
		return mm::Mem::UpdateN(InBoundState, InState, TSize);
	}
	else
	{
		return false;
	}
}

template <typename TType> requires (C_Scalar<TType>)
static bool CacheUpdate(TType& InBoundState, const TType& InState, uint32 InDirtyFlag)
{
	if (InDirtyFlag & 0x2)
	{
		InBoundState = InState;

		return true;
	}
	else if (InDirtyFlag & 0x1)
	{
		return mm::Mem::Update(InBoundState, InState);
	}
	else
	{
		return false;
	}
}

template <typename TType> requires (not C_Scalar<TType> and not C_Array<TType>)
static bool CacheUpdate(TType& InBoundState, const TType& InState, uint32 InDirtyFlag)
{
	if (InDirtyFlag & 0x2)
	{
		mm::Mem::UpdateN(&InBoundState, &InState, 1);

		return true;
	}
	else if (InDirtyFlag & 0x1)
	{
		return mm::Mem::UpdateN(&InBoundState, &InState, 1);
	}
	else
	{
		return false;
	}
}

static void BeginLabel(VkCommandBuffer InCommandBuffer, const char* InName)
{
#if GRLIB_PROFILE
	VkDebugUtilsLabelEXT Label = {};

	Label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
	Label.pLabelName = InName;

	vkCmdBeginDebugUtilsLabelEXT(InCommandBuffer, &Label);
#endif
}

static void EndLabel(VkCommandBuffer InCommandBuffer)
{
#if GRLIB_PROFILE
	vkCmdEndDebugUtilsLabelEXT(InCommandBuffer);
#endif
}

void grlib::PipelineVk::Initialize(VkInstance InInstanceVk, VkPhysicalDevice InPhysicalDeviceVk, VkDevice InDeviceVk, VmaAllocator InAllocatorVk, uint32 InQueueFamilyIndex, VkQueue InQueueVk)
{
	InstanceVk = InInstanceVk;
	DeviceVk = InDeviceVk;
	PhysicalDeviceVk = InPhysicalDeviceVk;
	AllocatorVk = InAllocatorVk;
	GraphicsQueueFamilyIndex = InQueueFamilyIndex;
	GraphicsQueueVk = InQueueVk;

	VkPhysicalDeviceDescriptorHeapPropertiesEXT DescriptorHeapProperties = {};

	DescriptorHeapProperties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_PROPERTIES_EXT;

	VkPhysicalDeviceProperties2 PhysicalDeviceProperties = {};

	PhysicalDeviceProperties.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2;
	PhysicalDeviceProperties.pNext = &DescriptorHeapProperties;

	vkGetPhysicalDeviceProperties2(PhysicalDeviceVk, &PhysicalDeviceProperties);

	VendorId = PhysicalDeviceProperties.properties.vendorID;

	UniformBlockAlignment = PhysicalDeviceProperties.properties.limits.minUniformBufferOffsetAlignment;
	StorageBufferAlignment = PhysicalDeviceProperties.properties.limits.minStorageBufferOffsetAlignment;

	if (VendorId == grlib::VENDOR_ID_NVIDIA)
	{
		for (uint32 i = 0; i < grlib::Format_COUNT; ++i)
		{
			VkFormat FormatVk = grlib::GetFormatVk(grlib::Format(i));

			if (FormatVk == VK_FORMAT_UNDEFINED)
			{
				continue;
			}

			VkPhysicalDeviceSparseImageFormatInfo2 FormatInfo = {};

			FormatInfo.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SPARSE_IMAGE_FORMAT_INFO_2;
			FormatInfo.format = FormatVk;
			FormatInfo.type = VK_IMAGE_TYPE_2D;
			FormatInfo.samples = VK_SAMPLE_COUNT_1_BIT;
			FormatInfo.usage = VK_IMAGE_USAGE_SAMPLED_BIT;
			FormatInfo.tiling = VK_IMAGE_TILING_OPTIMAL;

			mm::InlineVector<VkSparseImageFormatProperties2, 4> FormatProperties;
			uint32 FormatPropertyCount = 0;

			vkGetPhysicalDeviceSparseImageFormatProperties2(PhysicalDeviceVk, &FormatInfo, &FormatPropertyCount, nullptr);

			FormatPropertyCount = mm::Math::Min(FormatPropertyCount, FormatProperties.GetCapacity());
			FormatProperties.Resize(FormatPropertyCount);

			for (uint32 j = 0; j < FormatPropertyCount; ++j)
			{
				FormatProperties[j].sType = VK_STRUCTURE_TYPE_SPARSE_IMAGE_FORMAT_PROPERTIES_2;
			}

			vkGetPhysicalDeviceSparseImageFormatProperties2(PhysicalDeviceVk, &FormatInfo, &FormatPropertyCount, FormatProperties.GetData());

			for (uint32 j = 0; j < FormatProperties.GetSize(); ++j)
			{
				if (FormatProperties[j].properties.aspectMask == VK_IMAGE_ASPECT_COLOR_BIT)
				{
					SparseTexturePageSizesX[i] = FormatProperties[j].properties.imageGranularity.width;
					SparseTexturePageSizesY[i] = FormatProperties[j].properties.imageGranularity.height;

					break;
				}
			}
		}
	}

	ResourceHeapReservedSize = DescriptorHeapProperties.minResourceHeapReservedRange;
	SamplerHeapReservedSize = DescriptorHeapProperties.minSamplerHeapReservedRange;
	ImageDescriptorSize = DescriptorHeapProperties.imageDescriptorSize;
	SamplerDescriptorSize = DescriptorHeapProperties.samplerDescriptorSize;
	ResourceHeapSize = mm::Math::AlignUp<uint32>(grlib::VK_IMAGE_DESCRIPTOR_MAX * ImageDescriptorSize, DescriptorHeapProperties.resourceHeapAlignment);
	SamplerHeapSize = mm::Math::AlignUp<uint32>(grlib::VK_SAMPLER_DESCRIPTOR_MAX * SamplerDescriptorSize, DescriptorHeapProperties.samplerHeapAlignment);

	VkBufferCreateInfo ResourceHeapCreateInfo = {};

	ResourceHeapCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	ResourceHeapCreateInfo.size = ResourceHeapSize + ResourceHeapReservedSize;
	ResourceHeapCreateInfo.usage = VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

	VmaAllocationCreateInfo ResourceHeapAllocationCreateInfo = {};

	ResourceHeapAllocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
	ResourceHeapAllocationCreateInfo.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
	ResourceHeapAllocationCreateInfo.requiredFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

	VmaAllocationInfo ResourceHeapAllocationInfo = {};

	vmaCreateBuffer(AllocatorVk, &ResourceHeapCreateInfo, &ResourceHeapAllocationCreateInfo, &ResourceHeapVk, &ResourceHeapAllocationVk, &ResourceHeapAllocationInfo);

	VkBufferDeviceAddressInfo ResourceHeapDeviceAddressInfo = {};

	ResourceHeapDeviceAddressInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
	ResourceHeapDeviceAddressInfo.buffer = ResourceHeapVk;

	ResourceHeapDeviceAddressVk = vkGetBufferDeviceAddress(DeviceVk, &ResourceHeapDeviceAddressInfo);
	ResourceHeapAddress = ResourceHeapAllocationInfo.pMappedData;

	VkBufferCreateInfo SamplerHeapCreateInfo = {};

	SamplerHeapCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	SamplerHeapCreateInfo.size = SamplerHeapSize + SamplerHeapReservedSize;
	SamplerHeapCreateInfo.usage = VK_BUFFER_USAGE_DESCRIPTOR_HEAP_BIT_EXT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

	VmaAllocationCreateInfo SamplerHeapAllocationCreateInfo = {};

	SamplerHeapAllocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
	SamplerHeapAllocationCreateInfo.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
	SamplerHeapAllocationCreateInfo.requiredFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

	VmaAllocationInfo SamplerHeapAllocationInfo = {};

	vmaCreateBuffer(AllocatorVk, &SamplerHeapCreateInfo, &SamplerHeapAllocationCreateInfo, &SamplerHeapVk, &SamplerHeapAllocationVk, &SamplerHeapAllocationInfo);

	VkBufferDeviceAddressInfo SamplerHeapDeviceAddressInfo = {};

	SamplerHeapDeviceAddressInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
	SamplerHeapDeviceAddressInfo.buffer = SamplerHeapVk;

	SamplerHeapDeviceAddressVk = vkGetBufferDeviceAddress(DeviceVk, &SamplerHeapDeviceAddressInfo);
	SamplerHeapAddress = SamplerHeapAllocationInfo.pMappedData;

	DelayedFreeList_Tri[0].Initialize(grlib::Mem_System, 512);
	DelayedFreeList_Tri[1].Initialize(grlib::Mem_System, 512);
	DelayedFreeList_Tri[2].Initialize(grlib::Mem_System, 512);

	VkQueryPoolCreateInfo QueryPoolCreateInfo = {};

	QueryPoolCreateInfo.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
	QueryPoolCreateInfo.queryType = VK_QUERY_TYPE_OCCLUSION;
	QueryPoolCreateInfo.queryCount = grlib::QUERY_MAX;

	vkCreateQueryPool(DeviceVk, &QueryPoolCreateInfo, nullptr, &QueryPoolVk);

	grlib::Debug::SetObjectName(VK_OBJECT_TYPE_QUERY_POOL, QueryPoolVk, "Query pool");

	uint32 GpuQueryResultStride = mm::Math::AlignUp(grlib::QUERY_RESULT_SIZE, UniformBlockAlignment);

	VkBufferCreateInfo GpuQueryBufferCreateInfo = {};

	GpuQueryBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	GpuQueryBufferCreateInfo.size = GpuQueryResultStride * grlib::GPU_QUERY_MAX;
	GpuQueryBufferCreateInfo.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

	VmaAllocationCreateInfo GpuQueryBufferAllocationCreateInfo = {};

	vmaCreateBuffer(AllocatorVk, &GpuQueryBufferCreateInfo, &GpuQueryBufferAllocationCreateInfo, &GpuQueryBufferVk, &GpuQueryBufferAllocationVk, nullptr);

	grlib::Debug::SetObjectName(VK_OBJECT_TYPE_BUFFER, GpuQueryBufferVk, "GPU occlusion query");

	VkBufferDeviceAddressInfo GpuQueryBufferDeviceAddressInfo = {};

	GpuQueryBufferDeviceAddressInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
	GpuQueryBufferDeviceAddressInfo.buffer = GpuQueryBufferVk;

	GpuQueryBufferDeviceAddressVk = vkGetBufferDeviceAddress(DeviceVk, &GpuQueryBufferDeviceAddressInfo);

	uint32 CpuQueryResultStride = grlib::QUERY_RESULT_SIZE * 2;

	VkBufferCreateInfo CpuQueryBufferCreateInfo = {};

	CpuQueryBufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	CpuQueryBufferCreateInfo.size = CpuQueryResultStride * grlib::CPU_QUERY_MAX;
	CpuQueryBufferCreateInfo.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

	VmaAllocationCreateInfo CpuQueryBufferAllocationCreateInfo = {};

	CpuQueryBufferAllocationCreateInfo.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT;
	CpuQueryBufferAllocationCreateInfo.requiredFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT;

	VmaAllocationInfo CpuQueryBufferAllocationInfo = {};

	vmaCreateBuffer(AllocatorVk, &CpuQueryBufferCreateInfo, &CpuQueryBufferAllocationCreateInfo, &CpuQueryBufferVk, &CpuQueryBufferAllocationVk, &CpuQueryBufferAllocationInfo);

	CpuQueryBufferAddress = CpuQueryBufferAllocationInfo.pMappedData;

	grlib::Debug::SetObjectName(VK_OBJECT_TYPE_BUFFER, CpuQueryBufferVk, "CPU occlusion query");

	VkBufferDeviceAddressInfo CpuQueryBufferDeviceAddressInfo = {};

	CpuQueryBufferDeviceAddressInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
	CpuQueryBufferDeviceAddressInfo.buffer = CpuQueryBufferVk;

	CpuQueryBufferDeviceAddressVk = vkGetBufferDeviceAddress(DeviceVk, &CpuQueryBufferDeviceAddressInfo);

	VkCommandPoolCreateInfo CommandPoolCreateInfo = {};

	CommandPoolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	CommandPoolCreateInfo.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;
	CommandPoolCreateInfo.queueFamilyIndex = GraphicsQueueFamilyIndex;

	for (uint32 i = 0; i < 3; ++i)
	{
		vkCreateCommandPool(DeviceVk, &CommandPoolCreateInfo, nullptr, &TransferCommandPoolsVk[i]);

		VkCommandBufferAllocateInfo CommandBufferAllocateInfo = {};

		CommandBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		CommandBufferAllocateInfo.commandPool = TransferCommandPoolsVk[i];
		CommandBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		CommandBufferAllocateInfo.commandBufferCount = 1;

		vkAllocateCommandBuffers(DeviceVk, &CommandBufferAllocateInfo, &TransferCommandBuffersVk[i]);
	}

	for (uint32 i = 0; i < 2; ++i)
	{
		vkCreateCommandPool(DeviceVk, &CommandPoolCreateInfo, nullptr, &RenderCommandPoolVk_Dbl[i]);

		VkCommandBufferAllocateInfo CommandBufferAllocateInfo = {};

		CommandBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		CommandBufferAllocateInfo.commandPool = RenderCommandPoolVk_Dbl[i];
		CommandBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		CommandBufferAllocateInfo.commandBufferCount = 1;

		vkAllocateCommandBuffers(DeviceVk, &CommandBufferAllocateInfo, &RenderCommandBufferVk_Dbl[i]);
		vkAllocateCommandBuffers(DeviceVk, &CommandBufferAllocateInfo, &TailCommandBufferVk_Dbl[i]);
	}

	VkCommandBufferInheritanceInfo CommandBufferInheritanceInfo = {};

	CommandBufferInheritanceInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

	VkCommandBufferBeginInfo CommandBufferBeginInfo = {};

	CommandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	CommandBufferBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
	CommandBufferBeginInfo.pInheritanceInfo = &CommandBufferInheritanceInfo;

	vkBeginCommandBuffer(TransferCommandBuffersVk[TransferCommandBufferIndex], &CommandBufferBeginInfo);

	TransferCommandBufferVk = TransferCommandBuffersVk[TransferCommandBufferIndex];
}

void grlib::PipelineVk::Finalize()
{
	FlushDelayedFree(0);
	FlushDelayedFree(1);
	FlushDelayedFree(2);

	DelayedFreeList_Tri[0].Finalize();
	DelayedFreeList_Tri[1].Finalize();
	DelayedFreeList_Tri[2].Finalize();

	for (uint32 i = 0; i < 2; ++i)
	{
		vkFreeCommandBuffers(DeviceVk, RenderCommandPoolVk_Dbl[i], 1, &TailCommandBufferVk_Dbl[i]);
		vkFreeCommandBuffers(DeviceVk, RenderCommandPoolVk_Dbl[i], 1, &RenderCommandBufferVk_Dbl[i]);
		vkDestroyCommandPool(DeviceVk, RenderCommandPoolVk_Dbl[i], nullptr);
	}

	for (uint32 i = 0; i < 3; ++i)
	{
		vkFreeCommandBuffers(DeviceVk, TransferCommandPoolsVk[i], 1, &TransferCommandBuffersVk[i]);
		vkDestroyCommandPool(DeviceVk, TransferCommandPoolsVk[i], nullptr);
	}

	vmaDestroyBuffer(AllocatorVk, CpuQueryBufferVk, CpuQueryBufferAllocationVk);
	vmaDestroyBuffer(AllocatorVk, GpuQueryBufferVk, GpuQueryBufferAllocationVk);

	vkDestroyQueryPool(DeviceVk, QueryPoolVk, nullptr);

	vmaDestroyBuffer(AllocatorVk, SamplerHeapVk, SamplerHeapAllocationVk);
	vmaDestroyBuffer(AllocatorVk, ResourceHeapVk, ResourceHeapAllocationVk);
}

void grlib::PipelineVk::DelayedFree(VmaAllocation InAllocationVk)
{
	uint32 ListIndex = grlib::TriNow;

	MM_SCOPED_LOCK(DelayedFreeLock_Tri[ListIndex]);

	grlib::PipelineVkDelayedFree& DelayedFree = DelayedFreeList_Tri[ListIndex].Add();

	DelayedFree.ObjectTypeVk = VK_OBJECT_TYPE_DEVICE_MEMORY;
	DelayedFree.DeviceMemory.AllocationVk = InAllocationVk;
}

void grlib::PipelineVk::DelayedFree(VkBuffer InBufferVk, VmaAllocation InAllocationVk)
{
	uint32 ListIndex = grlib::TriNow;

	MM_SCOPED_LOCK(DelayedFreeLock_Tri[ListIndex]);

	grlib::PipelineVkDelayedFree& DelayedFree = DelayedFreeList_Tri[ListIndex].Add();

	DelayedFree.ObjectTypeVk = VK_OBJECT_TYPE_BUFFER;
	DelayedFree.Buffer.AllocationVk = InAllocationVk;
	DelayedFree.Buffer.BufferVk = InBufferVk;
}

void grlib::PipelineVk::DelayedFree(VkImage InImageVk, VmaAllocation InAllocationVk)
{
	uint32 ListIndex = grlib::TriNow;

	MM_SCOPED_LOCK(DelayedFreeLock_Tri[ListIndex]);

	grlib::PipelineVkDelayedFree& DelayedFree = DelayedFreeList_Tri[ListIndex].Add();

	DelayedFree.ObjectTypeVk = VK_OBJECT_TYPE_IMAGE;
	DelayedFree.Image.AllocationVk = InAllocationVk;
	DelayedFree.Image.ImageVk = InImageVk;
}

void grlib::PipelineVk::DelayedFree(VkImageView InImageViewVk)
{
	uint32 ListIndex = grlib::TriNow;

	MM_SCOPED_LOCK(DelayedFreeLock_Tri[ListIndex]);

	grlib::PipelineVkDelayedFree& DelayedFree = DelayedFreeList_Tri[ListIndex].Add();

	DelayedFree.ObjectTypeVk = VK_OBJECT_TYPE_IMAGE_VIEW;
	DelayedFree.ImageView.ImageViewVk = InImageViewVk;
}

void grlib::PipelineVk::DelayedFree(VkShaderEXT InShaderVk)
{
	uint32 ListIndex = grlib::TriNow;

	MM_SCOPED_LOCK(DelayedFreeLock_Tri[ListIndex]);

	grlib::PipelineVkDelayedFree& DelayedFree = DelayedFreeList_Tri[ListIndex].Add();

	DelayedFree.ObjectTypeVk = VK_OBJECT_TYPE_SHADER_EXT;
	DelayedFree.Shader.ShaderVk = InShaderVk;
}

void grlib::PipelineVk::FlushDelayedFree(uint32 InListIndex)
{
	MM_SCOPED_LOCK(DelayedFreeLock_Tri[InListIndex]);

	for (auto Iter = DelayedFreeList_Tri[InListIndex].Iter(); Iter; ++Iter)
	{
		grlib::PipelineVkDelayedFree& DelayedFree = *Iter;

		switch (DelayedFree.ObjectTypeVk)
		{
			case VK_OBJECT_TYPE_DEVICE_MEMORY:
			{
				vmaFreeMemory(AllocatorVk, DelayedFree.DeviceMemory.AllocationVk);

				break;
			}
			case VK_OBJECT_TYPE_BUFFER:
			{
				if (DelayedFree.Buffer.AllocationVk)
				{
					vmaDestroyBuffer(AllocatorVk, DelayedFree.Buffer.BufferVk, DelayedFree.Buffer.AllocationVk);
				}
				else
				{
					vkDestroyBuffer(DeviceVk, DelayedFree.Buffer.BufferVk, nullptr);
				}

				break;
			}
			case VK_OBJECT_TYPE_IMAGE:
			{
				if (DelayedFree.Image.AllocationVk)
				{
					vmaDestroyImage(AllocatorVk, DelayedFree.Image.ImageVk, DelayedFree.Image.AllocationVk);
				}
				else
				{
					vkDestroyImage(DeviceVk, DelayedFree.Image.ImageVk, nullptr);
				}

				break;
			}
			case VK_OBJECT_TYPE_IMAGE_VIEW:
			{
				vkDestroyImageView(DeviceVk, DelayedFree.ImageView.ImageViewVk, nullptr);

				break;
			}
			case VK_OBJECT_TYPE_SHADER_EXT:
			{
				vkDestroyShaderEXT(DeviceVk, DelayedFree.Shader.ShaderVk, nullptr);

				break;
			}
			case VK_OBJECT_TYPE_DESCRIPTOR_SET:
			{
				if (DelayedFree.Descriptor.bSampler)
				{
					SamplerDescriptorBitmap.Clear(DelayedFree.Descriptor.Index);

					if (DelayedFree.Descriptor.CustomBorderColorIndex != NO_INDEX)
					{
						vkUnregisterCustomBorderColorEXT(DeviceVk, DelayedFree.Descriptor.CustomBorderColorIndex);
					}
				}
				else
				{
					ImageDescriptorBitmap.Clear(DelayedFree.Descriptor.Index);
				}

				break;
			}
			default:
			{
				MM_UNREACHABLE();
			}
		}

		Iter.RemoveCurrent();
	}
}

void grlib::PipelineVk::FlushQueryCopies()
{
	if (PendingQueryCopies.IsEmpty())
	{
		return;
	}

	EndRendering();

	for (uint32 i = 0; i < PendingQueryCopies.GetSize(); ++i)
	{
		VkStridedDeviceAddressRangeKHR Range = {};

		Range.address = GpuQueryBufferDeviceAddressVk + PendingQueryCopies[i].Offset;
		Range.size = grlib::QUERY_RESULT_SIZE;
		Range.stride = grlib::QUERY_RESULT_SIZE;

		vkCmdCopyQueryPoolResultsToMemoryKHR(RenderCommandBufferVk, QueryPoolVk, PendingQueryCopies[i].QueryIndex, 1, &Range, VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR, VK_QUERY_RESULT_WAIT_BIT);
	}

	PendingQueryCopies.Clear();

	VkMemoryBarrier2 MemoryBarrierInfo = {};

	MemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
	MemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
	MemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
	MemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	MemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.memoryBarrierCount = 1;
	DependencyInfo.pMemoryBarriers = &MemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &DependencyInfo);
}

void grlib::PipelineVk::Begin()
{
	RenderCommandBufferVk = RenderCommandBufferVk_Dbl[grlib::DblNow];
	TailCommandBufferVk = TailCommandBufferVk_Dbl[grlib::DblNow];

	vkResetCommandPool(DeviceVk, RenderCommandPoolVk_Dbl[grlib::DblNow], 0);

	VkCommandBufferInheritanceInfo CommandBufferInheritanceInfo = {};

	CommandBufferInheritanceInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

	VkCommandBufferBeginInfo CommandBufferBeginInfo = {};

	CommandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	CommandBufferBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
	CommandBufferBeginInfo.pInheritanceInfo = &CommandBufferInheritanceInfo;

	vkBeginCommandBuffer(RenderCommandBufferVk, &CommandBufferBeginInfo);
	vkBeginCommandBuffer(TailCommandBufferVk, &CommandBufferBeginInfo);

	vkCmdResetQueryPool(RenderCommandBufferVk, QueryPoolVk, 0, grlib::QUERY_MAX);

	State = grlib::PipelineVkState();

	Invalidate();
}

void grlib::PipelineVk::End()
{
	FlushQueryCopies();

	VkMemoryBarrier MemoryBarrierInfo = {};

	MemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER;
	MemoryBarrierInfo.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
	MemoryBarrierInfo.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;

	vkCmdPipelineBarrier(TransferCommandBufferVk, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 1, &MemoryBarrierInfo, 0, nullptr, 0, nullptr);

	VkMemoryBarrier2 HostReadMemoryBarrierInfo = {};

	HostReadMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
	HostReadMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
	HostReadMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	HostReadMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_HOST_BIT;
	HostReadMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_HOST_READ_BIT;

	VkDependencyInfo HostReadDependencyInfo = {};

	HostReadDependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	HostReadDependencyInfo.memoryBarrierCount = 1;
	HostReadDependencyInfo.pMemoryBarriers = &HostReadMemoryBarrierInfo;

	vkCmdPipelineBarrier2(TailCommandBufferVk, &HostReadDependencyInfo);

	vkEndCommandBuffer(TransferCommandBufferVk);
	vkEndCommandBuffer(RenderCommandBufferVk);
	vkEndCommandBuffer(TailCommandBufferVk);

	TransferCommandBufferIndex = (TransferCommandBufferIndex + 1) % 3;
	TransferCommandBufferVk = TransferCommandBuffersVk[TransferCommandBufferIndex];
	RenderCommandBufferVk = nullptr;
	TailCommandBufferVk = nullptr;

	vkResetCommandPool(DeviceVk, TransferCommandPoolsVk[TransferCommandBufferIndex], 0);

	VkCommandBufferInheritanceInfo CommandBufferInheritanceInfo = {};

	CommandBufferInheritanceInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;

	VkCommandBufferBeginInfo CommandBufferBeginInfo = {};

	CommandBufferBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	CommandBufferBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
	CommandBufferBeginInfo.pInheritanceInfo = &CommandBufferInheritanceInfo;

	vkBeginCommandBuffer(TransferCommandBufferVk, &CommandBufferBeginInfo);
}

void grlib::PipelineVk::Invalidate()
{
	PushGroup("Invalidate");

	mm::Mem::Set(&DirtyState, 0xAA, sizeof(DirtyState));
	mm::Mem::Set(&DirtyRenderingState, 0xAA, sizeof(DirtyRenderingState));

	VkBindHeapInfoEXT BindResourceHeapInfo = {};

	BindResourceHeapInfo.sType = VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT;
	BindResourceHeapInfo.heapRange.address = ResourceHeapDeviceAddressVk;
	BindResourceHeapInfo.heapRange.size = ResourceHeapSize + ResourceHeapReservedSize;
	BindResourceHeapInfo.reservedRangeOffset = ResourceHeapSize;
	BindResourceHeapInfo.reservedRangeSize = ResourceHeapReservedSize;

	vkCmdBindResourceHeapEXT(RenderCommandBufferVk, &BindResourceHeapInfo);

	VkBindHeapInfoEXT BindSamplerHeapInfo = {};

	BindSamplerHeapInfo.sType = VK_STRUCTURE_TYPE_BIND_HEAP_INFO_EXT;
	BindSamplerHeapInfo.heapRange.address = SamplerHeapDeviceAddressVk;
	BindSamplerHeapInfo.heapRange.size = SamplerHeapSize + SamplerHeapReservedSize;
	BindSamplerHeapInfo.reservedRangeOffset = SamplerHeapSize;
	BindSamplerHeapInfo.reservedRangeSize = SamplerHeapReservedSize;

	vkCmdBindSamplerHeapEXT(RenderCommandBufferVk, &BindSamplerHeapInfo);

	vkCmdSetRasterizationSamplesEXT(RenderCommandBufferVk, VK_SAMPLE_COUNT_1_BIT);

	VkSampleMask SampleMask = 0xFFFFFFFF;

	vkCmdSetSampleMaskEXT(RenderCommandBufferVk, VK_SAMPLE_COUNT_1_BIT, &SampleMask);
	vkCmdSetAlphaToCoverageEnableEXT(RenderCommandBufferVk, VK_FALSE);
	vkCmdSetDepthBiasEnable(RenderCommandBufferVk, VK_FALSE);
	vkCmdSetPrimitiveRestartEnable(RenderCommandBufferVk, VK_FALSE);

	VkBool32 ColorWriteEnable[grlib::COLOR_TARGET_MAX];

	mm::Mem::Set(ColorWriteEnable, VK_TRUE);

	vkCmdSetColorWriteEnableEXT(RenderCommandBufferVk, grlib::COLOR_TARGET_MAX, ColorWriteEnable);
	vkCmdSetFrontFace(RenderCommandBufferVk, VK_FRONT_FACE_COUNTER_CLOCKWISE);
	vkCmdSetDepthClipNegativeOneToOneEXT(RenderCommandBufferVk, VK_TRUE);

	PopGroup();
}

void grlib::PipelineVk::BeginRendering()
{
	bool bTargetsChanged = false;

	if (CacheUpdate(BoundState.ColorTargets, State.ColorTargets, DirtyRenderingState.ColorTargets))
	{
		bTargetsChanged = true;
	}

	if (CacheUpdate(BoundState.DepthStencilTarget, State.DepthStencilTarget, DirtyRenderingState.DepthStencilTarget))
	{
		bTargetsChanged = true;
	}

	if (bTargetsChanged)
	{
		EndRendering();
	}

	if (CacheUpdate(BoundState.LineWidth, State.LineWidth, DirtyState.LineWidth))
	{
		vkCmdSetLineWidth(RenderCommandBufferVk, BoundState.LineWidth);
	}

	if (CacheUpdate(BoundState.PrimitiveTopologyVk, State.PrimitiveTopologyVk, DirtyState.PrimitiveTopology))
	{
		vkCmdSetPrimitiveTopology(RenderCommandBufferVk, BoundState.PrimitiveTopologyVk);
	}

	if (CacheUpdate(BoundState.PolygonModeVk, State.PolygonModeVk, DirtyState.PolygonMode))
	{
		vkCmdSetPolygonModeEXT(RenderCommandBufferVk, BoundState.PolygonModeVk);
	}

	if (CacheUpdate(BoundState.CullModeVk, State.CullModeVk, DirtyState.CullMode))
	{
		vkCmdSetCullMode(RenderCommandBufferVk, BoundState.CullModeVk);
	}

	if (CacheUpdate(BoundState.bDepthTest, State.bDepthTest, DirtyState.DepthTest))
	{
		vkCmdSetDepthTestEnable(RenderCommandBufferVk, BoundState.bDepthTest);
	}

	if (CacheUpdate(BoundState.bDepthWrite, State.bDepthWrite, DirtyState.DepthWrite))
	{
		vkCmdSetDepthWriteEnable(RenderCommandBufferVk, BoundState.bDepthWrite);
	}

	if (CacheUpdate(BoundState.DepthCompareOpVk, State.DepthCompareOpVk, DirtyState.DepthCompareOp))
	{
		vkCmdSetDepthCompareOp(RenderCommandBufferVk, BoundState.DepthCompareOpVk);
	}

	if (CacheUpdate(BoundState.bStencilTest, State.bStencilTest, DirtyState.StencilTest))
	{
		vkCmdSetStencilTestEnable(RenderCommandBufferVk, BoundState.bStencilTest);
	}

	if (CacheUpdate(BoundState.StencilOp, State.StencilOp, DirtyState.StencilOp))
	{
		vkCmdSetStencilOp(RenderCommandBufferVk, VK_STENCIL_FACE_FRONT_AND_BACK, BoundState.StencilOp.FailOpVk, BoundState.StencilOp.PassOpVk, BoundState.StencilOp.DepthFailOpVk, BoundState.StencilOp.CompareOpVk);
	}

	if (CacheUpdate(BoundState.StencilReference, State.StencilReference, DirtyState.StencilReference))
	{
		vkCmdSetStencilReference(RenderCommandBufferVk, VK_STENCIL_FACE_FRONT_AND_BACK, BoundState.StencilReference);
	}

	if (CacheUpdate(BoundState.StencilCompareMask, State.StencilCompareMask, DirtyState.StencilCompareMask))
	{
		vkCmdSetStencilCompareMask(RenderCommandBufferVk, VK_STENCIL_FACE_FRONT_AND_BACK, BoundState.StencilCompareMask);
	}

	if (CacheUpdate(BoundState.StencilWriteMask, State.StencilWriteMask, DirtyState.StencilWriteMask))
	{
		vkCmdSetStencilWriteMask(RenderCommandBufferVk, VK_STENCIL_FACE_FRONT_AND_BACK, BoundState.StencilWriteMask);
	}

	if (CacheUpdate(BoundState.ColorWriteBitmap, State.ColorWriteBitmap, DirtyState.ColorWrite))
	{
		VkColorComponentFlags ColorMasks[grlib::COLOR_TARGET_MAX];

		for (uint32 i = 0; i < grlib::COLOR_TARGET_MAX; ++i)
		{
			ColorMasks[i] = (BoundState.ColorWriteBitmap >> (i * 4)) & (VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT);
		}

		vkCmdSetColorWriteMaskEXT(RenderCommandBufferVk, 0, grlib::COLOR_TARGET_MAX, ColorMasks);
	}

	if (CacheUpdate(BoundState.bDepthClamp, State.bDepthClamp, DirtyState.DepthClamp))
	{
		vkCmdSetDepthClampEnableEXT(RenderCommandBufferVk, BoundState.bDepthClamp);
	}

	if (CacheUpdate(BoundState.bRasterizerDiscard, State.bRasterizerDiscard, DirtyState.RasterizerDiscard))
	{
		vkCmdSetRasterizerDiscardEnable(RenderCommandBufferVk, BoundState.bRasterizerDiscard);
	}

	if (CacheUpdate(BoundState.BlendBitmap, State.BlendBitmap, DirtyState.BlendEnable))
	{
		VkBool32 ColorBlendEnables[grlib::COLOR_TARGET_MAX];

		for (uint32 i = 0; i < grlib::COLOR_TARGET_MAX; ++i)
		{
			ColorBlendEnables[i] = mm::Bit::Test(BoundState.BlendBitmap, i);
		}

		vkCmdSetColorBlendEnableEXT(RenderCommandBufferVk, 0, grlib::COLOR_TARGET_MAX, ColorBlendEnables);
	}

	for (uint32 i = 0; i < grlib::COLOR_TARGET_MAX; ++i)
	{
		grlib::PipelineVkBlendEquationState& BoundBlendEquation = BoundState.BlendEquations[i];

		if (CacheUpdate(BoundBlendEquation, State.BlendEquations[i], DirtyState.BlendEquations))
		{
			VkColorBlendEquationEXT BlendEquation;

			BlendEquation.srcColorBlendFactor = BoundBlendEquation.ColorSrcFactorVk;
			BlendEquation.dstColorBlendFactor = BoundBlendEquation.ColorDstFactorVk;
			BlendEquation.colorBlendOp = BoundBlendEquation.ColorOpVk;
			BlendEquation.srcAlphaBlendFactor = BoundBlendEquation.AlphaSrcFactorVk;
			BlendEquation.dstAlphaBlendFactor = BoundBlendEquation.AlphaDstFactorVk;
			BlendEquation.alphaBlendOp = BoundBlendEquation.AlphaOpVk;

			vkCmdSetColorBlendEquationEXT(RenderCommandBufferVk, i, 1, &BlendEquation);
		}
	}

	if (CacheUpdate(BoundState.bLogicOp, State.bLogicOp, DirtyState.LogicOp))
	{
		vkCmdSetLogicOpEnableEXT(RenderCommandBufferVk, BoundState.bLogicOp);
	}

	if (CacheUpdate(BoundState.LogicOpVk, State.LogicOpVk, DirtyState.LogicOp))
	{
		vkCmdSetLogicOpEXT(RenderCommandBufferVk, BoundState.LogicOpVk);
	}

	if (CacheUpdate(BoundState.ViewportRect, State.ViewportRect, DirtyState.Viewport))
	{
		VkViewport Viewport = {};

		Viewport.x = BoundState.ViewportRect.Pos.X;
		Viewport.y = BoundState.ViewportRect.Pos.Y + BoundState.ViewportRect.Size.Y;
		Viewport.width = BoundState.ViewportRect.Size.X;
		Viewport.height = -BoundState.ViewportRect.Size.Y;
		Viewport.minDepth = 0.0f;
		Viewport.maxDepth = 1.0f;

		vkCmdSetViewportWithCount(RenderCommandBufferVk, 1, &Viewport);
	}

	if (CacheUpdate(BoundState.ScissorRect, State.ScissorRect, DirtyState.Scissor))
	{
		VkRect2D Scissor = {};

		Scissor.offset.x = BoundState.ScissorRect.Pos.X;
		Scissor.offset.y = BoundState.ScissorRect.Pos.Y;
		Scissor.extent.width = BoundState.ScissorRect.Size.X;
		Scissor.extent.height = BoundState.ScissorRect.Size.Y;

		vkCmdSetScissorWithCount(RenderCommandBufferVk, 1, &Scissor);
	}

	bool bShaderChanged = CacheUpdate(BoundState.ShadersVK, State.ShadersVK, DirtyState.Shaders);

	if (bShaderChanged)
	{
		static constexpr VkShaderStageFlagBits StagesVk[] =
		{
			VK_SHADER_STAGE_VERTEX_BIT,
			VK_SHADER_STAGE_FRAGMENT_BIT,
			VK_SHADER_STAGE_GEOMETRY_BIT,
			VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT,
			VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT,
			VK_SHADER_STAGE_COMPUTE_BIT,
		};

		vkCmdBindShadersEXT(RenderCommandBufferVk, grlib::ShaderStage_COUNT, StagesVk, BoundState.ShadersVK);
	}

#ifndef SWITCH2_EDITION
	for (uint32 i = 0; i < grlib::STREAM_OUT_BUFFER_MAX; ++i)
	{
		grlib::PipelineVkBufferState& BoundStreamOutBuffer = BoundState.StreamOutBuffers[i];

		if (CacheUpdate(BoundStreamOutBuffer, State.StreamOutBuffers[i], DirtyState.StreamOutBuffers))
		{
			if (BoundStreamOutBuffer.Address)
			{
				VkBindTransformFeedbackBuffer2InfoEXT BindInfo = {};

				BindInfo.sType = VK_STRUCTURE_TYPE_BIND_TRANSFORM_FEEDBACK_BUFFER_2_INFO_EXT;
				BindInfo.addressRange.address = BoundStreamOutBuffer.Address;
				BindInfo.addressRange.size = BoundStreamOutBuffer.Size;
				BindInfo.addressFlags = BoundStreamOutBuffer.AddressFlags;

				vkCmdBindTransformFeedbackBuffers2EXT(RenderCommandBufferVk, i, 1, &BindInfo);
			}
		}
	}
#endif

	bool bPushDataChanged = false;

	for (uint32 i = 0; i < grlib::UNIFORM_BLOCK_MAX; ++i)
	{
		if (CacheUpdate(BoundState.UniformBlockPushValues[i], State.UniformBlockPushValues[i], bShaderChanged ? 2 : DirtyState.UniformBlocks))
		{
			if (PushUniformBlocks[i] != UINT8_MAX)
			{
				uint64* PushValue = mm::Mem::Stride<uint64>(PushData, sizeof(uint32), PushUniformBlocks[i]);

				*PushValue = BoundState.UniformBlockPushValues[i];
				bPushDataChanged = true;
			}
		}
	}

	for (uint32 i = 0; i < grlib::STORAGE_BUFFER_MAX; ++i)
	{
		if (CacheUpdate(BoundState.StorageBufferPushValues[i], State.StorageBufferPushValues[i], bShaderChanged ? 2 : DirtyState.StorageBuffers))
		{
			if (PushStorageBuffers[i] != UINT8_MAX)
			{
				uint64* PushValue = mm::Mem::Stride<uint64>(PushData, sizeof(uint32), PushStorageBuffers[i]);

				*PushValue = BoundState.StorageBufferPushValues[i];
				bPushDataChanged = true;
			}
		}
	}

	for (uint32 i = 0; i < grlib::TEXTURE_MAX; ++i)
	{
		if (CacheUpdate(BoundState.TexturePushValues[i], State.TexturePushValues[i], bShaderChanged ? 2 : DirtyState.Textures))
		{
			if (PushTextures[i] != UINT8_MAX)
			{
				uint32* PushValue = mm::Mem::Stride<uint32>(PushData, sizeof(uint32), PushTextures[i]);

				*PushValue = BoundState.TexturePushValues[i];
				bPushDataChanged = true;
			}
		}
	}

	for (uint32 i = 0; i < grlib::IMAGE_MAX; ++i)
	{
		if (CacheUpdate(BoundState.ImagePushValues[i], State.ImagePushValues[i], bShaderChanged ? 2 : DirtyState.Images))
		{
			if (PushImages[i] != UINT8_MAX)
			{
				uint32* PushValue = mm::Mem::Stride<uint32>(PushData, sizeof(uint32), PushImages[i]);

				*PushValue = BoundState.ImagePushValues[i];
				bPushDataChanged = true;
			}
		}
	}

	bPushDataChanged |= CacheUpdate(BoundState.PushDataSize, State.PushDataSize, DirtyState.Shaders);

	if (bPushDataChanged and BoundState.PushDataSize > 0)
	{
		VkPushDataInfoEXT PushDataInfo = {};

		PushDataInfo.sType = VK_STRUCTURE_TYPE_PUSH_DATA_INFO_EXT;
		PushDataInfo.data.address = PushData;
		PushDataInfo.data.size = BoundState.PushDataSize;

		vkCmdPushDataEXT(RenderCommandBufferVk, &PushDataInfo);
	}

	bool bVertexInputChanged = CacheUpdate(BoundState.VertexInput, State.VertexInput, DirtyState.VertexInput);

	if (bVertexInputChanged)
	{
		VkVertexInputBindingDescription2EXT BindingDescriptions[grlib::VERTEX_BUFFER_MAX] = {};
		uint32 BindingCount = 0;

		for (uint32 i = 0; i < grlib::VERTEX_BUFFER_MAX; ++i)
		{
			if (mm::Bit::Test(BoundState.VertexInput.BindingsBitmap, i))
			{
				const grlib::PipelineVkVertexBindingState& BoundBinding = BoundState.VertexInput.Bindings[i];

				BindingDescriptions[BindingCount].sType = VK_STRUCTURE_TYPE_VERTEX_INPUT_BINDING_DESCRIPTION_2_EXT;
				BindingDescriptions[BindingCount].binding = i;
				BindingDescriptions[BindingCount].stride = BoundBinding.Stride;
				BindingDescriptions[BindingCount].inputRate = BoundBinding.bInstanced ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX;
				BindingDescriptions[BindingCount].divisor = 1;

				BindingCount++;
			}
		}

		VkVertexInputAttributeDescription2EXT AttributeDescriptions[grlib::VERTEX_ATTRIBUTE_MAX] = {};
		uint32 AttributeCount = 0;

		for (uint32 i = 0; i < BoundState.VertexInput.AttributeCount; ++i)
		{
			const grlib::PipelineVkVertexAttributeState& BoundAttribute = BoundState.VertexInput.Attributes[i];

			if (mm::Bit::Test(BoundState.VertexInput.BindingsBitmap, BoundAttribute.Binding))
			{
				AttributeDescriptions[AttributeCount].sType = VK_STRUCTURE_TYPE_VERTEX_INPUT_ATTRIBUTE_DESCRIPTION_2_EXT;
				AttributeDescriptions[AttributeCount].location = BoundAttribute.Location;
				AttributeDescriptions[AttributeCount].binding = BoundAttribute.Binding;
				AttributeDescriptions[AttributeCount].format = BoundAttribute.FormatVk;
				AttributeDescriptions[AttributeCount].offset = BoundAttribute.Offset;

				AttributeCount++;
			}
		}

		vkCmdSetVertexInputEXT(RenderCommandBufferVk, BindingCount, BindingDescriptions, AttributeCount, AttributeDescriptions);
	}

	for (uint32 i = 0; i < grlib::VERTEX_BUFFER_MAX; ++i)
	{
		grlib::PipelineVkBufferState& BoundVertexBuffer = BoundState.VertexBuffers[i];

		if (CacheUpdate(BoundVertexBuffer, State.VertexBuffers[i], DirtyState.VertexBuffers))
		{
			if (BoundVertexBuffer.Address)
			{
				VkBindVertexBuffer3InfoKHR BindInfo = {};

				BindInfo.sType = VK_STRUCTURE_TYPE_BIND_VERTEX_BUFFER_3_INFO_KHR;
				BindInfo.setStride = VK_FALSE;
				BindInfo.addressRange.address = BoundVertexBuffer.Address;
				BindInfo.addressRange.size = BoundVertexBuffer.Size;
				BindInfo.addressFlags = BoundVertexBuffer.AddressFlags;

				vkCmdBindVertexBuffers3KHR(RenderCommandBufferVk, i, 1, &BindInfo);
			}
		}
	}

	if (CacheUpdate(BoundState.IndexBuffer, State.IndexBuffer, DirtyState.IndexBuffer))
	{
		if (BoundState.IndexBuffer.Address)
		{
			VkBindIndexBuffer3InfoKHR BindInfo = {};

			BindInfo.sType = VK_STRUCTURE_TYPE_BIND_INDEX_BUFFER_3_INFO_KHR;
			BindInfo.addressRange.address = BoundState.IndexBuffer.Address;
			BindInfo.addressRange.size = BoundState.IndexBuffer.Size;
			BindInfo.addressFlags = BoundState.IndexBuffer.AddressFlags;
			BindInfo.indexType = BoundState.IndexBuffer.IndexTypeVk;

			vkCmdBindIndexBuffer3KHR(RenderCommandBufferVk, &BindInfo);
		}
	}

	mm::Mem::Zero(&DirtyState, sizeof(DirtyState));

	if (not bRendering)
	{
		if (BoundState.ColorTargets.TargetCount > 0 or BoundState.DepthStencilTarget.DepthImageViewVk or BoundState.DepthStencilTarget.StencilImageViewVk)
		{
			VkRenderingAttachmentInfo ColorAttachmentInfos[grlib::COLOR_TARGET_MAX] = {};
			uint32 AreaWidth = 0;
			uint32 AreaHeight = 0;

			for (uint32 i = 0; i < grlib::COLOR_TARGET_MAX; ++i)
			{
				grlib::PipelineVkColorTargetState& BoundColorTarget = BoundState.ColorTargets.Targets[i];

				if (BoundColorTarget.ImageViewVk)
				{
					ColorAttachmentInfos[i].sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
					ColorAttachmentInfos[i].imageView = BoundColorTarget.ImageViewVk;
					ColorAttachmentInfos[i].imageLayout = VK_IMAGE_LAYOUT_GENERAL;

					if (not AreaWidth)
					{
						AreaWidth = BoundColorTarget.Width;
						AreaHeight = BoundColorTarget.Height;
					}
					else
					{
						MM_ASSERT(AreaWidth == BoundColorTarget.Width);
						MM_ASSERT(AreaHeight == BoundColorTarget.Height);
					}
				}
			}

			VkRenderingAttachmentInfo DepthAttachmentInfo = {};

			if (BoundState.DepthStencilTarget.DepthImageViewVk)
			{
				DepthAttachmentInfo.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
				DepthAttachmentInfo.imageView = BoundState.DepthStencilTarget.DepthImageViewVk;
				DepthAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_GENERAL;

				if (not AreaWidth)
				{
					AreaWidth = BoundState.DepthStencilTarget.Width;
					AreaHeight = BoundState.DepthStencilTarget.Height;
				}
				else
				{
					MM_ASSERT(AreaWidth == BoundState.DepthStencilTarget.Width);
					MM_ASSERT(AreaHeight == BoundState.DepthStencilTarget.Height);
				}
			}

			VkRenderingAttachmentInfo StencilAttachmentInfo = {};

			if (BoundState.DepthStencilTarget.StencilImageViewVk)
			{
				StencilAttachmentInfo.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
				StencilAttachmentInfo.imageView = BoundState.DepthStencilTarget.StencilImageViewVk;
				StencilAttachmentInfo.imageLayout = VK_IMAGE_LAYOUT_GENERAL;

				if (not AreaWidth)
				{
					AreaWidth = BoundState.DepthStencilTarget.Width;
					AreaHeight = BoundState.DepthStencilTarget.Height;
				}
				else
				{
					MM_ASSERT(AreaWidth == BoundState.DepthStencilTarget.Width);
					MM_ASSERT(AreaHeight == BoundState.DepthStencilTarget.Height);
				}
			}

			VkRenderingInfo RenderingInfo = {};

			RenderingInfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
			RenderingInfo.renderArea.extent.width = AreaWidth;
			RenderingInfo.renderArea.extent.height = AreaHeight;
			RenderingInfo.layerCount = 1;
			RenderingInfo.colorAttachmentCount = BoundState.ColorTargets.TargetCount;
			RenderingInfo.pColorAttachments = ColorAttachmentInfos;

			if (BoundState.DepthStencilTarget.DepthImageViewVk)
			{
				RenderingInfo.pDepthAttachment = &DepthAttachmentInfo;
			}

			if (BoundState.DepthStencilTarget.StencilImageViewVk)
			{
				RenderingInfo.pStencilAttachment = &StencilAttachmentInfo;
			}

			vkCmdBeginRendering(RenderCommandBufferVk, &RenderingInfo);

			bRendering = true;
		}
	}

	mm::Mem::Zero(&DirtyRenderingState, sizeof(DirtyRenderingState));
}

void grlib::PipelineVk::EndRendering()
{
	if (bRendering)
	{
		vkCmdEndRendering(RenderCommandBufferVk);

		bRendering = false;
	}
}

void grlib::PipelineVk::PushGroup(const char* InName)
{
	BeginLabel(RenderCommandBufferVk, InName);
}

void grlib::PipelineVk::PopGroup()
{
	EndLabel(RenderCommandBufferVk);
}

void grlib::PipelineVk::SetMarker(const char* InName)
{
#if GRLIB_PROFILE
	VkDebugUtilsLabelEXT Label = {};

	Label.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT;
	Label.pLabelName = InName;

	vkCmdInsertDebugUtilsLabelEXT(RenderCommandBufferVk, &Label);
#endif
}

void grlib::PipelineVk::SetLineWidth(float InWidth)
{
	State.LineWidth = InWidth;

	DirtyState.LineWidth |= 1;
}

void grlib::PipelineVk::SetPolygonMode(VkPolygonMode InPolygonModeVk)
{
	State.PolygonModeVk = InPolygonModeVk;

	DirtyState.PolygonMode |= 1;
}

void grlib::PipelineVk::SetBlend(bool bInEnable)
{
	if (bInEnable)
	{
		State.BlendBitmap = UINT8_MAX;
	}
	else
	{
		State.BlendBitmap = 0;
	}

	DirtyState.BlendEnable |= 1;
}

void grlib::PipelineVk::SetBlend(uint32 InIndex, bool bInEnable)
{
	MM_ASSERT(InIndex < grlib::COLOR_TARGET_MAX);

	mm::Bit::Set(State.BlendBitmap, InIndex, bInEnable);

	DirtyState.BlendEnable |= 1;
}

void grlib::PipelineVk::SetBlendEquation(VkBlendFactor InColorSrcFactorVk, VkBlendFactor InColorDstFactorVk, VkBlendOp InColorOpVk, VkBlendFactor InAlphaSrcFactorVk, VkBlendFactor InAlphaDstFactorVk, VkBlendOp InAlphaOpVk)
{
	for (uint32 i = 0; i < grlib::COLOR_TARGET_MAX; ++i)
	{
		SetBlendEquation(i, InColorSrcFactorVk, InColorDstFactorVk, InColorOpVk, InAlphaSrcFactorVk, InAlphaDstFactorVk, InAlphaOpVk);
	}
}

void grlib::PipelineVk::SetBlendEquation(uint32 InIndex, VkBlendFactor InColorSrcFactorVk, VkBlendFactor InColorDstFactorVk, VkBlendOp InColorOpVk, VkBlendFactor InAlphaSrcFactorVk, VkBlendFactor InAlphaDstFactorVk, VkBlendOp InAlphaOpVk)
{
	State.BlendEquations[InIndex].ColorSrcFactorVk = InColorSrcFactorVk;
	State.BlendEquations[InIndex].ColorDstFactorVk = InColorDstFactorVk;
	State.BlendEquations[InIndex].ColorOpVk = InColorOpVk;
	State.BlendEquations[InIndex].AlphaSrcFactorVk = InAlphaSrcFactorVk;
	State.BlendEquations[InIndex].AlphaDstFactorVk = InAlphaDstFactorVk;
	State.BlendEquations[InIndex].AlphaOpVk = InAlphaOpVk;

	DirtyState.BlendEquations |= 1;
}

void grlib::PipelineVk::SetCullMode(VkCullModeFlags InCullModeVk)
{
	State.CullModeVk = InCullModeVk;

	DirtyState.CullMode |= 1;
}

void grlib::PipelineVk::SetDepthTest(bool bInEnable)
{
	State.bDepthTest = bInEnable;

	DirtyState.DepthTest |= 1;
}

void grlib::PipelineVk::SetDepthWrite(bool bInEnable)
{
	State.bDepthWrite = bInEnable;

	DirtyState.DepthWrite |= 1;
}

void grlib::PipelineVk::SetDepthCompareOp(VkCompareOp InCompareOpVk)
{
	State.DepthCompareOpVk = InCompareOpVk;

	DirtyState.DepthCompareOp |= 1;
}

void grlib::PipelineVk::SetStencilTest(bool bInEnable)
{
	State.bStencilTest = bInEnable;

	DirtyState.StencilTest |= 1;
}

void grlib::PipelineVk::SetStencilReference(uint8 InValue)
{
	State.StencilReference = InValue;

	DirtyState.StencilReference |= 1;
}

void grlib::PipelineVk::SetStencilCompareMask(uint8 InMask)
{
	State.StencilCompareMask = InMask;

	DirtyState.StencilCompareMask |= 1;
}

void grlib::PipelineVk::SetStencilWriteMask(uint8 InMask)
{
	State.StencilWriteMask = InMask;

	DirtyState.StencilWriteMask |= 1;
}

void grlib::PipelineVk::SetStencilOp(VkStencilOp InDepthPassOpVk, VkStencilOp InDepthFailOpVk, VkStencilOp InFailOpVk, VkCompareOp InCompareOpVk)
{
	State.StencilOp.PassOpVk = InDepthPassOpVk;
	State.StencilOp.DepthFailOpVk = InDepthFailOpVk;
	State.StencilOp.FailOpVk = InFailOpVk;
	State.StencilOp.CompareOpVk = InCompareOpVk;

	DirtyState.StencilOp |= 1;
}

void grlib::PipelineVk::SetColorWrite(uint32 InBitmap)
{
	State.ColorWriteBitmap = InBitmap;

	DirtyState.ColorWrite |= 1;
}

void grlib::PipelineVk::SetColorWrite(bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha)
{
	if (bInRed and bInGreen and bInBlue and bInAlpha)
	{
		State.ColorWriteBitmap = UINT32_MAX;

		DirtyState.ColorWrite |= 1;
	}
	else if (not bInRed and not bInGreen and not bInBlue and not bInAlpha)
	{
		State.ColorWriteBitmap = 0;

		DirtyState.ColorWrite |= 1;
	}
	else
	{
		for (uint32 i = 0; i < grlib::COLOR_TARGET_MAX; ++i)
		{
			SetColorWrite(i, bInRed, bInGreen, bInBlue, bInAlpha);
		}
	}
}

void grlib::PipelineVk::SetColorWrite(uint32 InIndex, bool bInRed, bool bInGreen, bool bInBlue, bool bInAlpha)
{
	MM_ASSERT(InIndex < grlib::COLOR_TARGET_MAX);

	uint32 ColorMask = (bInRed ? VK_COLOR_COMPONENT_R_BIT : 0) | (bInGreen ? VK_COLOR_COMPONENT_G_BIT : 0) | (bInBlue ? VK_COLOR_COMPONENT_B_BIT : 0) | (bInAlpha ? VK_COLOR_COMPONENT_A_BIT : 0);

	State.ColorWriteBitmap &= ~(0xFU << (InIndex * 4));
	State.ColorWriteBitmap |= ColorMask << (InIndex * 4);

	DirtyState.ColorWrite |= 1;
}

void grlib::PipelineVk::SetLogicOp(bool bInEnable, VkLogicOp InLogicOpVk)
{
	State.bLogicOp = bInEnable;
	State.LogicOpVk = InLogicOpVk;

	DirtyState.LogicOp |= 1;
}

void grlib::PipelineVk::SetDepthClamp(bool bInEnable)
{
	State.bDepthClamp = bInEnable;

	DirtyState.DepthClamp |= 1;
}

void grlib::PipelineVk::SetRasterizerDiscard(bool bInEnable)
{
	State.bRasterizerDiscard = bInEnable;

	DirtyState.RasterizerDiscard |= 1;
}

void grlib::PipelineVk::SetViewport(int32 InX, int32 InY, uint32 InWidth, uint32 InHeight)
{
	State.ViewportRect.Pos.X = InX;
	State.ViewportRect.Pos.Y = InY;
	State.ViewportRect.Size.X = InWidth;
	State.ViewportRect.Size.Y = InHeight;

	DirtyState.Viewport |= 1;
}

void grlib::PipelineVk::SetScissor(int32 InX, int32 InY, uint32 InWidth, uint32 InHeight)
{
	State.ScissorRect.Pos.X = InX;
	State.ScissorRect.Pos.Y = InY;
	State.ScissorRect.Size.X = InWidth;
	State.ScissorRect.Size.Y = InHeight;

	DirtyState.Scissor |= 1;
}

void grlib::PipelineVk::SetIndexBuffer(uint64 InAddress, uint64 InSize, uint64 InAddressFlags, VkIndexType InIndexTypeVk)
{
	State.IndexBuffer.Address = InAddress;
	State.IndexBuffer.Size = InSize;
	State.IndexBuffer.AddressFlags = InAddressFlags;
	State.IndexBuffer.IndexTypeVk = InIndexTypeVk;

	DirtyState.IndexBuffer |= 1;
}

void grlib::PipelineVk::SetVertexBuffer(uint32 InIndex, uint64 InAddress, uint64 InSize, uint64 InAddressFlags, uint32 InStride, bool bInInstanced)
{
	MM_ASSERT(InIndex < grlib::VERTEX_BUFFER_MAX);

	State.VertexBuffers[InIndex].Address = InAddress;
	State.VertexBuffers[InIndex].Size = InSize;
	State.VertexBuffers[InIndex].AddressFlags = InAddressFlags;
	State.VertexInput.Bindings[InIndex].Stride = InStride;
	State.VertexInput.Bindings[InIndex].bInstanced = bInInstanced;

	DirtyState.VertexBuffers |= 1;
	DirtyState.VertexInput |= 1;
}

void grlib::PipelineVk::SetVertexInput(uint32 InAttributeCount, const uint32* InAttributeLocations, const uint32* InAttributeBindings, const VkFormat* InAttributeFormats, const uint32* InAttributeOffsets, uint8 InBindingsBitmap)
{
	for (uint32 i = 0; i < InAttributeCount; ++i)
	{
		State.VertexInput.Attributes[i].Location = InAttributeLocations[i];
		State.VertexInput.Attributes[i].Binding = InAttributeBindings[i];
		State.VertexInput.Attributes[i].FormatVk = InAttributeFormats[i];
		State.VertexInput.Attributes[i].Offset = InAttributeOffsets[i];
	}

	State.VertexInput.AttributeCount = InAttributeCount;
	State.VertexInput.BindingsBitmap = InBindingsBitmap;

	DirtyState.VertexInput |= 1;
}

void grlib::PipelineVk::SetUniformBlock(uint32 InIndex, uint64 InAddress)
{
	MM_ASSERT(InIndex < grlib::UNIFORM_BLOCK_MAX);

	State.UniformBlockPushValues[InIndex] = InAddress;

	DirtyState.UniformBlocks |= 1;
}

void grlib::PipelineVk::SetStorageBuffer(uint32 InIndex, uint64 InAddress)
{
	MM_ASSERT(InIndex < grlib::STORAGE_BUFFER_MAX);

	State.StorageBufferPushValues[InIndex] = InAddress;

	DirtyState.StorageBuffers |= 1;
}

#ifndef SWITCH2_EDITION
void grlib::PipelineVk::SetStreamOutBuffer(uint32 InIndex, uint64 InAddress, uint64 InSize, uint64 InAddressFlags)
{
	MM_ASSERT(InIndex < grlib::STREAM_OUT_BUFFER_MAX);

	State.StreamOutBuffers[InIndex].Address = InAddress;
	State.StreamOutBuffers[InIndex].Size = InSize;
	State.StreamOutBuffers[InIndex].AddressFlags = InAddressFlags;

	DirtyState.StreamOutBuffers |= 1;
}
#endif

void grlib::PipelineVk::SetTexture(uint32 InIndex, uint32 InDescriptorIndex)
{
	MM_ASSERT(InIndex < grlib::TEXTURE_MAX);
	MM_ASSERT(InDescriptorIndex < grlib::VK_IMAGE_DESCRIPTOR_MAX);

	State.TexturePushValues[InIndex] = (State.TexturePushValues[InIndex] & 0xFFF00000) | InDescriptorIndex;

	DirtyState.Textures |= 1;
}

void grlib::PipelineVk::SetSampler(uint32 InIndex, uint32 InDescriptorIndex)
{
	MM_ASSERT(InIndex < grlib::TEXTURE_MAX);
	MM_ASSERT(InDescriptorIndex < grlib::VK_SAMPLER_DESCRIPTOR_MAX);

	State.TexturePushValues[InIndex] = (State.TexturePushValues[InIndex] & 0xFFFFF) | (InDescriptorIndex << 20);

	DirtyState.Textures |= 1;
}

void grlib::PipelineVk::SetImage(uint32 InIndex, uint32 InDescriptorIndex)
{
	MM_ASSERT(InIndex < grlib::IMAGE_MAX);
	MM_ASSERT(InDescriptorIndex < grlib::VK_IMAGE_DESCRIPTOR_MAX);

	State.ImagePushValues[InIndex] = InDescriptorIndex;

	DirtyState.Images |= 1;
}

void grlib::PipelineVk::SetShaders(const VkShaderEXT(&InShaders)[grlib::ShaderStage_COUNT], uint8 InPushDataSize, uint8(&InPushUniformBlocks)[grlib::UNIFORM_BLOCK_MAX], uint8(&InPushStorageBuffers)[grlib::STORAGE_BUFFER_MAX], uint8(&InPushTextures)[grlib::TEXTURE_MAX], uint8(&InPushImages)[grlib::IMAGE_MAX])
{
	mm::Mem::Copy(State.ShadersVK, InShaders);
	State.PushDataSize = InPushDataSize;

	DirtyState.Shaders |= 1;

	mm::Mem::Copy(PushUniformBlocks, InPushUniformBlocks);
	mm::Mem::Copy(PushStorageBuffers, InPushStorageBuffers);
	mm::Mem::Copy(PushTextures, InPushTextures);
	mm::Mem::Copy(PushImages, InPushImages);
}

void grlib::PipelineVk::SetPrimitiveTopology(VkPrimitiveTopology InPrimitiveTopologyVk)
{
	State.PrimitiveTopologyVk = InPrimitiveTopologyVk;

	DirtyState.PrimitiveTopology |= 1;
}

void grlib::PipelineVk::ClearTargets()
{
	mm::Mem::ZeroN(&State.ColorTargets, 1);
	mm::Mem::ZeroN(&State.DepthStencilTarget, 1);

	DirtyRenderingState.ColorTargets |= 1;
	DirtyRenderingState.DepthStencilTarget |= 1;
}

void grlib::PipelineVk::SetColorTarget(VkImage InImageVk, VkImageView InImageViewVk, uint32 InWidth, uint32 InHeight)
{
	MM_ASSERT(State.ColorTargets.TargetCount < grlib::COLOR_TARGET_MAX);

	State.ColorTargets.Targets[State.ColorTargets.TargetCount].ImageVk = InImageVk;
	State.ColorTargets.Targets[State.ColorTargets.TargetCount].ImageViewVk = InImageViewVk;
	State.ColorTargets.Targets[State.ColorTargets.TargetCount].Width = InWidth;
	State.ColorTargets.Targets[State.ColorTargets.TargetCount].Height = InHeight;
	State.ColorTargets.TargetCount++;

	DirtyRenderingState.ColorTargets |= 1;
}

void grlib::PipelineVk::SetDepthStencilTarget(VkImageView InDepthImageViewVk, VkImageView InStencilImageViewVk, uint32 InWidth, uint32 InHeight)
{
	State.DepthStencilTarget.DepthImageViewVk = InDepthImageViewVk;
	State.DepthStencilTarget.StencilImageViewVk = InStencilImageViewVk;
	State.DepthStencilTarget.Width = InWidth;
	State.DepthStencilTarget.Height = InHeight;

	DirtyRenderingState.DepthStencilTarget |= 1;
}

void grlib::PipelineVk::Barrier(VkPipelineStageFlags2 InSrcStage, VkPipelineStageFlags2 InDstStage)
{
	PushGroup("Barrier");
	EndRendering();

	VkMemoryBarrier2 MemoryBarrierInfo = {};

	MemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
	MemoryBarrierInfo.srcStageMask = InSrcStage;
	MemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	MemoryBarrierInfo.dstStageMask = InDstStage;
	MemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.memoryBarrierCount = 1;
	DependencyInfo.pMemoryBarriers = &MemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &DependencyInfo);

	PopGroup();
}

void grlib::PipelineVk::BarrierByRegion(VkPipelineStageFlags2 InSrcStage, VkPipelineStageFlags2 InDstStage)
{
	VkMemoryBarrier2 MemoryBarrierInfo = {};

	MemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2;
	MemoryBarrierInfo.srcStageMask = InSrcStage;
	MemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	MemoryBarrierInfo.dstStageMask = InDstStage;
	MemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;
	DependencyInfo.memoryBarrierCount = 1;
	DependencyInfo.pMemoryBarriers = &MemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &DependencyInfo);
}

void grlib::PipelineVk::BarrierColorRead(VkImage InImageVk, uint32 InLayerCount, uint32 InLevelCount)
{
	EndRendering();

	VkImageMemoryBarrier2 ImageMemoryBarrierInfo = {};

	ImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	ImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
	ImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
	ImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	ImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT;
	ImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfo.image = InImageVk;
	ImageMemoryBarrierInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	ImageMemoryBarrierInfo.subresourceRange.baseMipLevel = 0;
	ImageMemoryBarrierInfo.subresourceRange.levelCount = InLevelCount;
	ImageMemoryBarrierInfo.subresourceRange.baseArrayLayer = 0;
	ImageMemoryBarrierInfo.subresourceRange.layerCount = InLayerCount;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.imageMemoryBarrierCount = 1;
	DependencyInfo.pImageMemoryBarriers = &ImageMemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &DependencyInfo);
}

void grlib::PipelineVk::BarrierDepthStencilRead(VkImage InImageVk, bool bInDepth, bool bInStencil)
{
	EndRendering();

	VkImageMemoryBarrier2 ImageMemoryBarrierInfo = {};

	ImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	ImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
	ImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
	ImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	ImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT;
	ImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfo.image = InImageVk;

	if (bInDepth)
	{
		ImageMemoryBarrierInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_DEPTH_BIT;
	}

	if (bInStencil)
	{
		ImageMemoryBarrierInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
	}

	ImageMemoryBarrierInfo.subresourceRange.baseMipLevel = 0;
	ImageMemoryBarrierInfo.subresourceRange.levelCount = 1;
	ImageMemoryBarrierInfo.subresourceRange.baseArrayLayer = 0;
	ImageMemoryBarrierInfo.subresourceRange.layerCount = 1;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.imageMemoryBarrierCount = 1;
	DependencyInfo.pImageMemoryBarriers = &ImageMemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &DependencyInfo);
}

#ifndef SWITCH2_EDITION
void grlib::PipelineVk::BeginStreamOut()
{
	PushGroup("Stream out");
	BeginRendering();

	vkCmdBeginTransformFeedback2EXT(RenderCommandBufferVk, 0, 0, nullptr);
}

void grlib::PipelineVk::EndStreamOut()
{
	vkCmdEndTransformFeedback2EXT(RenderCommandBufferVk, 0, 0, nullptr);

	EndRendering();
	PopGroup();
}
#endif

void grlib::PipelineVk::BeginQuery(uint32 InQueryIndex, bool bInPrecise)
{
	PushGroup("Query");
	EndRendering();

	vkCmdBeginQuery(RenderCommandBufferVk, QueryPoolVk, InQueryIndex, bInPrecise ? VK_QUERY_CONTROL_PRECISE_BIT : 0);
}

void grlib::PipelineVk::EndQuery(uint32 InQueryIndex)
{
	EndRendering();

	vkCmdEndQuery(RenderCommandBufferVk, QueryPoolVk, InQueryIndex);

	PopGroup();
}

void grlib::PipelineVk::CopyGpuQueryResult(uint32 InQueryIndex, uint32 InOffset)
{
	grlib::PipelineVkPendingQueryCopy& PendingQueryCopy = PendingQueryCopies.Add();

	PendingQueryCopy.QueryIndex = InQueryIndex;
	PendingQueryCopy.Offset = InOffset;
}

void grlib::PipelineVk::CopyCpuQueryResult(uint32 InQueryIndex, uint32 InOffset)
{
	VkStridedDeviceAddressRangeKHR Range = {};

	Range.address = CpuQueryBufferDeviceAddressVk + InOffset;
	Range.size = grlib::QUERY_RESULT_SIZE;
	Range.stride = grlib::QUERY_RESULT_SIZE;

	vkCmdCopyQueryPoolResultsToMemoryKHR(TailCommandBufferVk, QueryPoolVk, InQueryIndex, 1, &Range, VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR, VK_QUERY_RESULT_WAIT_BIT);
}

void grlib::PipelineVk::BeginConditionalRendering(uint32 InQueryIndex, uint32 InOffset)
{
	FlushQueryCopies();

	VkConditionalRenderingBeginInfoEXT BeginInfo = {};

	BeginInfo.sType = VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_EXT;
	BeginInfo.buffer = GpuQueryBufferVk;
	BeginInfo.offset = InOffset;

	vkCmdBeginConditionalRenderingEXT(RenderCommandBufferVk, &BeginInfo);
}

void grlib::PipelineVk::EndConditionalRendering()
{
	vkCmdEndConditionalRenderingEXT(RenderCommandBufferVk);
}

void grlib::PipelineVk::SetGpuQueryBufferUniformBlock(uint32 InIndex, uint32 InOffset)
{
	FlushQueryCopies();
	SetUniformBlock(InIndex, GpuQueryBufferDeviceAddressVk + InOffset);
}

uint32 grlib::PipelineVk::ReadCpuQueryBuffer(uint32 InOffset)
{
	return *mm::Mem::Offset<uint32>(CpuQueryBufferAddress, InOffset);
}

void grlib::PipelineVk::ClearColor(VkImage InImageVk, uint32 InLayerCount, uint32 InLevelCount, const float* InValue)
{
	PushGroup("Clear");
	EndRendering();

	VkClearColorValue ClearValue = {};

	mm::Mem::Copy(ClearValue.float32, InValue, 4 * sizeof(float));

	VkImageSubresourceRange SubresourceRange = {};

	SubresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	SubresourceRange.baseMipLevel = 0;
	SubresourceRange.levelCount = InLevelCount;
	SubresourceRange.baseArrayLayer = 0;
	SubresourceRange.layerCount = InLayerCount;

	VkImageMemoryBarrier2 EnterImageMemoryBarrierInfo = {};

	EnterImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	EnterImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	EnterImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	EnterImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_CLEAR_BIT;
	EnterImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	EnterImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	EnterImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	EnterImageMemoryBarrierInfo.image = InImageVk;
	EnterImageMemoryBarrierInfo.subresourceRange = SubresourceRange;

	VkDependencyInfo EnterDependencyInfo = {};

	EnterDependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	EnterDependencyInfo.imageMemoryBarrierCount = 1;
	EnterDependencyInfo.pImageMemoryBarriers = &EnterImageMemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &EnterDependencyInfo);

	vkCmdClearColorImage(RenderCommandBufferVk, InImageVk, VK_IMAGE_LAYOUT_GENERAL, &ClearValue, 1, &SubresourceRange);

	VkImageMemoryBarrier2 LeaveImageMemoryBarrierInfo = {};

	LeaveImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	LeaveImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_CLEAR_BIT;
	LeaveImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	LeaveImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	LeaveImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	LeaveImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	LeaveImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	LeaveImageMemoryBarrierInfo.image = InImageVk;
	LeaveImageMemoryBarrierInfo.subresourceRange = SubresourceRange;

	VkDependencyInfo LeaveDependencyInfo = {};

	LeaveDependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	LeaveDependencyInfo.imageMemoryBarrierCount = 1;
	LeaveDependencyInfo.pImageMemoryBarriers = &LeaveImageMemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &LeaveDependencyInfo);

	PopGroup();
}

void grlib::PipelineVk::ClearDepth(VkImage InImageVk, bool bInDepth, float InDepth, bool bInStencil, uint8 InStencil)
{
	PushGroup("Clear");
	EndRendering();

	VkClearDepthStencilValue ClearValue = {};

	ClearValue.depth = InDepth;
	ClearValue.stencil = InStencil;

	VkImageSubresourceRange SubresourceRange = {};

	if (bInDepth)
	{
		SubresourceRange.aspectMask |= VK_IMAGE_ASPECT_DEPTH_BIT;
	}

	if (bInStencil)
	{
		SubresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
	}

	SubresourceRange.baseMipLevel = 0;
	SubresourceRange.levelCount = 1;
	SubresourceRange.baseArrayLayer = 0;
	SubresourceRange.layerCount = 1;

	VkImageMemoryBarrier2 EnterImageMemoryBarrierInfo = {};

	EnterImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	EnterImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	EnterImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	EnterImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_CLEAR_BIT;
	EnterImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	EnterImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	EnterImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	EnterImageMemoryBarrierInfo.image = InImageVk;
	EnterImageMemoryBarrierInfo.subresourceRange = SubresourceRange;

	VkDependencyInfo EnterDependencyInfo = {};

	EnterDependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	EnterDependencyInfo.imageMemoryBarrierCount = 1;
	EnterDependencyInfo.pImageMemoryBarriers = &EnterImageMemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &EnterDependencyInfo);

	vkCmdClearDepthStencilImage(RenderCommandBufferVk, InImageVk, VK_IMAGE_LAYOUT_GENERAL, &ClearValue, 1, &SubresourceRange);

	VkImageMemoryBarrier2 LeaveImageMemoryBarrierInfo = {};

	LeaveImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	LeaveImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_CLEAR_BIT;
	LeaveImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	LeaveImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	LeaveImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	LeaveImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	LeaveImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	LeaveImageMemoryBarrierInfo.image = InImageVk;
	LeaveImageMemoryBarrierInfo.subresourceRange = SubresourceRange;

	VkDependencyInfo LeaveDependencyInfo = {};

	LeaveDependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	LeaveDependencyInfo.imageMemoryBarrierCount = 1;
	LeaveDependencyInfo.pImageMemoryBarriers = &LeaveImageMemoryBarrierInfo;

	vkCmdPipelineBarrier2(RenderCommandBufferVk, &LeaveDependencyInfo);

	PopGroup();
}

void grlib::PipelineVk::Blit(VkCommandBuffer InCommandBufferVk, VkImage InSrcImageVk, uint32 InSrcWidth, uint32 InSrcHeight, VkImage InDstImageVk, uint32 InDstWidth, uint32 InDstHeight)
{
	EndRendering();

	VkImageMemoryBarrier2 ImageMemoryBarrierInfos[2] = {};

	ImageMemoryBarrierInfos[0].sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	ImageMemoryBarrierInfos[0].srcStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	ImageMemoryBarrierInfos[0].srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT;
	ImageMemoryBarrierInfos[0].dstStageMask = VK_PIPELINE_STAGE_2_BLIT_BIT;
	ImageMemoryBarrierInfos[0].dstAccessMask = VK_ACCESS_2_TRANSFER_READ_BIT;
	ImageMemoryBarrierInfos[0].srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfos[0].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfos[0].image = InSrcImageVk;
	ImageMemoryBarrierInfos[0].subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	ImageMemoryBarrierInfos[0].subresourceRange.baseMipLevel = 0;
	ImageMemoryBarrierInfos[0].subresourceRange.levelCount = 1;
	ImageMemoryBarrierInfos[0].subresourceRange.baseArrayLayer = 0;
	ImageMemoryBarrierInfos[0].subresourceRange.layerCount = 1;
	ImageMemoryBarrierInfos[1].sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	ImageMemoryBarrierInfos[1].srcStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
	ImageMemoryBarrierInfos[1].srcAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	ImageMemoryBarrierInfos[1].dstStageMask = VK_PIPELINE_STAGE_2_BLIT_BIT;
	ImageMemoryBarrierInfos[1].dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
	ImageMemoryBarrierInfos[1].srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfos[1].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfos[1].image = InDstImageVk;
	ImageMemoryBarrierInfos[1].subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	ImageMemoryBarrierInfos[1].subresourceRange.baseMipLevel = 0;
	ImageMemoryBarrierInfos[1].subresourceRange.levelCount = 1;
	ImageMemoryBarrierInfos[1].subresourceRange.baseArrayLayer = 0;
	ImageMemoryBarrierInfos[1].subresourceRange.layerCount = 1;

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.imageMemoryBarrierCount = mm::CountOf(ImageMemoryBarrierInfos);
	DependencyInfo.pImageMemoryBarriers = ImageMemoryBarrierInfos;

	vkCmdPipelineBarrier2(InCommandBufferVk, &DependencyInfo);

	VkImageBlit BlitInfo = {};

	BlitInfo.srcSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	BlitInfo.srcSubresource.baseArrayLayer = 0;
	BlitInfo.srcSubresource.layerCount = 1;
	BlitInfo.srcSubresource.mipLevel = 0;
	BlitInfo.srcOffsets[1].x = InSrcWidth;
	BlitInfo.srcOffsets[1].y = InSrcHeight;
	BlitInfo.srcOffsets[1].z = 1;
	BlitInfo.dstSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	BlitInfo.dstSubresource.baseArrayLayer = 0;
	BlitInfo.dstSubresource.layerCount = 1;
	BlitInfo.dstSubresource.mipLevel = 0;
	BlitInfo.dstOffsets[0].x = 0;
	BlitInfo.dstOffsets[0].y = 0;
	BlitInfo.dstOffsets[0].z = 0;
	BlitInfo.dstOffsets[1].x = InDstWidth;
	BlitInfo.dstOffsets[1].y = InDstHeight;
	BlitInfo.dstOffsets[1].z = 1;

	vkCmdBlitImage(InCommandBufferVk, InSrcImageVk, VK_IMAGE_LAYOUT_GENERAL, InDstImageVk, VK_IMAGE_LAYOUT_GENERAL, 1, &BlitInfo, VK_FILTER_NEAREST);
}

void grlib::PipelineVk::Draw(uint32 InVertexCount)
{
	BeginRendering();

	vkCmdDraw(RenderCommandBufferVk, InVertexCount, 1, 0, 0);
}

void grlib::PipelineVk::DrawInstanced(uint32 InVertexCount, uint32 InInstanceCount)
{
	BeginRendering();

	vkCmdDraw(RenderCommandBufferVk, InVertexCount, InInstanceCount, 0, 0);
}

void grlib::PipelineVk::DrawIndexed(uint32 InFirstIndex, uint32 InIndexCount)
{
	BeginRendering();

	vkCmdDrawIndexed(RenderCommandBufferVk, InIndexCount, 1, InFirstIndex, 0, 0);
}

void grlib::PipelineVk::DrawIndexedInstanced(uint32 InFirstIndex, uint32 InIndexCount, uint32 InInstanceCount)
{
	BeginRendering();

	vkCmdDrawIndexed(RenderCommandBufferVk, InIndexCount, InInstanceCount, InFirstIndex, 0, 0);
}

VkInstance grlib::PipelineVk::GetInstance()
{
	return InstanceVk;
}

VkDevice grlib::PipelineVk::GetDevice()
{
	return DeviceVk;
}

VkPhysicalDevice grlib::PipelineVk::GetPhysicalDevice()
{
	return PhysicalDeviceVk;
}

VmaAllocator grlib::PipelineVk::GetAllocator()
{
	return AllocatorVk;
}

uint32 grlib::PipelineVk::GetGraphicsQueueFamilyIndex()
{
	return GraphicsQueueFamilyIndex;
}

VkQueue grlib::PipelineVk::GetGraphicsQueue()
{
	return GraphicsQueueVk;
}

VkCommandBuffer grlib::PipelineVk::GetTransferCommandBuffer()
{
	return TransferCommandBufferVk;
}

VkCommandBuffer grlib::PipelineVk::GetRenderCommandBuffer()
{
	return RenderCommandBufferVk;
}

VkCommandBuffer grlib::PipelineVk::GetTailCommandBuffer()
{
	return TailCommandBufferVk;
}

uint32 grlib::PipelineVk::AllocImageDescriptor(const VkImageViewCreateInfo& InCreateInfo, bool bInStorage)
{
	uint32 DescriptorIndex = 0;

	if (not ImageDescriptorBitmap.FindNextFree(DescriptorIndex))
	{
		return NO_INDEX;
	}

	ImageDescriptorBitmap.Set(DescriptorIndex);

	VkImageDescriptorInfoEXT ImageDescriptorInfo = {};

	ImageDescriptorInfo.sType = VK_STRUCTURE_TYPE_IMAGE_DESCRIPTOR_INFO_EXT;
	ImageDescriptorInfo.layout = VK_IMAGE_LAYOUT_GENERAL;
	ImageDescriptorInfo.pView = &InCreateInfo;

	VkResourceDescriptorInfoEXT DescriptorInfo = {};

	DescriptorInfo.sType = VK_STRUCTURE_TYPE_RESOURCE_DESCRIPTOR_INFO_EXT;
	DescriptorInfo.type = bInStorage ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
	DescriptorInfo.data.pImage = &ImageDescriptorInfo;

	VkHostAddressRangeEXT WriteAddressRange = {};

	WriteAddressRange.address = mm::Mem::Stride(ResourceHeapAddress, ImageDescriptorSize, DescriptorIndex);
	WriteAddressRange.size = ImageDescriptorSize;

	vkWriteResourceDescriptorsEXT(DeviceVk, 1, &DescriptorInfo, &WriteAddressRange);

	return DescriptorIndex;
}

uint32 grlib::PipelineVk::AllocSamplerDescriptor(const VkSamplerCreateInfo& InCreateInfo)
{
	uint32 DescriptorIndex = 0;

	if (not SamplerDescriptorBitmap.FindNextFree(DescriptorIndex))
	{
		return NO_INDEX;
	}

	SamplerDescriptorBitmap.Set(DescriptorIndex);

	VkHostAddressRangeEXT WriteAddressRange = {};

	WriteAddressRange.address = mm::Mem::Stride(SamplerHeapAddress, SamplerDescriptorSize, DescriptorIndex);
	WriteAddressRange.size = SamplerDescriptorSize;

	vkWriteSamplerDescriptorsEXT(DeviceVk, 1, &InCreateInfo, &WriteAddressRange);

	return DescriptorIndex;
}

void grlib::PipelineVk::FreeImageDescriptor(uint32 InDescriptorIndex)
{
	MM_ASSERT(InDescriptorIndex != NO_INDEX);
	MM_ASSERT(ImageDescriptorBitmap.Test(InDescriptorIndex));

	uint32 ListIndex = grlib::TriNow;

	MM_SCOPED_LOCK(DelayedFreeLock_Tri[ListIndex]);

	grlib::PipelineVkDelayedFree& DelayedFree = DelayedFreeList_Tri[ListIndex].Add();

	DelayedFree.ObjectTypeVk = VK_OBJECT_TYPE_DESCRIPTOR_SET;
	DelayedFree.Descriptor.Index = InDescriptorIndex;
	DelayedFree.Descriptor.bSampler = false;
}

void grlib::PipelineVk::FreeSamplerDescriptor(uint32 InDescriptorIndex, uint32 InCustomBorderColorIndex)
{
	MM_ASSERT(InDescriptorIndex != NO_INDEX);
	MM_ASSERT(SamplerDescriptorBitmap.Test(InDescriptorIndex));

	uint32 ListIndex = grlib::TriNow;

	MM_SCOPED_LOCK(DelayedFreeLock_Tri[ListIndex]);

	grlib::PipelineVkDelayedFree& DelayedFree = DelayedFreeList_Tri[ListIndex].Add();

	DelayedFree.ObjectTypeVk = VK_OBJECT_TYPE_DESCRIPTOR_SET;
	DelayedFree.Descriptor.Index = InDescriptorIndex;
	DelayedFree.Descriptor.CustomBorderColorIndex = InCustomBorderColorIndex;
	DelayedFree.Descriptor.bSampler = true;
}
