#include "Display.h"

#include "ColorTarget.h"
#include "Debug.h"
#include "Device.h"
#include "PipelineVk.h"
#include "State.h"

#include "mm/PlatformWindows.h"
#include "mm/Time.h"

#include <dxgi1_6.h>

#pragma comment(lib, "dxgi.lib")

#include <vulkan/vulkan_win32.h>
#include <Volk/volk.h>

#if GRLIB_STREAMLINE
#include <sl.h>
#include <sl_pcl.h>
#endif

static VkSurfaceFormatKHR SelectSurfaceFormatVk(VkSurfaceKHR InSurfaceVk, bool bInHDR)
{
	VkSurfaceFormatKHR Result = {};

	Result.format = VK_FORMAT_R8G8B8A8_UNORM;
	Result.colorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR;

	if (not bInHDR)
	{
		return Result;
	}

	VkSurfaceFormatKHR SurfaceFormatsVk[128];
	uint32 SurfaceFormatCount = mm::CountOf(SurfaceFormatsVk);

	vkGetPhysicalDeviceSurfaceFormatsKHR(grlib::PipelineVk::GetPhysicalDevice(), InSurfaceVk, &SurfaceFormatCount, SurfaceFormatsVk);

	for (uint32 i = 0; i < SurfaceFormatCount; ++i)
	{
		const VkSurfaceFormatKHR& SurfaceFormatVk = SurfaceFormatsVk[i];

		if (SurfaceFormatVk.colorSpace == VK_COLOR_SPACE_HDR10_ST2084_EXT
			and mm::OneOf(SurfaceFormatVk.format, VK_FORMAT_A2B10G10R10_UNORM_PACK32, VK_FORMAT_A2R10G10B10_UNORM_PACK32))
		{
			return SurfaceFormatVk;
		}
	}

	mm::Log::Warning("Display", "HDR10 output is not available, using SDR");

	return Result;
}

static VkPresentModeKHR SelectPresentModeVk(VkSurfaceKHR InSurfaceVk, bool bInUnlimitedFrameRate)
{
	struct PresentModeInfo
	{
		VkPresentModeKHR ModeVk;
		const char* Name;
		bool bUnlimitedFrameRate;
	};

	static constexpr PresentModeInfo PresentModeInfos[] =
	{
		{ VK_PRESENT_MODE_MAILBOX_KHR, "mailbox", true },
		{ VK_PRESENT_MODE_IMMEDIATE_KHR, "immediate", true },
		{ VK_PRESENT_MODE_FIFO_RELAXED_KHR, "FIFO relaxed", false },
		{ VK_PRESENT_MODE_FIFO_KHR, "FIFO", false },
	};

	VkPresentModeKHR PresentModesVk[16];
	uint32 PresentModeCount = mm::CountOf(PresentModesVk);

	vkGetPhysicalDeviceSurfacePresentModesKHR(grlib::PipelineVk::GetPhysicalDevice(), InSurfaceVk, &PresentModeCount, PresentModesVk);

	for (const PresentModeInfo& Info : PresentModeInfos)
	{
		if (Info.bUnlimitedFrameRate and not bInUnlimitedFrameRate)
		{
			continue;
		}

		for (uint32 i = 0; i < PresentModeCount; ++i)
		{
			if (PresentModesVk[i] == Info.ModeVk)
			{
				mm::Log::Info("Display", "Present mode: %s", Info.Name);

				return Info.ModeVk;
			}
		}
	}

	MM_UNREACHABLE();
}

