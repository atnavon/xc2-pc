#include "Texture.h"

#include "Debug.h"
#include "Device.h"
#include "Helpers.h"
#include "PipelineVk.h"
#include "State.h"
#include "TextureBinary.h"
#include "TextureConversion.h"

#include <vma/vk_mem_alloc.h>
#include <Volk/volk.h>

#if GRLIB_STREAMLINE
#include <sl.h>
#endif

grlib::Texture::~Texture()
{
	Finalize();
}

void grlib::Texture::Initialize(const void* InBuffer, uint32 InSize, grlib::TextureUsageFlags InUsageFlags, const grlib::TextureSwizzle* InSwizzle)
{
	uint32 DataSize = InSize - sizeof(grlib::bin::Texture);
	const grlib::bin::Texture* BinTexture = mm::Mem::Offset<grlib::bin::Texture>(InBuffer, DataSize);

	MM_ASSERT(BinTexture->Version == grlib::bin::MIBL_VERSION);

	grlib::Format StorageFormat = grlib::Format(BinTexture->Format);

	if (InSwizzle)
	{
		mm::Mem::CopyN(Swizzle, InSwizzle, mm::CountOf(Swizzle));
	}
	else
	{
		if (mm::OneOf(StorageFormat, grlib::Format_RGTC1_UNORM, grlib::Format_R8))
		{
			Swizzle[0] = grlib::TextureSwizzle_Red;
			Swizzle[1] = grlib::TextureSwizzle_Red;
			Swizzle[2] = grlib::TextureSwizzle_Red;
			Swizzle[3] = grlib::TextureSwizzle_One;
		}

		if (StorageFormat == grlib::Format_RGBX8)
		{
			Swizzle[3] = grlib::TextureSwizzle_One;
		}
	}

	if (BinTexture->Target == grlib::bin::TextureTarget_2D)
	{
		Initialize2D(BinTexture->Width, BinTexture->Height, BinTexture->LevelCount, StorageFormat, InUsageFlags | grlib::TextureUsageFlag_Transfer);
	}
	else if (BinTexture->Target == grlib::bin::TextureTarget_3D)
	{
		Initialize3D(BinTexture->Width, BinTexture->Height, BinTexture->Depth, BinTexture->LevelCount, StorageFormat, InUsageFlags | grlib::TextureUsageFlag_Transfer);
	}
	else if (BinTexture->Target == grlib::bin::TextureTarget_Cube)
	{
		InitializeCube(BinTexture->Width, BinTexture->Height, BinTexture->LevelCount, StorageFormat, InUsageFlags | grlib::TextureUsageFlag_Transfer);
	}
	else
	{
		MM_UNREACHABLE();
	}

	uint32 FirstLevel = (UsageFlags & grlib::TextureUsageFlag_Mix) ? 1 : 0;

	SetData(InBuffer, InSize, FirstLevel, BinTexture->LevelCount, true);
}

void grlib::Texture::Initialize2D(uint16 InWidth, uint16 InHeight, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Finalize();

	Target = grlib::TextureTarget_2D;
	Width = InWidth;
	Height = InHeight;
	Depth = 1;
	LayerCount = 1;
	LevelCount = InLevelCount;
	Format = InFormat;
	UsageFlags = InUsageFlags;

	InitializeVk();
}

void grlib::Texture::Initialize2DArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Finalize();

	Target = grlib::TextureTarget_2DArray;
	Width = InWidth;
	Height = InHeight;
	Depth = 1;
	LayerCount = InLayerCount;
	LevelCount = InLevelCount;
	Format = InFormat;
	UsageFlags = InUsageFlags;

	InitializeVk();
}

void grlib::Texture::Initialize3D(uint16 InWidth, uint16 InHeight, uint16 InDepth, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Finalize();

	Target = grlib::TextureTarget_3D;
	Width = InWidth;
	Height = InHeight;
	Depth = InDepth;
	LayerCount = 1;
	LevelCount = InLevelCount;
	Format = InFormat;
	UsageFlags = InUsageFlags;

	InitializeVk();
}

void grlib::Texture::InitializeCube(uint16 InWidth, uint16 InHeight, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Finalize();

	Target = grlib::TextureTarget_Cube;
	Width = InWidth;
	Height = InHeight;
	Depth = 1;
	LayerCount = grlib::CubeFace_COUNT;
	LevelCount = InLevelCount;
	Format = InFormat;
	UsageFlags = InUsageFlags;

	InitializeVk();
}

