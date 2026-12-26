#include "ColorTarget.h"

#include "Helpers.h"
#include "PipelineVk.h"

#include <Volk/volk.h>

void grlib::ColorTarget::InitializeColorTarget(uint16 InWidth, uint16 InHeight, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Initialize2D(InWidth, InHeight, 1, InFormat, InUsageFlags);
}

void grlib::ColorTarget::InitializeColorTargetArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Initialize2DArray(InWidth, InHeight, InLayerCount, InLevelCount, InFormat, InUsageFlags);
}

void grlib::ColorTarget::InitializeColorTargetVolume(uint16 InWidth, uint16 InHeight, uint16 InDepth, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	Initialize3D(InWidth, InHeight, InDepth, InLevelCount, InFormat, InUsageFlags);
}

void grlib::ColorTarget::InitializeColorTargetCube(uint16 InWidth, uint16 InHeight, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	InitializeCube(InWidth, InHeight, InLevelCount, InFormat, InUsageFlags);
}

void grlib::ColorTarget::InitializeColorTargetCubeArray(uint16 InWidth, uint16 InHeight, uint16 InLayerCount, uint16 InLevelCount, grlib::Format InFormat, grlib::TextureUsageFlags InUsageFlags)
{
	InitializeCubeArray(InWidth, InHeight, InLayerCount, InLevelCount, InFormat, InUsageFlags);
}

void grlib::ColorTarget::ClearColor(const float* InColor)
{
	MM_ASSERT(UsageFlags & grlib::TextureUsageFlag_Clear);

	grlib::PipelineVk::ClearColor(ImageVk, LayerCount, LevelCount, InColor);
}

void grlib::ColorTarget::ClearColorInt(const uint32* InColor)
{
	MM_ASSERT(UsageFlags & grlib::TextureUsageFlag_Clear);

	grlib::PipelineVk::ClearColor(ImageVk, LayerCount, LevelCount, mm::PtrCast<float>(InColor));
}
void grlib::ColorTarget::BindColorTarget() const
{
	MM_ASSERT(ImageVk);

	grlib::PipelineVk::SetColorTarget(ImageVk, ImageViewVk, Width, Height);
}

void grlib::ColorTarget::BindColorTarget(uint32 InLevel) const
{
	MM_ASSERT(ImageVk);

	grlib::PipelineVk::SetColorTarget(ImageVk, SliceImageViewsVk[InLevel], mm::Math::Max(Width >> InLevel, 1), mm::Math::Max(Height >> InLevel, 1));
}

void grlib::ColorTarget::BindColorTargetLayer(uint32 InLayer)
{
	MM_ASSERT(ImageVk);

	grlib::PipelineVk::SetColorTarget(ImageVk, SliceImageViewsVk[mm::Math::Index2D(InLayer, 0, LevelCount)], Width, Height);
}

void grlib::ColorTarget::BindColorTargetLayer(uint32 InLayer, uint32 InLevel)
{
	MM_ASSERT(ImageVk);

	grlib::PipelineVk::SetColorTarget(ImageVk, SliceImageViewsVk[mm::Math::Index2D(InLayer, InLevel, LevelCount)], mm::Math::Max(Width >> InLevel, 1), mm::Math::Max(Height >> InLevel, 1));
}

void grlib::ColorTarget::BarrierRead()
{
	MM_ASSERT(ImageVk);

	uint32 BarrierLayerCount = LayerCount;

	if (Target == grlib::TextureTarget_3D and (UsageFlags & grlib::TextureUsageFlag_ColorTarget))
	{
		BarrierLayerCount = VK_REMAINING_ARRAY_LAYERS;
	}

	grlib::PipelineVk::BarrierColorRead(ImageVk, BarrierLayerCount, LevelCount);
}