static float QuerySDRWhiteLevel(::HMONITOR InMonitorHandle)
{
	constexpr float DefaultWhiteLevel = 200.0f;

	::MONITORINFOEXW MonitorInfo = {};

	MonitorInfo.cbSize = sizeof(MonitorInfo);

	if (not ::GetMonitorInfoW(InMonitorHandle, &MonitorInfo))
	{
		return DefaultWhiteLevel;
	}

	::DISPLAYCONFIG_PATH_INFO Paths[32];
	::DISPLAYCONFIG_MODE_INFO Modes[64];
	::UINT32 PathCount = mm::CountOf(Paths);
	::UINT32 ModeCount = mm::CountOf(Modes);

	if (::QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &PathCount, Paths, &ModeCount, Modes, nullptr) != ERROR_SUCCESS)
	{
		return DefaultWhiteLevel;
	}

	for (uint32 i = 0; i < PathCount; ++i)
	{
		const ::DISPLAYCONFIG_PATH_INFO& Path = Paths[i];
		::DISPLAYCONFIG_SOURCE_DEVICE_NAME SourceName = {};

		SourceName.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME;
		SourceName.header.size = sizeof(SourceName);
		SourceName.header.adapterId = Path.sourceInfo.adapterId;
		SourceName.header.id = Path.sourceInfo.id;

		if (::DisplayConfigGetDeviceInfo(&SourceName.header) != ERROR_SUCCESS or wcscmp(SourceName.viewGdiDeviceName, MonitorInfo.szDevice) != 0)
		{
			continue;
		}

		::DISPLAYCONFIG_SDR_WHITE_LEVEL WhiteLevel = {};

		WhiteLevel.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SDR_WHITE_LEVEL;
		WhiteLevel.header.size = sizeof(WhiteLevel);
		WhiteLevel.header.adapterId = Path.targetInfo.adapterId;
		WhiteLevel.header.id = Path.targetInfo.id;

		if (::DisplayConfigGetDeviceInfo(&WhiteLevel.header) == ERROR_SUCCESS and WhiteLevel.SDRWhiteLevel != 0)
		{
			return WhiteLevel.SDRWhiteLevel * 80.0f / 1000.0f;
		}
	}

	return DefaultWhiteLevel;
}

static float QueryPeakLuminance(::HMONITOR InMonitorHandle)
{
	float Result = 1000.0f;
	::IDXGIFactory1* Factory = nullptr;

	if (FAILED(::CreateDXGIFactory1(IID_PPV_ARGS(&Factory))))
	{
		return Result;
	}

	::IDXGIAdapter1* Adapter = nullptr;

	for (uint32 i = 0; SUCCEEDED(Factory->EnumAdapters1(i, &Adapter)); ++i)
	{
		::IDXGIOutput* Output = nullptr;

		for (uint32 j = 0; SUCCEEDED(Adapter->EnumOutputs(j, &Output)); ++j)
		{
			::IDXGIOutput6* Output6 = nullptr;

			if (SUCCEEDED(Output->QueryInterface(IID_PPV_ARGS(&Output6))))
			{
				::DXGI_OUTPUT_DESC1 OutputDesc = {};

				if (SUCCEEDED(Output6->GetDesc1(&OutputDesc)) and OutputDesc.Monitor == InMonitorHandle and OutputDesc.MaxLuminance > 0.0f)
				{
					Result = OutputDesc.MaxLuminance;
				}

				Output6->Release();
			}

			Output->Release();
		}

		Adapter->Release();
	}

	Factory->Release();

	return Result;
}

grlib::Display::Display()
{
}

grlib::Display::~Display()
{
	Finalize();
}

void grlib::Display::Initialize()
{
	VkFenceCreateInfo FenceCreateInfo = {};

	FenceCreateInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;

	vkCreateFence(grlib::PipelineVk::GetDevice(), &FenceCreateInfo, nullptr, &SyncFenceVk);

	VkSemaphoreCreateInfo SemaphoreCreateInfo = {};

	SemaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

	vkCreateSemaphore(grlib::PipelineVk::GetDevice(), &SemaphoreCreateInfo, nullptr, &SubmitSemaphoreVk_Dbl[0]);
	vkCreateSemaphore(grlib::PipelineVk::GetDevice(), &SemaphoreCreateInfo, nullptr, &SubmitSemaphoreVk_Dbl[1]);

	VkWin32SurfaceCreateInfoKHR Win32SurfaceCreateInfo = {};

	Win32SurfaceCreateInfo.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
	Win32SurfaceCreateInfo.hinstance = grlib::Device::Get().GetInstanceHandle();
	Win32SurfaceCreateInfo.hwnd = grlib::Device::Get().GetWindowHandle();

	vkCreateWin32SurfaceKHR(grlib::PipelineVk::GetInstance(), &Win32SurfaceCreateInfo, nullptr, &SurfaceVk);

	UpdateSize();
}

