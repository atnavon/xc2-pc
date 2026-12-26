#include "DepthStencilTarget.h"

#include "Helpers.h"
#include "PipelineVk.h"

#include <Volk/volk.h>

grlib::DepthStencilTarget::~DepthStencilTarget()
{
	FinalizeDepthStencil();
}

void grlib::DepthStencilTarget::InitializeDepthStencil(uint16 InWidth, uint16 InHeight, grlib::Format InFormat, bool bInStencilView, grlib::TextureUsageFlags InUsageFlags)
{
	FinalizeDepthStencil();
	Initialize2D(InWidth, InHeight, 1, InFormat, InUsageFlags);

	bStencilView = bInStencilView;

	if (bInStencilView)
	{
		StencilViewTexture.InitializeStencilView(this);
	}
}

void grlib::DepthStencilTarget::FinalizeDepthStencil()
{
	StencilViewTexture.Finalize();

	bStencilView = false;

	Finalize();
}

void grlib::DepthStencilTarget::BindDepthStencilTarget() const
{
	MM_ASSERT(ImageViewVk);

	VkImageView DepthImageViewVk = nullptr;
	VkImageView StencilImageViewVk = nullptr;

	if (grlib::IsDepthFormat(Format))
	{
		DepthImageViewVk = ImageViewVk;
	}

	if (grlib::IsStencilFormat(Format))
	{
		StencilImageViewVk = ImageViewVk;
	}

	grlib::PipelineVk::SetDepthStencilTarget(DepthImageViewVk, StencilImageViewVk, Width, Height);
}

void grlib::DepthStencilTarget::ClearDepthStencil(float InDepth, uint8 InStencil)
{
	MM_ASSERT(UsageFlags & grlib::TextureUsageFlag_Clear);

	grlib::PipelineVk::ClearDepth(ImageVk, grlib::IsDepthFormat(Format), InDepth, grlib::IsStencilFormat(Format), InStencil);
}

void grlib::DepthStencilTarget::BarrierRead()
{
	MM_ASSERT(ImageVk);

	grlib::PipelineVk::BarrierDepthStencilRead(ImageVk, grlib::IsDepthFormat(Format), grlib::IsStencilFormat(Format));
}

grlib::Texture* grlib::DepthStencilTarget::GetStencilViewTexture()
{
	if (bStencilView)
	{
		return &StencilViewTexture;
	}
	else
	{
		return nullptr;
	}
}
