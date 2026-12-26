#pragma once

#include "grlib.h"

#include "Viewport.h"

MM_NAMESPACE(grlib)

enum TextureMixMode : uint32
{
	TextureMixMode_None,
	TextureMixMode_Permanent,
	TextureMixMode_Sparse,
};

enum TextureMixState : uint32
{
	TextureMixState_None,
	TextureMixState_Disabled,
	TextureMixState_Enabled,
};

class Texture : public mm::NoCopy
{
public:
	virtual ~Texture();
	void Initialize(const void* InBuffer, uint32 InSize, grlib::TextureUsageFlags InUsageFlags, const grlib::TextureSwizzle* InSwizzle = nullptr);
	void Initialize2D(uint16 InWidth, uint16 InHeight, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void Initialize2DArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void Initialize3D(uint16 InWidth, uint16 InHeight, uint16 InDepth, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void InitializeCube(uint16 InWidth, uint16 InHeight, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void InitializeCubeArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags);
	void InitializeStencilView(grlib::Texture* InTexture);
	void InitializeVk();
	void Finalize();
	void SetData(const void* InData, uint32 InSize, uint32 InFirstLevel, uint32 InLevelCount, bool bInBlockLinear);
	void SetMixData(const void* InBuffer, uint32 InSize);
	void SetMixEnabled(bool bInEnable);
	bool IsInitialized() const;
	uint16 GetWidth() const;
	uint16 GetHeight() const;
	uint16 GetDepth() const;
	uint16 GetLayerCount() const;
	uint16 GetLevelCount() const;
	grlib::Format GetFormat() const;
	grlib::TextureUsageFlags GetUsageFlags() const;
	grlib::TextureMixMode GetMixMode() const;
	grlib::TextureMixState GetMixState() const;
	grlib::Viewport GetViewport() const;
	grlib::Viewport GetViewport(uint16 InLevel) const;
	void BindTexture(uint32 InLocation) const;
	void BindImage(uint32 InLocation) const;
	void SetDebugName(const char* InName);
	VkImage GetImageVk() const;
	VkImageView GetImageViewVk() const;

protected:
	uint16 Width = 0;
	uint16 Height = 0;
	uint16 Depth = 0;
	uint16 LayerCount = 0;
	uint16 LevelCount = 0;
	VmaAllocation AllocationVk = nullptr;
	VmaAllocation MixAllocationVk = nullptr;
	VkImage ImageVk = nullptr;
	VkImageView ImageViewVk = nullptr;
	VkImageView* SliceImageViewsVk = nullptr;
	uint32 SliceImageViewCount = 0;
	uint32 DescriptorIndex = NO_INDEX;
	uint32 MixDescriptorIndex = NO_INDEX;
	uint32 ImageStoreDescriptorIndex = NO_INDEX;
	uint32 ImageLoadDescriptorIndex = NO_INDEX;
	uint64 MixMemoryAlignment = 0;
	uint64 MixMemorySize = 0;
	uint32 MixMemoryBits = 0;
	uint32 SparseLevelCount = 0;
	grlib::TextureTarget Target = grlib::TextureTarget_None;
	grlib::Format Format = grlib::Format_NONE;
	grlib::TextureUsageFlags UsageFlags = grlib::TextureUsageFlag_None;
	grlib::TextureMixMode MixMode = grlib::TextureMixMode_None;
	grlib::TextureMixState MixState = grlib::TextureMixState_None;
	grlib::TextureSwizzle Swizzle[4] = {};

	friend grlib::TextureReadBuffer;
};

MM_NAMESPACE_END()