void grlib::Display::Finalize()
{
	MainRenderTarget.Finalize();
	HDROutputTarget.Finalize();

	for (uint32 i = 0; i < SwapchainImageViewsVk.GetSize(); ++i)
	{
		vkDestroyImageView(grlib::PipelineVk::GetDevice(), SwapchainImageViewsVk[i], nullptr);
	}

	for (uint32 i = 0; i < SwapchainImageSemaphoresVk.GetSize(); ++i)
	{
		vkDestroySemaphore(grlib::PipelineVk::GetDevice(), SwapchainImageSemaphoresVk[i], nullptr);
	}

	if (IsFidelityFXSwapchain())
	{
#if GRLIB_FIDELITYFX
		DestroyFidelityFXSwapchain();
#endif
	}
	else
	{
		vkDestroySwapchainKHR(grlib::PipelineVk::GetDevice(), SwapchainVk, nullptr);
	}

	vkDestroySurfaceKHR(grlib::PipelineVk::GetInstance(), SurfaceVk, nullptr);
	vkDestroySemaphore(grlib::PipelineVk::GetDevice(), SubmitSemaphoreVk_Dbl[0], nullptr);
	vkDestroySemaphore(grlib::PipelineVk::GetDevice(), SubmitSemaphoreVk_Dbl[1], nullptr);
	vkDestroyFence(grlib::PipelineVk::GetDevice(), SyncFenceVk, nullptr);
}

void grlib::Display::Begin()
{
	if (bSwapOnce and bAcquired)
	{
		if (grlib::Device::Get().IsStreamlineEnable())
		{
#if GRLIB_STREAMLINE
			slPCLSetMarker(sl::PCLMarker::ePresentStart, grlib::Device::Get().GetStreamlineFrameToken());
#endif
		}

		VkPresentInfoKHR PresentInfo = {};

		PresentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
		PresentInfo.waitSemaphoreCount = 1;
		PresentInfo.pWaitSemaphores = &SwapchainImageSemaphoresVk[SwapchainImageIndex];
		PresentInfo.swapchainCount = 1;
		PresentInfo.pSwapchains = &SwapchainVk;
		PresentInfo.pImageIndices = &SwapchainImageIndex;

		VkResult PresentResult = VK_SUCCESS;

		if (IsFidelityFXSwapchain())
		{
#if GRLIB_FIDELITYFX
			PresentResult = SwapchainFunctions.pOutQueuePresentKHR(grlib::PipelineVk::GetGraphicsQueue(), &PresentInfo);
#endif
		}
		else
		{
			PresentResult = vkQueuePresentKHR(grlib::PipelineVk::GetGraphicsQueue(), &PresentInfo);
		}

		if (PresentResult == VK_SUBOPTIMAL_KHR or PresentResult == VK_ERROR_OUT_OF_DATE_KHR)
		{
			bSwapchainDirty = true;
		}

		if (grlib::Device::Get().IsStreamlineEnable())
		{
#if GRLIB_STREAMLINE
			slPCLSetMarker(sl::PCLMarker::ePresentEnd, grlib::Device::Get().GetStreamlineFrameToken());
#endif
		}
	}

	UpdateSize();

	if (bHDREnable and (SDRWhiteLevelClock == 0 or mm::Time::GetElapsedSec(SDRWhiteLevelClock) >= 1.0))
	{
		::HMONITOR NewMonitorHandle = ::MonitorFromWindow(grlib::Device::Get().GetWindowHandle(), MONITOR_DEFAULTTONEAREST);

		if (SDRWhiteLevelClock == 0 or MonitorHandle != NewMonitorHandle)
		{
			PeakLuminance = QueryPeakLuminance(NewMonitorHandle);
			MonitorHandle = NewMonitorHandle;
		}

		SDRWhiteLevel = QuerySDRWhiteLevel(NewMonitorHandle);
		SDRWhiteLevelClock = mm::Time::GetNowTicks();
	}

	VkResult AcquireResult = VK_ERROR_UNKNOWN;

	if (SwapchainVk and Width > 0 and Height > 0)
	{
		if (IsFidelityFXSwapchain())
		{
#if GRLIB_FIDELITYFX
			AcquireResult = SwapchainFunctions.pOutAcquireNextImageKHR(
				grlib::PipelineVk::GetDevice(),
				SwapchainVk,
				UINT64_MAX,
				SubmitSemaphoreVk_Dbl[grlib::DblNow],
				nullptr,
				&SwapchainImageIndex);
#endif
		}
		else
		{
			AcquireResult = vkAcquireNextImageKHR(
				grlib::PipelineVk::GetDevice(),
				SwapchainVk,
				UINT64_MAX,
				SubmitSemaphoreVk_Dbl[grlib::DblNow],
				nullptr,
				&SwapchainImageIndex);
		}

		if (AcquireResult == VK_SUBOPTIMAL_KHR or AcquireResult == VK_ERROR_OUT_OF_DATE_KHR)
		{
			bSwapchainDirty = true;
		}
	}
	else
	{
		AcquireResult = VK_ERROR_OUT_OF_DATE_KHR;
	}

	if (AcquireResult == VK_SUCCESS or AcquireResult == VK_SUBOPTIMAL_KHR)
	{
		bAcquired = true;
	}
	else
	{
		bAcquired = false;
	}
}