void grlib::Texture::InitializeCubeArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Finalize();

	Target = grlib::TextureTarget_CubeArray;
	Width = InWidth;
	Height = InHeight;
	Depth = 1;
	LayerCount = InLayerCount * grlib::CubeFace_COUNT;
	LevelCount = InLevelCount;
	Format = InFormat;
	UsageFlags = InUsageFlags;

	InitializeVk();
}

void grlib::Texture::InitializeStencilView(grlib::Texture* InTexture)
{
	Finalize();

	Width = InTexture->Width;
	Height = InTexture->Height;
	Depth = 1;
	LayerCount = 1;
	LevelCount = 1;
	Format = InTexture->Format;
	UsageFlags = grlib::TextureUsageFlag_Texture;

	VkFormat FormatVk = grlib::GetFormatVk(Format);
	VkImageViewCreateInfo ViewCreateInfo = {};

	ViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	ViewCreateInfo.image = InTexture->ImageVk;
	ViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	ViewCreateInfo.format = FormatVk;
	ViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_STENCIL_BIT;
	ViewCreateInfo.subresourceRange.baseMipLevel = 0;
	ViewCreateInfo.subresourceRange.levelCount = 1;
	ViewCreateInfo.subresourceRange.baseArrayLayer = 0;
	ViewCreateInfo.subresourceRange.layerCount = 1;

	vkCreateImageView(grlib::PipelineVk::GetDevice(), &ViewCreateInfo, nullptr, &ImageViewVk);

	DescriptorIndex = grlib::PipelineVk::AllocImageDescriptor(ViewCreateInfo, false);
}

