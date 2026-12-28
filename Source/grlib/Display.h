#pragma once

#include "grlib.h"

#include "ColorTarget.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

#if GRLIB_FIDELITYFX
#include <FidelityFX/framegeneration/include/vk/ffx_api_framegeneration_vk.hpp>
#endif

MM_NAMESPACE(grlib)

class Display : public mm::PtrSingleton<grlib::Display>
{
public:
	Display();
	virtual ~Display() override;
	void Initialize();
	void Finalize();
	void Begin();
	void End();
	void Swap();
	void UpdateSize();
#if GRLIB_FIDELITYFX
	void CreateFidelityFXSwapchain(const VkSwapchainCreateInfoKHR& InCreateInfo);
	void DestroyFidelityFXSwapchain();
#endif
	void SetHDREnable(bool bInEnable);
	void SetUnlimitedFrameRate(bool bInEnable);
	grlib::ColorTarget* GetMainRenderTarget();
	grlib::ColorTarget* GetHDROutputTarget();
	uint16 GetWidth() const;
	uint16 GetHeight() const;
	bool IsAcquired() const;
	bool IsHDREnable() const;
	bool IsFidelityFXSwapchain() const;
	float GetSDRWhiteLevel() const;
	float GetPeakLuminance() const;
	VkSwapchainKHR GetSwapchainVk() const;

private:
	grlib::ColorTarget MainRenderTarget;
	grlib::ColorTarget HDROutputTarget;
	VkSurfaceKHR SurfaceVk = nullptr;
	VkSwapchainKHR SwapchainVk = nullptr;
	VkFence SyncFenceVk = nullptr;
	VkSemaphore SubmitSemaphoreVk_Dbl[2] = { nullptr , nullptr };
	VkCommandBuffer SubmitCommandBuffersVk[2] = { nullptr, nullptr };
	VkCommandBuffer SubmitTailCommandBufferVk = nullptr;
	uint32 SwapchainImageIndex = 0;
	mm::InlineVector<VkImage, 8> SwapchainImagesVk;
	mm::InlineVector<VkImageView, 8> SwapchainImageViewsVk;
	mm::InlineVector<VkSemaphore, 8> SwapchainImageSemaphoresVk;
#if GRLIB_FIDELITYFX
	void* SwapchainContext = nullptr;
	ffx::QueryDescSwapchainReplacementFunctionsVK SwapchainFunctions;
	uint32 SwapchainFormatVk = 0;
#endif
	uint64 SDRWhiteLevelClock = 0;
	float SDRWhiteLevel = 0.0f;
	float PeakLuminance = 0.0f;
	void* MonitorHandle = nullptr;
	uint16 Width = 0;
	uint16 Height = 0;
	bool bAcquired = false;
	bool bSwapOnce = false;
	bool bSwapchainDirty = false;
	bool bHDRRequest = false;
	bool bHDREnable = false;
	bool bUnlimitedFrameRate = false;
};

MM_NAMESPACE_END()