void grlib::Display::End()
{
	grlib::State::ClearTargets();
	grlib::PipelineVk::EndRendering();

	if (bAcquired)
	{
		grlib::Debug::PushGroup("Blit");

		VkImageMemoryBarrier2 AcquireImageMemoryBarrierInfo = {};

		AcquireImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
		AcquireImageMemoryBarrierInfo.newLayout = VK_IMAGE_LAYOUT_GENERAL;
		AcquireImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
		AcquireImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_NONE;
		AcquireImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_BLIT_BIT;
		AcquireImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
		AcquireImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		AcquireImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		AcquireImageMemoryBarrierInfo.image = SwapchainImagesVk[SwapchainImageIndex];
		AcquireImageMemoryBarrierInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		AcquireImageMemoryBarrierInfo.subresourceRange.baseMipLevel = 0;
		AcquireImageMemoryBarrierInfo.subresourceRange.levelCount = 1;
		AcquireImageMemoryBarrierInfo.subresourceRange.baseArrayLayer = 0;
		AcquireImageMemoryBarrierInfo.subresourceRange.layerCount = 1;

		VkDependencyInfo AcquireDependencyInfo = {};

		AcquireDependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		AcquireDependencyInfo.imageMemoryBarrierCount = 1;
		AcquireDependencyInfo.pImageMemoryBarriers = &AcquireImageMemoryBarrierInfo;

		vkCmdPipelineBarrier2(grlib::PipelineVk::GetTailCommandBuffer(), &AcquireDependencyInfo);

		const grlib::ColorTarget& PresentTarget = bHDREnable ? HDROutputTarget : MainRenderTarget;

		grlib::PipelineVk::Blit(grlib::PipelineVk::GetTailCommandBuffer(), PresentTarget.GetImageVk(), Width, Height, SwapchainImagesVk[SwapchainImageIndex], Width, Height);

		VkImageMemoryBarrier2 ImageMemoryBarrierInfo = {};

		ImageMemoryBarrierInfo.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
		ImageMemoryBarrierInfo.oldLayout = VK_IMAGE_LAYOUT_GENERAL;

		if (IsFidelityFXSwapchain())
		{
			ImageMemoryBarrierInfo.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
		}
		else
		{
			ImageMemoryBarrierInfo.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
		}

		ImageMemoryBarrierInfo.srcStageMask = VK_PIPELINE_STAGE_2_BLIT_BIT;
		ImageMemoryBarrierInfo.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
		ImageMemoryBarrierInfo.dstStageMask = VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT;
		ImageMemoryBarrierInfo.dstAccessMask = VK_ACCESS_2_NONE;
		ImageMemoryBarrierInfo.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		ImageMemoryBarrierInfo.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
		ImageMemoryBarrierInfo.image = SwapchainImagesVk[SwapchainImageIndex];
		ImageMemoryBarrierInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
		ImageMemoryBarrierInfo.subresourceRange.baseMipLevel = 0;
		ImageMemoryBarrierInfo.subresourceRange.levelCount = 1;
		ImageMemoryBarrierInfo.subresourceRange.baseArrayLayer = 0;
		ImageMemoryBarrierInfo.subresourceRange.layerCount = 1;

		VkDependencyInfo DependencyInfo = {};

		DependencyInfo.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
		DependencyInfo.imageMemoryBarrierCount = 1;
		DependencyInfo.pImageMemoryBarriers = &ImageMemoryBarrierInfo;

		vkCmdPipelineBarrier2(grlib::PipelineVk::GetTailCommandBuffer(), &DependencyInfo);

		grlib::Debug::PopGroup();
	}

	SubmitCommandBuffersVk[0] = grlib::PipelineVk::GetTransferCommandBuffer();
	SubmitCommandBuffersVk[1] = grlib::PipelineVk::GetRenderCommandBuffer();
	SubmitTailCommandBufferVk = grlib::PipelineVk::GetTailCommandBuffer();
}