void grlib::Texture::InitializeVk()
{
	if (grlib::PipelineVk::VendorId == grlib::VENDOR_ID_AMD)
	{
		switch (Format)
		{
			case grlib::Format_DEPTH24:
				Format = grlib::Format_DEPTH32F;
				break;
			case grlib::Format_DEPTH24_STENCIL8:
				Format = grlib::Format_DEPTH32F_STENCIL8;
				break;
		}
	}

	if (UsageFlags & grlib::TextureUsageFlag_Mix)
	{
		Width *= 2;
		Height *= 2;
		LevelCount++;

		uint32 PageSizeX;
		uint32 PageSizeY;

		grlib::State::GetSparseTexturePageSize(Format, PageSizeX, PageSizeY);

		if (PageSizeX and PageSizeY and not (Width % PageSizeX) and not (Height % PageSizeY))
		{
			MixMode = grlib::TextureMixMode_Sparse;
		}
		else
		{
			MixMode = grlib::TextureMixMode_Permanent;
		}
	}
	else
	{
		MixMode = grlib::TextureMixMode_None;
	}

	VkFormat FormatVk = grlib::GetFormatVk(Format);
	VkImageCreateInfo ImageCreateInfo = {};

	ImageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;

	if (MixMode == grlib::TextureMixMode_Sparse)
	{
		ImageCreateInfo.flags |= VK_IMAGE_CREATE_SPARSE_BINDING_BIT;
		ImageCreateInfo.flags |= VK_IMAGE_CREATE_SPARSE_RESIDENCY_BIT;
	}

	mm::InlineVector<VkFormat, 2> ImageFormatsVk;

	if (UsageFlags & grlib::TextureUsageFlag_Image)
	{
		VkFormat ImageLoadFormatVk = grlib::GetImageLoadFormatVk(Format);

		if (FormatVk != ImageLoadFormatVk)
		{
			ImageCreateInfo.flags |= VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT;

			ImageFormatsVk.Add(FormatVk);
			ImageFormatsVk.Add(ImageLoadFormatVk);
		}
	}

	switch (Target)
	{
		case grlib::TextureTarget_2D:
		{
			ImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;

			break;
		}
		case grlib::TextureTarget_2DArray:
		{
			ImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;

			break;
		}
		case grlib::TextureTarget_3D:
		{
			if (UsageFlags & grlib::TextureUsageFlag_ColorTarget)
			{
				ImageCreateInfo.flags |= VK_IMAGE_CREATE_2D_ARRAY_COMPATIBLE_BIT;
			}

			ImageCreateInfo.imageType = VK_IMAGE_TYPE_3D;

			break;
		}
		case grlib::TextureTarget_Cube:
		{
			ImageCreateInfo.flags |= VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT;
			ImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;

			break;
		}
		case grlib::TextureTarget_CubeArray:
		{
			ImageCreateInfo.flags |= VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT;
			ImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;

			break;
		}
	}

	ImageCreateInfo.format = FormatVk;
	ImageCreateInfo.extent.width = Width;
	ImageCreateInfo.extent.height = Height;
	ImageCreateInfo.extent.depth = Depth;
	ImageCreateInfo.mipLevels = LevelCount;
	ImageCreateInfo.arrayLayers = LayerCount;
	ImageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	ImageCreateInfo.usage = grlib::GetImageUsageVk(UsageFlags);

	VkImageFormatListCreateInfo FormatListCreateInfo = {};

	if (not ImageFormatsVk.IsEmpty())
	{
		FormatListCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_FORMAT_LIST_CREATE_INFO;
		FormatListCreateInfo.pViewFormats = ImageFormatsVk.GetData();
		FormatListCreateInfo.viewFormatCount = ImageFormatsVk.GetSize();

		ImageCreateInfo.pNext = &FormatListCreateInfo;
	}

	if (MixMode == grlib::TextureMixMode_Sparse)
	{
		vkCreateImage(grlib::PipelineVk::GetDevice(), &ImageCreateInfo, nullptr, &ImageVk);

		VkImageCreateInfo MixImageCreateInfo = ImageCreateInfo;

		MixImageCreateInfo.mipLevels = 1;

		VkDeviceImageMemoryRequirements MixDeviceImageMemoryRequirements = {};

		MixDeviceImageMemoryRequirements.sType = VK_STRUCTURE_TYPE_DEVICE_IMAGE_MEMORY_REQUIREMENTS;
		MixDeviceImageMemoryRequirements.pCreateInfo = &MixImageCreateInfo;
		MixDeviceImageMemoryRequirements.planeAspect = VK_IMAGE_ASPECT_COLOR_BIT;

		VkMemoryRequirements2 MixMemoryRequirements = {};

		MixMemoryRequirements.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2;

		vkGetDeviceImageMemoryRequirements(grlib::PipelineVk::GetDevice(), &MixDeviceImageMemoryRequirements, &MixMemoryRequirements);

		ImageCreateInfo.extent.width /= 2;
		ImageCreateInfo.extent.height /= 2;

		VkDeviceImageMemoryRequirements DeviceImageMemoryRequirements = {};

		DeviceImageMemoryRequirements.sType = VK_STRUCTURE_TYPE_DEVICE_IMAGE_MEMORY_REQUIREMENTS;
		DeviceImageMemoryRequirements.pCreateInfo = &ImageCreateInfo;
		DeviceImageMemoryRequirements.planeAspect = VK_IMAGE_ASPECT_COLOR_BIT;

		VkMemoryRequirements2 MemoryRequirements = {};

		MemoryRequirements.sType = VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2;

		vkGetDeviceImageMemoryRequirements(grlib::PipelineVk::GetDevice(), &DeviceImageMemoryRequirements, &MemoryRequirements);

		VmaAllocationCreateInfo AllocationCreateInfo = {};

		AllocationCreateInfo.usage = VMA_MEMORY_USAGE_UNKNOWN;
		AllocationCreateInfo.requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
		AllocationCreateInfo.memoryTypeBits = MemoryRequirements.memoryRequirements.memoryTypeBits;

		VmaAllocationInfo AllocationInfo;

		vmaAllocateMemory(grlib::PipelineVk::GetAllocator(), &MemoryRequirements.memoryRequirements, &AllocationCreateInfo, &AllocationVk, &AllocationInfo);

		VkSparseMemoryBind SparseMemoryBind = {};

		SparseMemoryBind.resourceOffset = MixMemoryRequirements.memoryRequirements.size;
		SparseMemoryBind.size = MemoryRequirements.memoryRequirements.size;
		SparseMemoryBind.memory = AllocationInfo.deviceMemory;
		SparseMemoryBind.memoryOffset = AllocationInfo.offset;

		VkSparseImageOpaqueMemoryBindInfo SparseImageOpaqueMemoryBindInfo = {};

		SparseImageOpaqueMemoryBindInfo.bindCount = 1;
		SparseImageOpaqueMemoryBindInfo.image = ImageVk;
		SparseImageOpaqueMemoryBindInfo.pBinds = &SparseMemoryBind;

		VkBindSparseInfo BindSparseInfo = {};

		BindSparseInfo.sType = VK_STRUCTURE_TYPE_BIND_SPARSE_INFO;
		BindSparseInfo.imageOpaqueBindCount = 1;
		BindSparseInfo.pImageOpaqueBinds = &SparseImageOpaqueMemoryBindInfo;

		vkQueueBindSparse(grlib::PipelineVk::GetGraphicsQueue(), 1, &BindSparseInfo, nullptr);

		MixMemorySize = MixMemoryRequirements.memoryRequirements.size;
		MixMemoryAlignment = MixMemoryRequirements.memoryRequirements.alignment;
		MixMemoryBits = MixMemoryRequirements.memoryRequirements.memoryTypeBits;
	}
	else
	{
		VmaAllocationCreateInfo AllocationCreateInfo = {};

		AllocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
		AllocationCreateInfo.preferredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;

		VmaAllocationInfo AllocationInfo;

		vmaCreateImage(grlib::PipelineVk::GetAllocator(), &ImageCreateInfo, &AllocationCreateInfo, &ImageVk, &AllocationVk, &AllocationInfo);
	}

	VkImageViewCreateInfo ViewCreateInfo = {};

	ViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	ViewCreateInfo.image = ImageVk;

	switch (Target)
	{
		case grlib::TextureTarget_2D:
			ViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
			break;
		case grlib::TextureTarget_2DArray:
			ViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY;
			break;
		case grlib::TextureTarget_3D:
			ViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_3D;
			break;
		case grlib::TextureTarget_Cube:
			ViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_CUBE;
			break;
		case grlib::TextureTarget_CubeArray:
			ViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_CUBE_ARRAY;
			break;
	}

	ViewCreateInfo.format = FormatVk;
	ViewCreateInfo.components.r = grlib::GetTextureSwizzleVk(Swizzle[0]);
	ViewCreateInfo.components.g = grlib::GetTextureSwizzleVk(Swizzle[1]);
	ViewCreateInfo.components.b = grlib::GetTextureSwizzleVk(Swizzle[2]);
	ViewCreateInfo.components.a = grlib::GetTextureSwizzleVk(Swizzle[3]);

	if (grlib::IsDepthFormat(Format))
	{
		ViewCreateInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_DEPTH_BIT;
	}
	else if (grlib::IsStencilFormat(Format))
	{
		ViewCreateInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
	}
	else
	{
		ViewCreateInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_COLOR_BIT;
	}

	if (UsageFlags & grlib::TextureUsageFlag_Mix)
	{
		ViewCreateInfo.subresourceRange.baseMipLevel = 1;
		ViewCreateInfo.subresourceRange.levelCount = LevelCount - 1;
	}
	else
	{
		ViewCreateInfo.subresourceRange.baseMipLevel = 0;
		ViewCreateInfo.subresourceRange.levelCount = LevelCount;
	}

	ViewCreateInfo.subresourceRange.baseArrayLayer = 0;
	ViewCreateInfo.subresourceRange.layerCount = LayerCount;

	vkCreateImageView(grlib::PipelineVk::GetDevice(), &ViewCreateInfo, nullptr, &ImageViewVk);

	if (UsageFlags & grlib::TextureUsageFlag_Texture)
	{
		DescriptorIndex = grlib::PipelineVk::AllocImageDescriptor(ViewCreateInfo, false);
	}

	if (UsageFlags & grlib::TextureUsageFlag_Mix)
	{
		ViewCreateInfo.subresourceRange.baseMipLevel = 0;
		ViewCreateInfo.subresourceRange.levelCount = LevelCount;

		MixDescriptorIndex = grlib::PipelineVk::AllocImageDescriptor(ViewCreateInfo, false);
	}

	if (UsageFlags & grlib::TextureUsageFlag_Image)
	{
		ImageStoreDescriptorIndex = grlib::PipelineVk::AllocImageDescriptor(ViewCreateInfo, true);

		VkFormat ImageLoadFormatVk = grlib::GetImageLoadFormatVk(Format);

		if (ViewCreateInfo.format == ImageLoadFormatVk)
		{
			ImageLoadDescriptorIndex = ImageStoreDescriptorIndex;
		}
		else
		{
			ViewCreateInfo.format = ImageLoadFormatVk;

			ImageLoadDescriptorIndex = grlib::PipelineVk::AllocImageDescriptor(ViewCreateInfo, true);
		}
	}

	if (UsageFlags & grlib::TextureUsageFlag_ColorTarget)
	{
		if (Depth == 1 and LayerCount == 1 and LevelCount == 1)
		{
			SliceImageViewsVk = &ImageViewVk;
		}
		else
		{
			uint32 DepthOrLayerCount = mm::Math::Max(Depth, LayerCount);

			SliceImageViewCount = DepthOrLayerCount * LevelCount;
			SliceImageViewsVk = mm::NewN<VkImageView>(MM_TAG_ALLOC(grlib::Mem_System), SliceImageViewCount);

			for (uint32 i = 0; i < DepthOrLayerCount; ++i)
			{
				for (uint32 j = 0; j < LevelCount; ++j)
				{
					VkImageViewCreateInfo LevelViewCreateInfo = {};

					LevelViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
					LevelViewCreateInfo.image = ImageVk;
					LevelViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
					LevelViewCreateInfo.format = FormatVk;
					LevelViewCreateInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_COLOR_BIT;
					LevelViewCreateInfo.subresourceRange.baseMipLevel = j;
					LevelViewCreateInfo.subresourceRange.levelCount = 1;
					LevelViewCreateInfo.subresourceRange.baseArrayLayer = i;
					LevelViewCreateInfo.subresourceRange.layerCount = 1;

					vkCreateImageView(grlib::PipelineVk::GetDevice(), &LevelViewCreateInfo, nullptr, &SliceImageViewsVk[mm::Math::Index2D(i, j, LevelCount)]);
				}
			}
		}
	}

	VkImageMemoryBarrier2 ImageMemoryBarrierInfo = {};

	ImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
	ImageMemoryBarrierInfo.newLayout = VK_IMAGE_LAYOUT_GENERAL;
	ImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_NONE;
	ImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_NONE;
	ImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
	ImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT;
	ImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
	ImageMemoryBarrierInfo.image = ImageVk;

	if (UsageFlags & grlib::TextureUsageFlag_DepthStencilTarget)
	{
		if (grlib::IsDepthFormat(Format))
		{
			ImageMemoryBarrierInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_DEPTH_BIT;
		}

		if (grlib::IsStencilFormat(Format))
		{
			ImageMemoryBarrierInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
		}
	}
	else
	{
		ImageMemoryBarrierInfo.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_COLOR_BIT;
	}

	ImageMemoryBarrierInfo.subresourceRange.baseMipLevel = 0;
	ImageMemoryBarrierInfo.subresourceRange.levelCount = LevelCount;
	ImageMemoryBarrierInfo.subresourceRange.baseArrayLayer = 0;
	ImageMemoryBarrierInfo.subresourceRange.layerCount = LayerCount;

	if (Target == grlib::TextureTarget_3D and (UsageFlags & grlib::TextureUsageFlag_ColorTarget))
	{
		ImageMemoryBarrierInfo.subresourceRange.layerCount = VK_REMAINING_ARRAY_LAYERS;
	}

	VkDependencyInfo DependencyInfo = {};

	DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
	DependencyInfo.imageMemoryBarrierCount = 1;
	DependencyInfo.pImageMemoryBarriers = &ImageMemoryBarrierInfo;

	vkCmdPipelineBarrier2(grlib::PipelineVk::GetTransferCommandBuffer(), &DependencyInfo);
}

