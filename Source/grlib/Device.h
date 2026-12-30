#pragma once

#include "grlib.h"

#include "Common.h"

#include "mm/InlineVector.h"
#include "mm/PtrSingleton.h"

#if GRLIB_STREAMLINE
#include <sl_core_types.h>
#endif

MM_NAMESPACE(grlib)

struct DeviceParams
{
	mm::MemHandle MemHandle;
	::HINSTANCE InstanceHandle = nullptr;
	::HWND WindowHandle = nullptr;
	const grlib::ShaderCompilerParams* ShaderCompiler = nullptr;
	const char* ApplicationName = nullptr;
	bool bStreamline = false;
	bool bFidelityFX = false;
	grlib::FrameGenerationMethod FrameGenerationMethod = grlib::FrameGenerationMethod_None;
};

using ScreenshotCallback = void (*)(const void*, uint32, uint32);

struct ScreenshotInfo
{
	grlib::ScreenshotCallback Callback = nullptr;
	grlib::TextureReadBuffer* ReadBuffer = nullptr;
	uint16 Width = 0;
	uint16 Height = 0;
};

class Device : public mm::PtrSingleton<grlib::Device>
{
public:
	static void Create(mm::MemHandle InMemHandle);

	virtual ~Device() override;
	void Initialize(const grlib::DeviceParams& InParams);
	void Finalize();
	void Begin();
	void End();
	void Swap();
	void TakeScreenshot(grlib::ScreenshotCallback InCallback);
	::HINSTANCE GetInstanceHandle();
	::HWND GetWindowHandle();
#if GRLIB_STREAMLINE
	const sl::FrameToken& GetStreamlineFrameToken() const;
#endif
#if GRLIB_FIDELITYFX
	VkQueue GetPresentQueueVk() const;
	VkQueue GetImageAcquireQueueVk() const;
	uint32 GetPresentQueueFamilyIndex() const;
	uint32 GetImageAcquireQueueFamilyIndex() const;
#endif
	grlib::FrameGenerationMethod GetFrameGenerationMethod() const;
	bool IsSupportFrameGeneration(grlib::FrameGenerationMethod InMethod) const;

	MM_FORCEINLINE bool IsStreamlineEnable() const
	{
		return bStreamlineEnable;
	}

	MM_FORCEINLINE bool IsFidelityFXEnable() const
	{
		return bFidelityFXEnable;
	}

private:
	mm::MemHandle MemHandle;
	grlib::SystemContext* SystemContext = nullptr;
	grlib::Display* Display = nullptr;
	grlib::ShaderCompiler* ShaderCompiler = nullptr;
	::HINSTANCE InstanceHandle = nullptr;
	::HWND WindowHandle = nullptr;
	VkInstance InstanceVk = nullptr;
	VkDebugUtilsMessengerEXT DebugMessengerVk = nullptr;
	VkPhysicalDevice PhysicalDeviceVk = nullptr;
	VkDevice DeviceVk = nullptr;
	VmaAllocator AllocatorVk = nullptr;
	uint32 GraphicsQueueFamilyIndex = NO_INDEX;
	VkQueue GraphicsQueueVk = nullptr;
#if GRLIB_STREAMLINE
	sl::FrameToken* FrameTokenSl = nullptr;
#endif
#if GRLIB_FIDELITYFX
	VkQueue PresentQueueVk = nullptr;
	VkQueue ImageAcquireQueueVk = nullptr;
	uint32 PresentQueueFamilyIndex = NO_INDEX;
	uint32 ImageAcquireQueueFamilyIndex = NO_INDEX;
#endif
	bool bStreamlineEnable = false;
	bool bFidelityFXEnable = false;
	bool bSupportFrameGenerationDLSS = false;
	bool bSupportFrameGenerationFSR = false;
	grlib::FrameGenerationMethod FrameGenerationMethod = grlib::FrameGenerationMethod_None;
	grlib::ScreenshotInfo PendingScreenshots_Dbl[2];
};

MM_NAMESPACE_END()