void grlib::Display::Swap()
{
	if (bSwapOnce)
	{
		vkWaitForFences(grlib::PipelineVk::GetDevice(), 1, &SyncFenceVk, VK_TRUE, UINT64_MAX);
		vkResetFences(grlib::PipelineVk::GetDevice(), 1, &SyncFenceVk);

		grlib::PipelineVk::FlushDelayedFree(grlib::TriNext);
	}

	VkPipelineStageFlags WaitStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT;
	VkSubmitInfo SubmitInfos[2] = {};

	SubmitInfos[0].sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	SubmitInfos[0].commandBufferCount = mm::CountOf(SubmitCommandBuffersVk);
	SubmitInfos[0].pCommandBuffers = SubmitCommandBuffersVk;
	SubmitInfos[1].sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	SubmitInfos[1].commandBufferCount = 1;
	SubmitInfos[1].pCommandBuffers = &SubmitTailCommandBufferVk;

	if (bAcquired)
	{
		SubmitInfos[1].waitSemaphoreCount = 1;
		SubmitInfos[1].pWaitSemaphores = &SubmitSemaphoreVk_Dbl[grlib::DblNow];
		SubmitInfos[1].pWaitDstStageMask = &WaitStageMask;
		SubmitInfos[1].signalSemaphoreCount = 1;
		SubmitInfos[1].pSignalSemaphores = &SwapchainImageSemaphoresVk[SwapchainImageIndex];
	}

	vkQueueSubmit(grlib::PipelineVk::GetGraphicsQueue(), mm::CountOf(SubmitInfos), SubmitInfos, SyncFenceVk);

	bSwapOnce = true;
}