void grlib::Texture::Finalize()
{
	if (SliceImageViewCount)
	{
		for (uint32 i = 0; i < SliceImageViewCount; ++i)
		{
			grlib::PipelineVk::DelayedFree(SliceImageViewsVk[i]);
		}

		mm::SafeDeleteN(grlib::Mem_System, SliceImageViewsVk, SliceImageViewCount);

		SliceImageViewCount = 0;
	}

	if (ImageStoreDescriptorIndex != NO_INDEX)
	{
		grlib::PipelineVk::FreeImageDescriptor(ImageStoreDescriptorIndex);

		if (ImageLoadDescriptorIndex == ImageStoreDescriptorIndex)
		{
			ImageLoadDescriptorIndex = NO_INDEX;
		}

		ImageStoreDescriptorIndex = NO_INDEX;
	}

	if (ImageLoadDescriptorIndex != NO_INDEX)
	{
		grlib::PipelineVk::FreeImageDescriptor(ImageLoadDescriptorIndex);

		ImageLoadDescriptorIndex = NO_INDEX;
	}

	if (MixDescriptorIndex != NO_INDEX)
	{
		grlib::PipelineVk::FreeImageDescriptor(MixDescriptorIndex);

		MixDescriptorIndex = NO_INDEX;
	}

	if (ImageViewVk)
	{
		grlib::PipelineVk::DelayedFree(ImageViewVk);

		ImageViewVk = nullptr;
	}

	if (MixAllocationVk)
	{
		grlib::PipelineVk::DelayedFree(MixAllocationVk);

		MixAllocationVk = nullptr;
	}

	if (ImageVk)
	{
		grlib::PipelineVk::DelayedFree(ImageVk, AllocationVk);

		ImageVk = nullptr;
		AllocationVk = nullptr;
	}

	if (DescriptorIndex != NO_INDEX)
	{
		grlib::PipelineVk::FreeImageDescriptor(DescriptorIndex);

		DescriptorIndex = NO_INDEX;
	}

	Width = 0;
	Height = 0;
	Depth = 0;
	LayerCount = 0;
	LevelCount = 0;
	SparseLevelCount = 0;
	Target = grlib::TextureTarget_None;
	Format = grlib::Format_NONE;
	UsageFlags = grlib::TextureUsageFlag_None;
	MixMode = grlib::TextureMixMode_None;
	MixState = grlib::TextureMixState_None;
}

void grlib::Texture::SetData(const void* InData, uint32 InSize, uint32 InFirstLevel, uint32 InLevelCount, bool bInBlockLinear)
{
	MM_ASSERT(UsageFlags & grlib::TextureUsageFlag_Transfer);

	uint32 BytesPerPixel = grlib::GetPixelSize(Format);
	uint32 BlockSize = grlib::GetBlockSize(Format);
	uint32 LevelWidth = mm::Math::Max(Width >> InFirstLevel, 1);
	uint32 LevelHeight = mm::Math::Max(Height >> InFirstLevel, 1);
	uint32 LevelDepth = mm::Math::Max(Depth >> InFirstLevel, 1);
	uint32 LevelDataOffset = 0;
	uint32 LinearDataSize;

	if (bInBlockLinear)
	{
		LinearDataSize = grlib::TextureGetLinearSize(LevelWidth, LevelHeight, LevelDepth, InLevelCount, LayerCount, Format);
	}
	else
	{
		LinearDataSize = InSize;
	}

	VkDeviceMemoryImageCopyKHR Regions[32] = {};
	uint32 RegionCount = 0;
	VkBufferCreateInfo BufferCreateInfo = {};

	BufferCreateInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	BufferCreateInfo.size = LinearDataSize;
	BufferCreateInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT;

	VmaAllocationCreateInfo AllocationCreateInfo = {};

	AllocationCreateInfo.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST;
	AllocationCreateInfo.flags = VMA_ALLOCATION_CREATE_MAPPED_BIT | VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
	AllocationCreateInfo.requiredFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

	VkBuffer StagingBufferVk;
	VmaAllocation StagingBufferAllocationVk;
	VmaAllocationInfo AllocationInfo;

	vmaCreateBuffer(grlib::PipelineVk::GetAllocator(), &BufferCreateInfo, &AllocationCreateInfo, &StagingBufferVk, &StagingBufferAllocationVk, &AllocationInfo);

	VkBufferDeviceAddressInfo DeviceAddressInfo = {};

	DeviceAddressInfo.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO;
	DeviceAddressInfo.buffer = StagingBufferVk;

	uint64 StagingDeviceAddressVk = vkGetBufferDeviceAddress(grlib::PipelineVk::GetDevice(), &DeviceAddressInfo);

	if (bInBlockLinear)
	{
		grlib::TextureBlockLinearToLinear(AllocationInfo.pMappedData, InData, LevelWidth, LevelHeight, LevelDepth, InLevelCount, LayerCount, Format);
	}
	else
	{
		mm::Mem::Copy(AllocationInfo.pMappedData, InData, LinearDataSize);
	}

	for (uint32 i = InFirstLevel; i < InFirstLevel + InLevelCount; ++i)
	{
		uint32 LevelSize;

		if (BlockSize > 1)
		{
			uint32 BlockWidth = mm::Math::DivRoundUp(LevelWidth, BlockSize);
			uint32 BlockHeight = mm::Math::DivRoundUp(LevelHeight, BlockSize);

			LevelSize = BlockWidth * BlockHeight * LevelDepth * BytesPerPixel * LayerCount;
		}
		else
		{
			LevelSize = LevelWidth * LevelHeight * LevelDepth * BytesPerPixel * LayerCount;
		}

		Regions[RegionCount].sType = VK_STRUCTURE_TYPE_DEVICE_MEMORY_IMAGE_COPY_KHR;
		Regions[RegionCount].addressRange.address = StagingDeviceAddressVk + LevelDataOffset;
		Regions[RegionCount].addressRange.size = LevelSize;
		Regions[RegionCount].addressFlags = VK_ADDRESS_COMMAND_FULLY_BOUND_BIT_KHR;
		Regions[RegionCount].imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		Regions[RegionCount].imageSubresource.mipLevel = i;
		Regions[RegionCount].imageSubresource.baseArrayLayer = 0;
		Regions[RegionCount].imageSubresource.layerCount = LayerCount;
		Regions[RegionCount].imageLayout = VK_IMAGE_LAYOUT_GENERAL;
		Regions[RegionCount].imageExtent.width = LevelWidth;
		Regions[RegionCount].imageExtent.height = LevelHeight;
		Regions[RegionCount].imageExtent.depth = LevelDepth;

		RegionCount++;

		LevelWidth = mm::Math::Max(LevelWidth >> 1, 1);
		LevelHeight = mm::Math::Max(LevelHeight >> 1, 1);
		LevelDepth = mm::Math::Max(LevelDepth >> 1, 1);
		LevelDataOffset += LevelSize;
	}

	VkCopyDeviceMemoryImageInfoKHR CopyDeviceMemoryImageInfo = {};

	CopyDeviceMemoryImageInfo.sType = VK_STRUCTURE_TYPE_COPY_DEVICE_MEMORY_IMAGE_INFO_KHR;
	CopyDeviceMemoryImageInfo.image = ImageVk;
	CopyDeviceMemoryImageInfo.regionCount = RegionCount;
	CopyDeviceMemoryImageInfo.pRegions = Regions;

	vkCmdCopyMemoryToImageKHR(grlib::PipelineVk::GetTransferCommandBuffer(), &CopyDeviceMemoryImageInfo);

	grlib::PipelineVk::DelayedFree(StagingBufferVk, StagingBufferAllocationVk);
}