void grlib::Display::UpdateSize()
{
	uint16 WindowWidth;
	uint16 WindowHeight;

	VkSurfaceCapabilitiesKHR SurfaceCapabilities = {};

	vkGetPhysicalDeviceSurfaceCapabilitiesKHR(grlib::PipelineVk::GetPhysicalDevice(), SurfaceVk, &SurfaceCapabilities);

	WindowWidth = SurfaceCapabilities.currentExtent.width;
	WindowHeight = SurfaceCapabilities.currentExtent.height;

	if (Width == WindowWidth and Height == WindowHeight and not bSwapchainDirty)
	{
		return;
	}

	Width = WindowWidth;
	Height = WindowHeight;
	bSwapchainDirty = false;
	SDRWhiteLevelClock = 0;

#if GRLIB_FIDELITYFX
	if (IsFidelityFXSwapchain())
	{
		ffx::DispatchDescFrameGenerationSwapChainWaitForPresentsVK WaitDesc = {};

		ffx::Dispatch(SwapchainContext, WaitDesc);
	}
#endif

	vkDeviceWaitIdle(grlib::PipelineVk::GetDevice());

	for (uint32 i = 0; i < SwapchainImageViewsVk.GetSize(); ++i)
	{
		vkDestroyImageView(grlib::PipelineVk::GetDevice(), SwapchainImageViewsVk[i], nullptr);
		vkDestroySemaphore(grlib::PipelineVk::GetDevice(), SwapchainImageSemaphoresVk[i], nullptr);
	}

	if (Width > 0 and Height > 0)
	{
		VkSurfaceFormatKHR SurfaceFormatVk = SelectSurfaceFormatVk(SurfaceVk, bHDRRequest);

		bHDREnable = SurfaceFormatVk.colorSpace == VK_COLOR_SPACE_HDR10_ST2084_EXT;

		VkSwapchainCreateInfoKHR SwapchainCreateInfo = {};

		SwapchainCreateInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
		SwapchainCreateInfo.flags = 0;
		SwapchainCreateInfo.surface = SurfaceVk;
		SwapchainCreateInfo.minImageCount = 3;
		SwapchainCreateInfo.imageFormat = SurfaceFormatVk.format;
		SwapchainCreateInfo.imageColorSpace = SurfaceFormatVk.colorSpace;
		SwapchainCreateInfo.imageExtent.width = Width;
		SwapchainCreateInfo.imageExtent.height = Height;
		SwapchainCreateInfo.imageArrayLayers = 1;
		SwapchainCreateInfo.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
		SwapchainCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		SwapchainCreateInfo.preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;
		SwapchainCreateInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
		SwapchainCreateInfo.presentMode = SelectPresentModeVk(SurfaceVk, bUnlimitedFrameRate);
		SwapchainCreateInfo.clipped = VK_TRUE;

#if GRLIB_FIDELITYFX
		CreateFidelityFXSwapchain(SwapchainCreateInfo);
#endif

		VkSwapchainKHR OldSwapchainVk = nullptr;

		if (not IsFidelityFXSwapchain())
		{
			OldSwapchainVk = SwapchainVk;

			SwapchainCreateInfo.oldSwapchain = OldSwapchainVk;

			vkCreateSwapchainKHR(grlib::PipelineVk::GetDevice(), &SwapchainCreateInfo, nullptr, &SwapchainVk);
		}

		uint32_t SwapchainImageCount = 0;

		if (IsFidelityFXSwapchain())
		{
#if GRLIB_FIDELITYFX
			SwapchainFunctions.pOutGetSwapchainImagesKHR(grlib::PipelineVk::GetDevice(), SwapchainVk, &SwapchainImageCount, nullptr);
#endif
		}
		else
		{
			vkGetSwapchainImagesKHR(grlib::PipelineVk::GetDevice(), SwapchainVk, &SwapchainImageCount, nullptr);
		}

		SwapchainImageCount = mm::Math::Min(SwapchainImageCount, SwapchainImagesVk.GetCapacity());

		SwapchainImagesVk.Resize(SwapchainImageCount);
		SwapchainImageViewsVk.Resize(SwapchainImageCount);
		SwapchainImageSemaphoresVk.Resize(SwapchainImageCount);

		if (IsFidelityFXSwapchain())
		{
#if GRLIB_FIDELITYFX
			SwapchainFunctions.pOutGetSwapchainImagesKHR(grlib::PipelineVk::GetDevice(), SwapchainVk, &SwapchainImageCount, SwapchainImagesVk.GetData());
#endif
		}
		else
		{
			vkGetSwapchainImagesKHR(grlib::PipelineVk::GetDevice(), SwapchainVk, &SwapchainImageCount, SwapchainImagesVk.GetData());
		}

		for (uint32_t i = 0; i < SwapchainImageCount; ++i)
		{
			VkImageViewCreateInfo ImageViewCreateInfo = {};

			ImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
			ImageViewCreateInfo.image = SwapchainImagesVk[i];
			ImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
			ImageViewCreateInfo.format = SurfaceFormatVk.format;
			ImageViewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
			ImageViewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
			ImageViewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
			ImageViewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
			ImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			ImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
			ImageViewCreateInfo.subresourceRange.levelCount = 1;
			ImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
			ImageViewCreateInfo.subresourceRange.layerCount = 1;

			vkCreateImageView(grlib::PipelineVk::GetDevice(), &ImageViewCreateInfo, nullptr, &SwapchainImageViewsVk[i]);

			VkSemaphoreCreateInfo SemaphoreCreateInfo = {};

			SemaphoreCreateInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

			vkCreateSemaphore(grlib::PipelineVk::GetDevice(), &SemaphoreCreateInfo, nullptr, &SwapchainImageSemaphoresVk[i]);
		}

		if (OldSwapchainVk)
		{
			vkDestroySwapchainKHR(grlib::PipelineVk::GetDevice(), OldSwapchainVk, nullptr);
		}

		MainRenderTarget.InitializeColorTarget(Width, Height, bHDREnable ? grlib::Format_RGBA16F : grlib::Format_RGBA8, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Clear | grlib::TextureUsageFlag_Copy);
		MainRenderTarget.SetDebugName("Main");

		if (bHDREnable)
		{
			HDROutputTarget.InitializeColorTarget(Width, Height, grlib::Format_RGB10A2, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Copy);
			HDROutputTarget.SetDebugName("HDR output");
		}
		else
		{
			HDROutputTarget.Finalize();
		}
	}
	else
	{
		SwapchainImagesVk.Clear();
		SwapchainImageViewsVk.Clear();
		SwapchainImageSemaphoresVk.Clear();

		if (SwapchainVk and not IsFidelityFXSwapchain())
		{
			vkDestroySwapchainKHR(grlib::PipelineVk::GetDevice(), SwapchainVk, nullptr);

			SwapchainVk = nullptr;
		}
	}
}