void grlib::Texture::SetMixData(const void* InBuffer, uint32 InSize)
{
	MM_ASSERT(MixMode != grlib::TextureMixMode_None);
	MM_ASSERT(MixState == grlib::TextureMixState_None);

	if (MixMode == grlib::TextureMixMode_Sparse)
	{
		VkMemoryRequirements MixMemoryRequirements = {};

		MixMemoryRequirements.size = MixMemorySize;
		MixMemoryRequirements.alignment = MixMemoryAlignment;
		MixMemoryRequirements.memoryTypeBits = MixMemoryBits;

		VmaAllocationCreateInfo MixAllocationCreateInfo = {};

		MixAllocationCreateInfo.usage = VMA_MEMORY_USAGE_UNKNOWN;
		MixAllocationCreateInfo.requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
		MixAllocationCreateInfo.memoryTypeBits = MixMemoryRequirements.memoryTypeBits;

		VmaAllocationInfo MixAllocationInfo;

		vmaAllocateMemory(grlib::PipelineVk::GetAllocator(), &MixMemoryRequirements, &MixAllocationCreateInfo, &MixAllocationVk, &MixAllocationInfo);

		VkSparseMemoryBind SparseMemoryBind = {};

		SparseMemoryBind.resourceOffset = 0;
		SparseMemoryBind.size = MixMemorySize;
		SparseMemoryBind.memory = MixAllocationInfo.deviceMemory;
		SparseMemoryBind.memoryOffset = MixAllocationInfo.offset;

		VkSparseImageOpaqueMemoryBindInfo SparseImageOpaqueMemoryBindInfo = {};

		SparseImageOpaqueMemoryBindInfo.bindCount = 1;
		SparseImageOpaqueMemoryBindInfo.image = ImageVk;
		SparseImageOpaqueMemoryBindInfo.pBinds = &SparseMemoryBind;

		VkBindSparseInfo BindSparseInfo = {};

		BindSparseInfo.sType = VK_STRUCTURE_TYPE_BIND_SPARSE_INFO;
		BindSparseInfo.imageOpaqueBindCount = 1;
		BindSparseInfo.pImageOpaqueBinds = &SparseImageOpaqueMemoryBindInfo;

		vkQueueBindSparse(grlib::PipelineVk::GetGraphicsQueue(), 1, &BindSparseInfo, nullptr);
	}

	SetData(InBuffer, InSize, 0, 1, true);

	MixState = grlib::TextureMixState_Enabled;
}

void grlib::Texture::SetMixEnabled(bool bInEnable)
{
	MM_ASSERT(MixMode != grlib::TextureMixMode_None);

	if (bInEnable)
	{
		if (MixState != grlib::TextureMixState_Disabled)
		{
			return;
		}
	}
	else
	{
		if (MixState != grlib::TextureMixState_Enabled)
		{
			return;
		}
	}

	if (bInEnable)
	{
		if (MixMode == grlib::TextureMixMode_Permanent)
		{
			MixState = grlib::TextureMixState_Enabled;
		}
	}
	else
	{
		if (MixMode == grlib::TextureMixMode_Sparse)
		{
			VkSparseMemoryBind SparseMemoryBind = {};

			SparseMemoryBind.resourceOffset = 0;
			SparseMemoryBind.size = MixMemorySize;

			VkSparseImageOpaqueMemoryBindInfo SparseImageOpaqueMemoryBindInfo = {};

			SparseImageOpaqueMemoryBindInfo.bindCount = 1;
			SparseImageOpaqueMemoryBindInfo.image = ImageVk;
			SparseImageOpaqueMemoryBindInfo.pBinds = &SparseMemoryBind;

			VkBindSparseInfo BindSparseInfo = {};

			BindSparseInfo.sType = VK_STRUCTURE_TYPE_BIND_SPARSE_INFO;
			BindSparseInfo.imageOpaqueBindCount = 1;
			BindSparseInfo.pImageOpaqueBinds = &SparseImageOpaqueMemoryBindInfo;

			vkQueueBindSparse(grlib::PipelineVk::GetGraphicsQueue(), 1, &BindSparseInfo, nullptr);

			grlib::PipelineVk::DelayedFree(MixAllocationVk);

			MixAllocationVk = nullptr;

			MixState = grlib::TextureMixState_None;
		}
		else
		{
			MixState = grlib::TextureMixState_Disabled;
		}
	}
}