#if GRLIB_FIDELITYFX
void grlib::Display::CreateFidelityFXSwapchain(const VkSwapchainCreateInfoKHR& InCreateInfo)
{
	if (IsFidelityFXSwapchain() and SwapchainFormatVk != InCreateInfo.imageFormat)
	{
		DestroyFidelityFXSwapchain();
	}

	if (IsFidelityFXSwapchain())
	{
		SwapchainFunctions.pOutCreateSwapchainFFXAPI(grlib::PipelineVk::GetDevice(), &InCreateInfo, nullptr, &SwapchainVk, SwapchainVk);

		return;
	}

	if (SwapchainVk or not grlib::Device::Get().GetPresentQueueVk())
	{
		return;
	}

	ffx::CreateContextDescFrameGenerationSwapChainVK CreateDesc = {};

	CreateDesc.physicalDevice = grlib::PipelineVk::GetPhysicalDevice();
	CreateDesc.device = grlib::PipelineVk::GetDevice();
	CreateDesc.createInfo = InCreateInfo;
	CreateDesc.gameQueue.queue = grlib::PipelineVk::GetGraphicsQueue();
	CreateDesc.gameQueue.familyIndex = grlib::PipelineVk::GetGraphicsQueueFamilyIndex();
	CreateDesc.presentQueue.queue = grlib::Device::Get().GetPresentQueueVk();
	CreateDesc.presentQueue.familyIndex = grlib::Device::Get().GetPresentQueueFamilyIndex();
	CreateDesc.imageAcquireQueue.queue = grlib::Device::Get().GetImageAcquireQueueVk();
	CreateDesc.imageAcquireQueue.familyIndex = grlib::Device::Get().GetImageAcquireQueueFamilyIndex();
	CreateDesc.swapchain = &SwapchainVk;

	ffx::CreateContextDescFrameGenerationSwapChainVersionVK VersionDesc = {};

	VersionDesc.version = FFX_FRAMEGENERATION_SWAPCHAIN_VK_VERSION;

	ffx::ReturnCode Result = ffx::CreateContext(SwapchainContext, nullptr, CreateDesc, VersionDesc);

	if (Result != ffx::ReturnCode::Ok)
	{
		mm::Log::Error("FFX", "Failed to create the swapchain (%d)", (int32)Result);

		SwapchainContext = nullptr;
		SwapchainVk = nullptr;

		return;
	}

	ffx::Query(SwapchainContext, SwapchainFunctions);

	SwapchainFormatVk = InCreateInfo.imageFormat;
}

void grlib::Display::DestroyFidelityFXSwapchain()
{
	ffx::DispatchDescFrameGenerationSwapChainWaitForPresentsVK WaitDesc = {};

	ffx::Dispatch(SwapchainContext, WaitDesc);
	ffx::DestroyContext(SwapchainContext);

	SwapchainFunctions.pOutDestroySwapchainFFXAPI(grlib::PipelineVk::GetDevice(), SwapchainVk, nullptr, SwapchainVk);

	SwapchainContext = nullptr;
	SwapchainVk = nullptr;
}
#endif

void grlib::Display::SetHDREnable(bool bInEnable)
{
	if (bHDRRequest == bInEnable)
	{
		return;
	}

	bHDRRequest = bInEnable;
	bSwapchainDirty = true;
}

void grlib::Display::SetUnlimitedFrameRate(bool bInEnable)
{
	if (bUnlimitedFrameRate == bInEnable)
	{
		return;
	}

	bUnlimitedFrameRate = bInEnable;
	bSwapchainDirty = true;
}

grlib::ColorTarget* grlib::Display::GetMainRenderTarget()
{
	return &MainRenderTarget;
}

grlib::ColorTarget* grlib::Display::GetHDROutputTarget()
{
	return &HDROutputTarget;
}

uint16 grlib::Display::GetWidth() const
{
	return MainRenderTarget.GetWidth();
}

uint16 grlib::Display::GetHeight() const
{
	return MainRenderTarget.GetHeight();
}

bool grlib::Display::IsAcquired() const
{
	return bAcquired;
}

bool grlib::Display::IsHDREnable() const
{
	return bHDREnable;
}

bool grlib::Display::IsFidelityFXSwapchain() const
{
#if GRLIB_FIDELITYFX
	return SwapchainContext != nullptr;
#else
	return false;
#endif
}

float grlib::Display::GetSDRWhiteLevel() const
{
	return SDRWhiteLevel;
}

float grlib::Display::GetPeakLuminance() const
{
	return PeakLuminance;
}

VkSwapchainKHR grlib::Display::GetSwapchainVk() const
{
	return SwapchainVk;
}