bool grlib::Texture::IsInitialized() const
{
	return ImageVk != 0;
}

uint16 grlib::Texture::GetWidth() const
{
	return Width;
}

uint16 grlib::Texture::GetHeight() const
{
	return Height;
}

uint16 grlib::Texture::GetDepth() const
{
	return Depth;
}

uint16 grlib::Texture::GetLayerCount() const
{
	return LayerCount;
}

uint16 grlib::Texture::GetLevelCount() const
{
	return LevelCount;
}

grlib::Format grlib::Texture::GetFormat() const
{
	return Format;
}

grlib::TextureUsageFlags grlib::Texture::GetUsageFlags() const
{
	return UsageFlags;
}

grlib::TextureMixMode grlib::Texture::GetMixMode() const
{
	return MixMode;
}

grlib::TextureMixState grlib::Texture::GetMixState() const
{
	return MixState;
}

grlib::Viewport grlib::Texture::GetViewport() const
{
	grlib::Viewport Viewport;

	Viewport.X = 0;
	Viewport.Y = 0;
	Viewport.Width = Width;
	Viewport.Height = Height;

	return Viewport;
}

grlib::Viewport grlib::Texture::GetViewport(uint16 InLevel) const
{
	grlib::Viewport Viewport;

	Viewport.X = 0;
	Viewport.Y = 0;
	Viewport.Width = Width;
	Viewport.Height = Height;

	for (uint32 i = 0; i < InLevel; ++i)
	{
		Viewport.Width /= 2;
		Viewport.Height /= 2;
	}

	return Viewport;
}

void grlib::Texture::BindTexture(uint32 InLocation) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(UsageFlags & grlib::TextureUsageFlag_Texture);

	if (MixState == grlib::TextureMixState_Enabled)
	{
		MM_ASSERT(MixDescriptorIndex != NO_INDEX);

		grlib::PipelineVk::SetTexture(InLocation, MixDescriptorIndex);
	}
	else
	{
		MM_ASSERT(DescriptorIndex != NO_INDEX);

		grlib::PipelineVk::SetTexture(InLocation, DescriptorIndex);
	}
}

void grlib::Texture::BindImage(uint32 InLocation) const
{
	if (InLocation == NO_INDEX)
	{
		return;
	}

	MM_ASSERT(UsageFlags & grlib::TextureUsageFlag_Image);

	MM_ASSERT(ImageLoadDescriptorIndex != NO_INDEX);
	MM_ASSERT(ImageStoreDescriptorIndex != NO_INDEX);

	grlib::PipelineVk::SetImage((InLocation * 2) + 0, ImageLoadDescriptorIndex);
	grlib::PipelineVk::SetImage((InLocation * 2) + 1, ImageStoreDescriptorIndex);
}

void grlib::Texture::SetDebugName(const char* InName)
{
	vmaSetAllocationName(grlib::PipelineVk::GetAllocator(), AllocationVk, InName);

	grlib::Debug::SetObjectName(VK_OBJECT_TYPE_IMAGE, ImageVk, InName);
	grlib::Debug::SetObjectName(VK_OBJECT_TYPE_IMAGE_VIEW, ImageViewVk, InName);

	for (uint32 i = 0; i < SliceImageViewCount; ++i)
	{
		grlib::Debug::SetObjectName(VK_OBJECT_TYPE_IMAGE_VIEW, SliceImageViewsVk[i], InName);
	}
}

VkImage grlib::Texture::GetImageVk() const
{
	return ImageVk;
}

VkImageView grlib::Texture::GetImageViewVk() const
{
	return ImageViewVk;
}
