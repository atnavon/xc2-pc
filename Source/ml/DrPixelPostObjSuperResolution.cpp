#include "DrPixelPostObjSuperResolution.h"

#include "DrAPCache.h"
#include "DrCalcManager.h"
#include "DrCalcViewManager.h"
#include "DrManager.h"
#include "DrPixelManager.h"
#include "DrPostParams.h"
#include "DrShdDataManager.h"
#include "DrShdDataShader.h"
#include "DrShdManager.h"
#include "WorkCpu.h"

#include "grlib/ColorTarget.h"
#include "grlib/Device.h"
#include "grlib/Display.h"
#include "grlib/Helpers.h"
#include "grlib/PipelineVk.h"
#include "grlib/ShaderProgram.h"
#include "grlib/State.h"
#include "grlib/UniformUtility.h"

#include "mm/PlatformWindows.h"

#if GRLIB_STREAMLINE
#include <sl.h>
#include <sl_dlss.h>
#include <sl_dlss_g.h>

static const sl::float4x4& MatrixSl(const mm::Mat44& InMatrix)
{
	return *(sl::float4x4*)&InMatrix;
}

static const sl::float3& VectorSl(const mm::Vec3& InVector)
{
	return *(sl::float3*)&InVector;
}

static const sl::float2& VectorSl(const mm::Vec2& InVector)
{
	return *(sl::float2*)&InVector;
}

static sl::DLSSMode DLSSModeSl(uint32 InMode)
{
	switch (InMode)
	{
		case 1:
			return sl::DLSSMode::eUltraPerformance;
		case 2:
			return sl::DLSSMode::eMaxPerformance;
		case 3:
			return sl::DLSSMode::eBalanced;
		case 4:
			return sl::DLSSMode::eMaxQuality;
		case 5:
			return sl::DLSSMode::eDLAA;
	}

	return sl::DLSSMode::eOff;
}

static void TagResourceSL(grlib::Texture* InTexture, uint32 InType, uint8 InViewIndex)
{
	sl::Resource ResourceSl;

	ResourceSl.type = sl::ResourceType::eTex2d;
	ResourceSl.native = InTexture->GetImageVk();
	ResourceSl.view = InTexture->GetImageViewVk();
	ResourceSl.state = VK_IMAGE_LAYOUT_GENERAL;
	ResourceSl.width = InTexture->GetWidth();
	ResourceSl.height = InTexture->GetHeight();
	ResourceSl.nativeFormat = grlib::GetFormatVk(InTexture->GetFormat());
	ResourceSl.mipLevels = InTexture->GetLevelCount();
	ResourceSl.arrayLayers = InTexture->GetLayerCount();
	ResourceSl.flags = 0;
	ResourceSl.usage = grlib::GetImageUsageVk(InTexture->GetUsageFlags());

	sl::ResourceTag ResourceTagSl;

	ResourceTagSl.resource = &ResourceSl;
	ResourceTagSl.type = InType;
	ResourceTagSl.lifecycle = sl::eValidUntilPresent;

	slSetTagForFrame(grlib::Device::Get().GetStreamlineFrameToken(), sl::ViewportHandle(InViewIndex), &ResourceTagSl, 1, grlib::PipelineVk::GetRenderCommandBuffer());
}
#endif

#if GRLIB_FIDELITYFX
#include <FidelityFX/api/include/vk/ffx_api_vk.hpp>
#include <FidelityFX/framegeneration/include/ffx_framegeneration.hpp>
#include <FidelityFX/upscalers/include/ffx_upscale.hpp>

static FfxApiFloatCoords2D VectorFFX(const mm::Vec2& InVector)
{
	return *(FfxApiFloatCoords2D*)&InVector;
}

static void VectorFFX(float(&OutVector)[3], const mm::Vec3& InVector)
{
	OutVector[0] = InVector.X;
	OutVector[1] = InVector.Y;
	OutVector[2] = InVector.Z;
}

static FfxApiUpscaleQualityMode UpscaleQualityFFX(uint32 InMode)
{
	switch (InMode)
	{
		case 1:
			return FFX_UPSCALE_QUALITY_MODE_ULTRA_PERFORMANCE;
		case 2:
			return FFX_UPSCALE_QUALITY_MODE_PERFORMANCE;
		case 3:
			return FFX_UPSCALE_QUALITY_MODE_BALANCED;
		case 4:
			return FFX_UPSCALE_QUALITY_MODE_QUALITY;
		case 5:
			return FFX_UPSCALE_QUALITY_MODE_NATIVEAA;
	}

	return (FfxApiUpscaleQualityMode)-1;
}

static ffx::CreateBackendVKDesc BackendDescFFX()
{
	ffx::CreateBackendVKDesc BackendDesc = {};

	BackendDesc.deviceContext.vkDevice = grlib::PipelineVk::GetDevice();
	BackendDesc.deviceContext.vkPhysicalDevice = grlib::PipelineVk::GetPhysicalDevice();

	if (grlib::PipelineVk::VendorId == grlib::VENDOR_ID_NVIDIA)
	{
		BackendDesc.deviceContext.vkDeviceProcAddr = [](VkDevice InDevice, const char* InName)
		{
			if (mm::String::Equals(InName, "vkGetBufferMemoryRequirements2KHR"))
			{
				InName = "vkGetBufferMemoryRequirements2";
			}

			return vkGetDeviceProcAddr(InDevice, InName);
		};
	}
	else
	{
		BackendDesc.deviceContext.vkDeviceProcAddr = vkGetDeviceProcAddr;
	}

	return BackendDesc;
}

static FfxApiResource ResourceFFX(grlib::Texture* InTexture)
{
	VkImageCreateInfo ImageCreateInfo = {};

	ImageCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	ImageCreateInfo.imageType = VK_IMAGE_TYPE_2D;
	ImageCreateInfo.format = grlib::GetFormatVk(InTexture->GetFormat());
	ImageCreateInfo.extent.width = InTexture->GetWidth();
	ImageCreateInfo.extent.height = InTexture->GetHeight();
	ImageCreateInfo.extent.depth = InTexture->GetDepth();
	ImageCreateInfo.mipLevels = InTexture->GetLevelCount();
	ImageCreateInfo.arrayLayers = InTexture->GetLayerCount();
	ImageCreateInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	ImageCreateInfo.usage = grlib::GetImageUsageVk(InTexture->GetUsageFlags());

	FfxApiResource Resource = {};

	Resource.resource = InTexture->GetImageVk();
	Resource.description = ffxApiGetImageResourceDescriptionVK(InTexture->GetImageVk(), ImageCreateInfo, 0);
	Resource.state = FFX_API_RESOURCE_STATE_COMMON;

	return Resource;
}

static void LogVersionFFX(ffxContext& InContext, const char* InName)
{
	ffxQueryGetProviderVersion VersionDesc = {};

	VersionDesc.header.type = FFX_API_QUERY_DESC_TYPE_GET_PROVIDER_VERSION;

	if (ffxQuery(&InContext, &VersionDesc.header) == FFX_API_RETURN_OK and VersionDesc.versionName)
	{
		mm::Log::Info("FFX", "%s %s", InName, VersionDesc.versionName);
	}
}

static void DebugCallbackFFX(uint32 Type, const wchar_t* Message)
{
	if (Type == FFX_API_MESSAGE_TYPE_ERROR)
	{
		mm::Log::Error("FFX", "%S", Message);
	}
	else if (Type == FFX_API_MESSAGE_TYPE_WARNING)
	{
		mm::Log::Warning("FFX", "%S", Message);
	}

	if (Type == FFX_API_MESSAGE_TYPE_ERROR)
	{
		if (::IsDebuggerPresent())
		{
			::DebugBreak();
		}
	}
}
#endif

#ifdef SWITCH2_EDITION
static constexpr float MOTION_VECTOR_SCALE = 0.5f;
#else
static constexpr float MOTION_VECTOR_SCALE = 1.0f;
#endif

ml::DrPixelPostObjSuperResolution::DrPixelPostObjSuperResolution(ml::DrManager* InDrawManager, ml::DrPixelManager* InPixelManager, ml::DrPixelPostManager* InPixelPostManager)
	: ml::DrPixelPostObj(InDrawManager, InPixelManager, InPixelPostManager)
{
#if GRLIB_STREAMLINE
	if (grlib::Device::Get().IsStreamlineEnable())
	{
		sl::AdapterInfo AdapterInfoSl;

		AdapterInfoSl.vkPhysicalDevice = grlib::PipelineVk::GetPhysicalDevice();

		bSupportUpscaleDLSS = slIsFeatureSupported(sl::kFeatureDLSS, AdapterInfoSl) == sl::Result::eOk;
	}
#endif

#if GRLIB_FIDELITYFX
	if (grlib::Device::Get().IsFidelityFXEnable())
	{
		bSupportUpscaleFSR = true;
	}
#endif

	FrameGenerationMethod = grlib::Device::Get().GetFrameGenerationMethod();

	if (not IsSupportUpscale() and FrameGenerationMethod == grlib::FrameGenerationMethod_None)
	{
		return;
	}

#ifndef SWITCH2_EDITION
	MotionVectorsTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
#endif

	ResolveTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	HudlessTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
	HudlessSceneTarget = mm::New<grlib::ColorTarget>(MM_TAG_ALLOC(InDrawManager->GetSysMem()));
}

ml::DrPixelPostObjSuperResolution::~DrPixelPostObjSuperResolution()
{
	ReleaseFrameGeneration();
	ReleaseUpscale();

#ifndef SWITCH2_EDITION
	mm::Delete(DrawManager->GetSysMem(), MotionVectorsTarget);
#endif

	mm::Delete(DrawManager->GetSysMem(), ResolveTarget);
	mm::Delete(DrawManager->GetSysMem(), HudlessTarget);
	mm::Delete(DrawManager->GetSysMem(), HudlessSceneTarget);
}

void ml::DrPixelPostObjSuperResolution::InitializeTargets(ml::DrViewResizeState InState)
{
	if (not IsSupportUpscale() and FrameGenerationMethod == grlib::FrameGenerationMethod_None)
	{
		return;
	}

	const ml::DrRenderView& RenderView = DrawManager->GetView();

	if (InState != ml::DrViewResizeState_Odd)
	{
#ifndef SWITCH2_EDITION
		MotionVectorsTarget->InitializeColorTarget(RenderView.RenderWidth, RenderView.RenderHeight, grlib::Format_RG16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture);
		MotionVectorsTarget->SetDebugName("Upscale motion vectors");
#endif

		ResolveTarget->InitializeColorTarget(RenderView.OutputWidth, RenderView.OutputHeight, grlib::Format_R11G11B10F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Transfer);
		ResolveTarget->SetDebugName("Upscale resolve");

		ReleaseFrameGeneration();
		ReleaseUpscale();

		ResizeFrameCounter = 1;
	}
}

void ml::DrPixelPostObjSuperResolution::ReleaseUpscale()
{
#if GRLIB_STREAMLINE
	if (UpscaleMethod == ml::DrUpscaleMethod_DLSS)
	{
		sl::ViewportHandle ViewportHandle(ViewIndex);
		sl::DLSSOptions DLSSOptionsSl;

		DLSSOptionsSl.mode = sl::DLSSMode::eOff;

		vkDeviceWaitIdle(grlib::PipelineVk::GetDevice());

		slDLSSSetOptions(ViewportHandle, DLSSOptionsSl);
		slFreeResources(sl::kFeatureDLSS, ViewportHandle);
	}
#endif

#if GRLIB_FIDELITYFX
	if (UpscaleContext)
	{
		vkDeviceWaitIdle(grlib::PipelineVk::GetDevice());

		ffx::DestroyContext(UpscaleContext);

		UpscaleContext = nullptr;
	}
#endif

	UpscaleMethod = ml::DrUpscaleMethod_TAA;
	UpscaleQuality = 0;
}

void ml::DrPixelPostObjSuperResolution::ReleaseFrameGeneration()
{
#if GRLIB_STREAMLINE
	if (bFrameGeneration and FrameGenerationMethod == grlib::FrameGenerationMethod_DLSS)
	{
		sl::DLSSGOptions DLSSGOptionsSl;

		DLSSGOptionsSl.mode = sl::DLSSGMode::eOff;

		slDLSSGSetOptions(sl::ViewportHandle(ViewIndex), DLSSGOptionsSl);
	}
#endif

#if GRLIB_FIDELITYFX
	if (FrameGenerationContext)
	{
		ffx::ConfigureDescFrameGeneration ConfigureDesc = {};

		ConfigureDesc.swapChain = grlib::Display::Get().GetSwapchainVk();
		ConfigureDesc.frameGenerationCallback = nullptr;
		ConfigureDesc.frameGenerationEnabled = false;

		ffx::Configure(FrameGenerationContext, ConfigureDesc);

		vkDeviceWaitIdle(grlib::PipelineVk::GetDevice());

		ffx::DestroyContext(FrameGenerationContext);

		FrameGenerationContext = nullptr;
	}
#endif

	bFrameGeneration = false;
}

void ml::DrPixelPostObjSuperResolution::Update()
{
	if (not IsSupportUpscale() and FrameGenerationMethod == grlib::FrameGenerationMethod_None)
	{
		return;
	}

	if (ResizeFrameCounter > 0)
	{
		ResizeFrameCounter--;

		return;
	}

	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();
	const ml::DrRenderView& View = DrawManager->GetView();
	uint8 NewUpscaleQuality = GetUpscaleQuality();
	ml::DrUpscaleMethod NewUpscaleMethod = ml::DrUpscaleMethod_TAA;

	if (NewUpscaleQuality != 0)
	{
		NewUpscaleMethod = GetValidUpscaleMethod(PostParams.TMAAUpscaleMethod);
	}

	if (UpscaleMethod != NewUpscaleMethod
		or UpscaleQuality != NewUpscaleQuality
		or UpscaleOutputWidth != ResolveTarget->GetWidth()
		or UpscaleOutputHeight != ResolveTarget->GetHeight()
		or UpscaleRenderWidth != GetMotionVectorsTarget()->GetWidth()
		or UpscaleRenderHeight != GetMotionVectorsTarget()->GetHeight())
	{
		ReleaseFrameGeneration();
		ReleaseUpscale();

		UpscaleMethod = NewUpscaleMethod;
		UpscaleQuality = NewUpscaleQuality;
		UpscaleOutputWidth = ResolveTarget->GetWidth();
		UpscaleOutputHeight = ResolveTarget->GetHeight();
		UpscaleRenderWidth = GetMotionVectorsTarget()->GetWidth();
		UpscaleRenderHeight = GetMotionVectorsTarget()->GetHeight();

		if (UpscaleMethod == ml::DrUpscaleMethod_DLSS)
		{
#if GRLIB_STREAMLINE
			sl::DLSSOptions DLSSOptionsSl;

			DLSSOptionsSl.mode = DLSSModeSl(UpscaleQuality);
			DLSSOptionsSl.outputWidth = UpscaleOutputWidth;
			DLSSOptionsSl.outputHeight = UpscaleOutputHeight;
			DLSSOptionsSl.colorBuffersHDR = sl::eTrue;
			DLSSOptionsSl.useAutoExposure = sl::eTrue;

			if (not grlib::Device::Get().IsSupportFrameGeneration(grlib::FrameGenerationMethod_DLSS))
			{
				DLSSOptionsSl.performancePreset = sl::DLSSPreset::ePresetK;
				DLSSOptionsSl.ultraPerformancePreset = sl::DLSSPreset::ePresetK;
			}

			slDLSSSetOptions(sl::ViewportHandle(ViewIndex), DLSSOptionsSl);
#endif
		}
		else if (UpscaleMethod == ml::DrUpscaleMethod_FSR)
		{
#if GRLIB_FIDELITYFX
			ffx::CreateBackendVKDesc BackendDesc = BackendDescFFX();
			ffx::CreateContextDescUpscale ContextDesc = {};

			ContextDesc.maxRenderSize.width = UpscaleRenderWidth;
			ContextDesc.maxRenderSize.height = UpscaleRenderHeight;
			ContextDesc.maxUpscaleSize.width = UpscaleOutputWidth;
			ContextDesc.maxUpscaleSize.height = UpscaleOutputHeight;
			ContextDesc.flags |= FFX_UPSCALE_ENABLE_HIGH_DYNAMIC_RANGE;
			ContextDesc.flags |= FFX_UPSCALE_ENABLE_AUTO_EXPOSURE;

#if MM_DEBUG
			ContextDesc.flags |= FFX_UPSCALE_ENABLE_DEBUG_CHECKING;
			ContextDesc.fpMessage = DebugCallbackFFX;
#endif

			ffx::CreateContextDescUpscaleVersion VersionDesc = {};

			VersionDesc.version = FFX_UPSCALER_VERSION;

			ffx::CreateContext(UpscaleContext, nullptr, ContextDesc, VersionDesc, BackendDesc);

			if (UpscaleContext)
			{
				LogVersionFFX(UpscaleContext, "Upscaling");
			}
#endif
		}
	}

	if (FrameGenerationMethod != grlib::FrameGenerationMethod_None)
	{
		bool bNewFrameGeneration = false;

		if (grlib::Display::Get().IsAcquired() and DrawManager->IsOutputView(ViewIndex))
		{
			bNewFrameGeneration = true;
		}

		bool bHDR = grlib::Display::Get().IsHDREnable();
		grlib::Format HudlessFormat = bHDR ? grlib::Format_RGB10A2 : grlib::Format_RGBA8;
		bool bHudlessChange = false;

		if (HudlessTarget->GetFormat() != HudlessFormat
			or HudlessTarget->GetWidth() != View.OutputWidth
			or HudlessTarget->GetHeight() != View.OutputHeight)
		{
			HudlessTarget->InitializeColorTarget(View.OutputWidth, View.OutputHeight, HudlessFormat, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Transfer | grlib::TextureUsageFlag_Copy);
			HudlessTarget->SetDebugName("Upscale hudless");

			if (bHDR)
			{
				HudlessSceneTarget->InitializeColorTarget(View.OutputWidth, View.OutputHeight, grlib::Format_RGBA16F, grlib::TextureUsageFlag_ColorTarget | grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Image | grlib::TextureUsageFlag_Transfer | grlib::TextureUsageFlag_Copy);
				HudlessSceneTarget->SetDebugName("Upscale hudless scene");
			}

			bHudlessChange = true;
		}

		if (FrameGenerationMethod == grlib::FrameGenerationMethod_FSR and not grlib::Display::Get().IsFidelityFXSwapchain())
		{
			bNewFrameGeneration = false;
		}

		if (bFrameGeneration != bNewFrameGeneration
			or bHudlessChange
			or FrameGenerationOutputWidth != View.OutputWidth
			or FrameGenerationOutputHeight != View.OutputHeight)
		{
			ReleaseFrameGeneration();

			bFrameGeneration = bNewFrameGeneration;
			FrameGenerationOutputWidth = View.OutputWidth;
			FrameGenerationOutputHeight = View.OutputHeight;
			FrameGenerationRenderWidth = GetMotionVectorsTarget()->GetWidth();
			FrameGenerationRenderHeight = GetMotionVectorsTarget()->GetHeight();

			if (bFrameGeneration and FrameGenerationMethod == grlib::FrameGenerationMethod_DLSS)
			{
#if GRLIB_STREAMLINE
				sl::DLSSGOptions DLSSGOptionsSl;

				DLSSGOptionsSl.mode = sl::DLSSGMode::eOn;

				slDLSSGSetOptions(sl::ViewportHandle(ViewIndex), DLSSGOptionsSl);
#endif
			}
			else if (bFrameGeneration and FrameGenerationMethod == grlib::FrameGenerationMethod_FSR)
			{
#if GRLIB_FIDELITYFX
				ffx::CreateBackendVKDesc BackendDesc = BackendDescFFX();
				ffx::CreateContextDescFrameGeneration ContextDesc = {};

				ContextDesc.backBufferFormat = bHDR ? FFX_API_SURFACE_FORMAT_R10G10B10A2_UNORM : FFX_API_SURFACE_FORMAT_R8G8B8A8_UNORM;
				ContextDesc.displaySize.width = FrameGenerationOutputWidth;
				ContextDesc.displaySize.height = FrameGenerationOutputHeight;
				ContextDesc.maxRenderSize.width = FrameGenerationRenderWidth;
				ContextDesc.maxRenderSize.height = FrameGenerationRenderHeight;

				if (bHDR)
				{
					ContextDesc.flags |= FFX_FRAMEGENERATION_ENABLE_HIGH_DYNAMIC_RANGE;
				}

#if MM_DEBUG
				ContextDesc.flags |= FFX_FRAMEGENERATION_ENABLE_DEBUG_CHECKING;
#endif

				ffx::CreateContextDescFrameGenerationVersion VersionDesc = {};

				VersionDesc.version = FFX_FRAMEGENERATION_VERSION;

				ffx::CreateContext(FrameGenerationContext, nullptr, ContextDesc, VersionDesc, BackendDesc);

				FrameGenerationFrameId = 0;

				if (FrameGenerationContext)
				{
					LogVersionFFX(FrameGenerationContext, "Frame generation");
				}
#endif
			}
		}
	}

#if GRLIB_STREAMLINE
	if (UpscaleMethod == ml::DrUpscaleMethod_DLSS or (FrameGenerationMethod == grlib::FrameGenerationMethod_DLSS and IsEnableFrameGeneration()))
	{
		const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

		sl::Constants ConstantsSl;

		mm::Vec3 CameraRight = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewManager.GetInvViewMatrix(), mm::Vec3::UnitX));
		mm::Vec3 CameraUp = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewManager.GetInvViewMatrix(), mm::Vec3::UnitY));
		mm::Mat44 ProjToWorldMatrix = mm::Mat44::Mul(ViewManager.GetInvProjMatrix(true), ViewManager.GetInvViewMatrix());
		mm::Mat44 PrevWorldToPrevProjMatrix = mm::Mat44::Mul(ViewManager.GetPrevViewMatrix(), ViewManager.GetProjMatrix(true));
		mm::Mat44 ProjToPrevProjMatrixNoJitter = mm::Mat44::Mul(ProjToWorldMatrix, PrevWorldToPrevProjMatrix);

		ConstantsSl.cameraViewToClip = MatrixSl(ViewManager.GetProjMatrix(true));
		ConstantsSl.clipToCameraView = MatrixSl(ViewManager.GetInvProjMatrix(true));
		ConstantsSl.clipToLensClip = MatrixSl(mm::Mat44::Identity);
		ConstantsSl.clipToPrevClip = MatrixSl(ProjToPrevProjMatrixNoJitter);
		ConstantsSl.prevClipToClip = MatrixSl(mm::Mat44::Invert(ProjToPrevProjMatrixNoJitter));
		ConstantsSl.jitterOffset = VectorSl(ViewManager.GetHalfPixelJitter() * mm::Vec2(-View.RenderWidth, View.RenderHeight));
		ConstantsSl.mvecScale = VectorSl(mm::Vec2(MOTION_VECTOR_SCALE));
		ConstantsSl.cameraPinholeOffset = VectorSl(mm::Vec2::Zero);
		ConstantsSl.cameraPos = VectorSl(ViewManager.GetCameraPos());
		ConstantsSl.cameraUp = VectorSl(CameraUp);
		ConstantsSl.cameraRight = VectorSl(CameraRight);
		ConstantsSl.cameraFwd = VectorSl(ViewManager.GetCameraDir());
		ConstantsSl.cameraNear = ViewManager.GetNear();
		ConstantsSl.cameraFar = ViewManager.GetFar();
		ConstantsSl.cameraFOV = ViewManager.GetFov();
		ConstantsSl.cameraAspectRatio = ViewManager.GetAspect();
		ConstantsSl.depthInverted = sl::Boolean::eFalse;
		ConstantsSl.cameraMotionIncluded = sl::Boolean::eTrue;
		ConstantsSl.motionVectors3D = sl::Boolean::eFalse;
		ConstantsSl.reset = ViewManager.IsSceneReset() ? sl::Boolean::eTrue : sl::Boolean::eFalse;
		ConstantsSl.orthographicProjection = sl::Boolean::eFalse;
		ConstantsSl.motionVectorsDilated = sl::Boolean::eFalse;
		ConstantsSl.motionVectorsJittered = sl::Boolean::eFalse;

		slSetConstants(ConstantsSl, grlib::Device::Get().GetStreamlineFrameToken(), sl::ViewportHandle(ViewIndex));
	}
#endif
}

void ml::DrPixelPostObjSuperResolution::Render()
{
	if (IsEnableUpscale() or IsEnableFrameGeneration())
	{
#ifndef SWITCH2_EDITION
		RenderMotionVectors();
#endif

		RenderCloudMotionVectors();
	}

#if GRLIB_STREAMLINE
	if (UpscaleMethod == ml::DrUpscaleMethod_DLSS or (FrameGenerationMethod == grlib::FrameGenerationMethod_DLSS and IsEnableFrameGeneration()))
	{
		TagResourceSL(PixelManager->GetDepthStencilTarget(), sl::kBufferTypeDepth, ViewIndex);
		TagResourceSL(GetMotionVectorsTarget(), sl::kBufferTypeMotionVectors, DrawManager->GetActiveViewIndex());
	}

	if (UpscaleMethod == ml::DrUpscaleMethod_DLSS)
	{
		TagResourceSL(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_HDR), sl::kBufferTypeScalingInputColor, ViewIndex);
		TagResourceSL(ResolveTarget, sl::kBufferTypeScalingOutputColor, ViewIndex);
	}
#endif

	if (IsEnableUpscale())
	{
		RenderResolve();
	}
}

void ml::DrPixelPostObjSuperResolution::RenderFrameGenerationBegin()
{
	grlib::ColorTarget* FrameGenerationTarget = GetFrameGenerationTarget();

	if (not FrameGenerationTarget)
	{
		return;
	}

	grlib::ColorTarget* HudlessInputTarget;

	if (grlib::ColorTarget* OutputTarget = PixelManager->GetOutputTarget())
	{
		HudlessInputTarget = OutputTarget;
	}
	else
	{
		HudlessInputTarget = grlib::State::GetMainColorTarget();
	}

	grlib::PipelineVk::Blit(grlib::PipelineVk::GetRenderCommandBuffer(), HudlessInputTarget->GetImageVk(), HudlessInputTarget->GetWidth(), HudlessInputTarget->GetHeight(), FrameGenerationTarget->GetImageVk(), FrameGenerationTarget->GetWidth(), FrameGenerationTarget->GetHeight());
	grlib::PipelineVk::Barrier(VK_PIPELINE_STAGE_2_BLIT_BIT, VK_PIPELINE_STAGE_2_ALL_GRAPHICS_BIT);
}

void ml::DrPixelPostObjSuperResolution::RenderFrameGenerationEnd()
{
	if (not GetFrameGenerationTarget())
	{
		return;
	}

	if (grlib::Display::Get().IsHDREnable())
	{
		PixelManager->RenderHDROutput(HudlessSceneTarget, HudlessTarget);
	}

	grlib::State::BarrierColorRead(HudlessTarget);

	PixelManager->SetOutputTarget();

#if GRLIB_STREAMLINE
	if (FrameGenerationMethod == grlib::FrameGenerationMethod_DLSS)
	{
		TagResourceSL(HudlessTarget, sl::kBufferTypeHUDLessColor, ViewIndex);
	}
#endif

#if GRLIB_FIDELITYFX
	if (FrameGenerationMethod == grlib::FrameGenerationMethod_FSR)
	{
		const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
		mm::Vec3 CameraRight = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewManager.GetInvViewMatrix(), mm::Vec3::UnitX));
		mm::Vec3 CameraUp = mm::Vec3::Normalize(mm::Mat44::TransformDir(ViewManager.GetInvViewMatrix(), mm::Vec3::UnitY));

		FrameGenerationFrameId++;

		ffx::ConfigureDescFrameGeneration ConfigureDesc = {};

		ConfigureDesc.swapChain = grlib::Display::Get().GetSwapchainVk();
		ConfigureDesc.frameGenerationCallback = [](ffxDispatchDescFrameGeneration* Params, void* Context) -> ffxReturnCode_t
		{
			if (grlib::Display::Get().IsHDREnable())
			{
				Params->backbufferTransferFunction = FFX_API_BACKBUFFER_TRANSFER_FUNCTION_PQ;
				Params->minMaxLuminance[0] = 0.0f;
				Params->minMaxLuminance[1] = grlib::Display::Get().GetPeakLuminance();
			}

			return ffxDispatch(mm::Cast<ffxContext>(Context), &Params->header);
		};
		ConfigureDesc.frameGenerationCallbackUserContext = &FrameGenerationContext;
		ConfigureDesc.frameGenerationEnabled = true;
		ConfigureDesc.HUDLessColor = ResourceFFX(HudlessTarget);
		ConfigureDesc.onlyPresentGenerated = false;
		ConfigureDesc.generationRect.width = FrameGenerationOutputWidth;
		ConfigureDesc.generationRect.height = FrameGenerationOutputHeight;
		ConfigureDesc.frameID = FrameGenerationFrameId;

		ffx::Configure(FrameGenerationContext, ConfigureDesc);

		ffx::DispatchDescFrameGenerationPrepareV2 DispatchDesc = {};

		DispatchDesc.frameID = FrameGenerationFrameId;
		DispatchDesc.commandList = grlib::PipelineVk::GetRenderCommandBuffer();
		DispatchDesc.depth = ResourceFFX(PixelManager->GetDepthStencilTarget());
		DispatchDesc.motionVectors = ResourceFFX(GetMotionVectorsTarget());
		DispatchDesc.jitterOffset = VectorFFX(ViewManager.GetHalfPixelJitter() * mm::Vec2(-FrameGenerationRenderWidth, FrameGenerationRenderHeight));
		DispatchDesc.motionVectorScale = VectorFFX(mm::Vec2(FrameGenerationRenderWidth, FrameGenerationRenderHeight) * MOTION_VECTOR_SCALE);
		DispatchDesc.frameTimeDelta = ml::WorkCpu::GetFrameElapsedTime() * 1000.0f;
		DispatchDesc.reset = ViewManager.IsSceneReset();
		DispatchDesc.renderSize.width = FrameGenerationRenderWidth;
		DispatchDesc.renderSize.height = FrameGenerationRenderHeight;
		DispatchDesc.cameraFovAngleVertical = ViewManager.GetFov();
		DispatchDesc.cameraFar = ViewManager.GetFar();
		DispatchDesc.cameraNear = ViewManager.GetNear();

		VectorFFX(DispatchDesc.cameraPosition, ViewManager.GetCameraPos());
		VectorFFX(DispatchDesc.cameraUp, CameraUp);
		VectorFFX(DispatchDesc.cameraRight, CameraRight);
		VectorFFX(DispatchDesc.cameraForward, ViewManager.GetCameraDir());

		grlib::PipelineVk::EndRendering();

		ffx::Dispatch(FrameGenerationContext, DispatchDesc);

		grlib::PipelineVk::Invalidate();
	}
#endif
}

#ifndef SWITCH2_EDITION
void ml::DrPixelPostObjSuperResolution::RenderMotionVectors()
{
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilState(true, grlib::ComparisonFunc_NotEqual, 0x20, 0x20, 0, grlib::StencilOp_Keep, grlib::StencilOp_Keep, grlib::StencilOp_Keep);
	grlib::State::SetTargets(GetMotionVectorsTarget(), PixelManager->GetDepthStencilTarget(), true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_superResMvec);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity), InputTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();
}
#endif

void ml::DrPixelPostObjSuperResolution::RenderCloudMotionVectors()
{
	grlib::State::SetBlendStateOff();
	grlib::State::SetCullModeOff();
	grlib::State::SetDepthStateOff();
	grlib::State::SetStencilState(true, grlib::ComparisonFunc_Equal, 0x20, 0x20, 0, grlib::StencilOp_Keep, grlib::StencilOp_Keep, grlib::StencilOp_Keep);
	grlib::State::SetTargets(GetMotionVectorsTarget(), PixelManager->GetDepthStencilTarget(), true);

	ml::DrAPCache& APCache = DrawManager->GetAPCache();
	ml::DrShdDataManager& ShaderDataManager = DrawManager->GetShaderManager().GetDataManager();
	ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();

	ml::DrShdDataShader& Shader = ShaderDataManager.GetPostShader(ml::DrShdDataPostType_superResMvecCloud);

	Shader.BindShader(0);

	grlib::ShaderProgram* Program = Shader.GetActiveProgram();

	grlib::UniformUtility UniformUtil(Program, "U_POST");

	if (UniformUtil.BeginUniformBlock())
	{
		uint16 TargetWidth = GetMotionVectorsTarget()->GetWidth();
		uint16 TargetHeight = GetMotionVectorsTarget()->GetHeight();

		UniformUtil.SetValueVec4("gFragToUV", 1.0f / TargetWidth, 1.0f / TargetHeight, 0.0f, 0.0f);
		UniformUtil.SetValueMat44("gProjInv", ViewManager.GetInvProjMatrix(true));
		UniformUtil.SetValueMat44("gProj", ViewManager.GetProjMatrix(true));
		UniformUtil.SetValueMat44("gToPrevScreen", ViewManager.GetViewToPrevProjMatrix(true));

		UniformUtil.EndUniformBlock();
	}

	uint32 InputTexLocation = Program->GetTextureLocation("s0");

	APCache.BeginTextureSampling(ml::DrAPTextureAddress_Clamp, ml::DrAPTextureFilter_Point);
	APCache.SetTexture(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_PackedDepth), InputTexLocation);

	ShaderDataManager.BindScreenQuadTex();
	ShaderDataManager.DrawScreenQuad();

#ifdef SWITCH2_EDITION
	grlib::State::BarrierColorRead(GetMotionVectorsTarget());
#endif
}

void ml::DrPixelPostObjSuperResolution::RenderResolve()
{
#if GRLIB_STREAMLINE
	if (UpscaleMethod == ml::DrUpscaleMethod_DLSS)
	{
		sl::ViewportHandle ViewportHandle(ViewIndex);
		const sl::BaseStructure* Inputs[] = { &ViewportHandle };

		grlib::PipelineVk::EndRendering();
		grlib::State::BarrierColorRead(GetMotionVectorsTarget());
		grlib::State::BarrierDepthStencilRead(PixelManager->GetDepthStencilTarget());

#pragma region NVIDIA_CRAP_DRIVERS
		static VkDescriptorSetLayout DummyDescriptorSetLayoutVk;
		static VkPipelineLayout DummyPipelineLayoutVk;
		static VkDescriptorPool DummyDescriptorPoolVk;
		static VkDescriptorSet DummyDescriptorSetVk;

		if (not DummyDescriptorSetVk)
		{
			VkDescriptorSetLayoutCreateInfo DescriptorSetLayoutCreateInfo = {};

			DescriptorSetLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;

			vkCreateDescriptorSetLayout(grlib::PipelineVk::GetDevice(), &DescriptorSetLayoutCreateInfo, nullptr, &DummyDescriptorSetLayoutVk);

			VkPipelineLayoutCreateInfo PipelineLayoutCreateInfo = {};

			PipelineLayoutCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
			PipelineLayoutCreateInfo.setLayoutCount = 1;
			PipelineLayoutCreateInfo.pSetLayouts = &DummyDescriptorSetLayoutVk;

			vkCreatePipelineLayout(grlib::PipelineVk::GetDevice(), &PipelineLayoutCreateInfo, nullptr, &DummyPipelineLayoutVk);

			VkDescriptorPoolCreateInfo DescriptorPoolCreateInfo = {};

			DescriptorPoolCreateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
			DescriptorPoolCreateInfo.maxSets = 1;

			vkCreateDescriptorPool(grlib::PipelineVk::GetDevice(), &DescriptorPoolCreateInfo, nullptr, &DummyDescriptorPoolVk);

			VkDescriptorSetAllocateInfo DescriptorSetAllocateInfo = {};

			DescriptorSetAllocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
			DescriptorSetAllocateInfo.descriptorPool = DummyDescriptorPoolVk;
			DescriptorSetAllocateInfo.descriptorSetCount = 1;
			DescriptorSetAllocateInfo.pSetLayouts = &DummyDescriptorSetLayoutVk;

			vkAllocateDescriptorSets(grlib::PipelineVk::GetDevice(), &DescriptorSetAllocateInfo, &DummyDescriptorSetVk);
		}

		vkCmdBindDescriptorSets(grlib::PipelineVk::GetRenderCommandBuffer(), VK_PIPELINE_BIND_POINT_GRAPHICS, DummyPipelineLayoutVk, 0, 1, &DummyDescriptorSetVk, 0, nullptr);
#pragma endregion NVIDIA_CRAP_DRIVERS

		sl::Result ResolveResultSl = slEvaluateFeature(sl::kFeatureDLSS, grlib::Device::Get().GetStreamlineFrameToken(), Inputs, mm::CountOf(Inputs), grlib::PipelineVk::GetRenderCommandBuffer());

		grlib::PipelineVk::Invalidate();

		if (ResolveResultSl == sl::Result::eOk)
		{
			PixelManager->SetHDRColorBufferTarget(ResolveTarget);
		}
	}
#endif

#if GRLIB_FIDELITYFX
	if (UpscaleMethod == ml::DrUpscaleMethod_FSR)
	{
		const ml::DrCalcViewManager& ViewManager = DrawManager->GetCalcManager().GetViewManager();
		const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

		ffx::DispatchDescUpscale DispatchDesc = {};

		DispatchDesc.commandList = grlib::PipelineVk::GetRenderCommandBuffer();
		DispatchDesc.color = ResourceFFX(PixelManager->GetColorTarget(ml::DrPixelColorTargetType_HDR));
		DispatchDesc.depth = ResourceFFX(PixelManager->GetDepthStencilTarget());
		DispatchDesc.motionVectors = ResourceFFX(GetMotionVectorsTarget());
		DispatchDesc.output = ResourceFFX(ResolveTarget);
		DispatchDesc.jitterOffset = VectorFFX(ViewManager.GetHalfPixelJitter() * mm::Vec2(-UpscaleRenderWidth, UpscaleRenderHeight));
		DispatchDesc.motionVectorScale = VectorFFX(mm::Vec2(UpscaleRenderWidth, UpscaleRenderHeight) * MOTION_VECTOR_SCALE);
		DispatchDesc.reset = ViewManager.IsSceneReset();
		DispatchDesc.enableSharpening = false;
		DispatchDesc.frameTimeDelta = ml::WorkCpu::GetFrameElapsedTime() * 1000.0f;
		DispatchDesc.preExposure = 1.0f;
		DispatchDesc.renderSize.width = UpscaleRenderWidth;
		DispatchDesc.renderSize.height = UpscaleRenderHeight;
		DispatchDesc.cameraFovAngleVertical = ViewManager.GetFov();
		DispatchDesc.cameraFar = ViewManager.GetFar();
		DispatchDesc.cameraNear = ViewManager.GetNear();

		grlib::PipelineVk::EndRendering();

		ffx::ReturnCode Result = ffx::Dispatch(UpscaleContext, DispatchDesc);

		grlib::PipelineVk::Invalidate();

		if (Result == ffx::ReturnCode::Ok)
		{
			PixelManager->SetHDRColorBufferTarget(ResolveTarget);
		}
	}
#endif
}

bool ml::DrPixelPostObjSuperResolution::GetRenderResolution(uint16 InOutputWidth, uint16 InOutputHeight, uint16& OutRenderWidth, uint16& OutRenderHeight) const
{
	uint32 Quality = GetUpscaleQuality();

	if (Quality != 0)
	{
		ml::DrUpscaleMethod Method = GetValidUpscaleMethod(DrawManager->GetPostParams().TMAAUpscaleMethod);

		if (Method == ml::DrUpscaleMethod_DLSS)
		{
#if GRLIB_STREAMLINE
			sl::DLSSOptions DLSSOptionsSl;

			DLSSOptionsSl.mode = DLSSModeSl(Quality);
			DLSSOptionsSl.outputWidth = InOutputWidth;
			DLSSOptionsSl.outputHeight = InOutputHeight;

			sl::DLSSOptimalSettings DLSSOptimalSettingsSl;

			if (slDLSSGetOptimalSettings(DLSSOptionsSl, DLSSOptimalSettingsSl) == sl::Result::eOk)
			{
				if (DLSSOptimalSettingsSl.optimalRenderWidth > 0 and DLSSOptimalSettingsSl.optimalRenderHeight > 0)
				{
					OutRenderWidth = DLSSOptimalSettingsSl.optimalRenderWidth;
					OutRenderHeight = DLSSOptimalSettingsSl.optimalRenderHeight;
				}

				return true;
			}
#endif
		}
		else if (Method == ml::DrUpscaleMethod_FSR)
		{
#if GRLIB_FIDELITYFX
			uint32 RenderWidth;
			uint32 RenderHeight;

			ffx::QueryDescUpscaleGetRenderResolutionFromQualityMode QueryDesc = {};

			QueryDesc.qualityMode = UpscaleQualityFFX(Quality);
			QueryDesc.displayWidth = InOutputWidth;
			QueryDesc.displayHeight = InOutputHeight;
			QueryDesc.pOutRenderWidth = &RenderWidth;
			QueryDesc.pOutRenderHeight = &RenderHeight;

			ffx::ReturnCode Result;

			if (ffxContext Context = UpscaleContext)
			{
				Result = ffx::Query(Context, QueryDesc);
			}
			else
			{
				ffx::CreateBackendVKDesc BackendDesc = BackendDescFFX();

				Result = ffx::Query(QueryDesc, BackendDesc);
			}

			if (Result == ffx::ReturnCode::Ok)
			{
				OutRenderWidth = RenderWidth;
				OutRenderHeight = RenderHeight;

				return true;
			}
#endif
		}
	}

	return false;
}

grlib::ColorTarget* ml::DrPixelPostObjSuperResolution::GetMotionVectorsTarget() const
{
#ifdef SWITCH2_EDITION
	return PixelManager->GetColorTarget(ml::DrPixelColorTargetType_Velocity);
#else
	return MotionVectorsTarget;
#endif
}

grlib::ColorTarget* ml::DrPixelPostObjSuperResolution::GetFrameGenerationTarget() const
{
	if (not IsEnableFrameGeneration() or DrawManager->IsViewRenderSkip(DrawManager->GetActiveViewIndex()))
	{
		return nullptr;
	}

	return grlib::Display::Get().IsHDREnable() ? HudlessSceneTarget : HudlessTarget;
}

ml::DrUpscaleMethod ml::DrPixelPostObjSuperResolution::GetValidUpscaleMethod(ml::DrUpscaleMethod InMethod) const
{
	if (InMethod == ml::DrUpscaleMethod_TAA or not IsSupportUpscale())
	{
		return ml::DrUpscaleMethod_TAA;
	}

	if (InMethod == ml::DrUpscaleMethod_DLSS and not bSupportUpscaleDLSS)
	{
		return ml::DrUpscaleMethod_FSR;
	}

	if (InMethod == ml::DrUpscaleMethod_FSR and not bSupportUpscaleFSR)
	{
		return ml::DrUpscaleMethod_DLSS;
	}

	return InMethod;
}

uint32 ml::DrPixelPostObjSuperResolution::GetUpscaleQuality() const
{
	const ml::DrPostParams& PostParams = DrawManager->GetPostParams();

	if (not PostParams.bTMAA
		or not DrawManager->IsUpscaleView(DrawManager->GetActiveViewIndex())
		or GetValidUpscaleMethod(PostParams.TMAAUpscaleMethod) == ml::DrUpscaleMethod_TAA)
	{
		return 0;
	}

	return PostParams.TMAAUpscaleQuality;
}

bool ml::DrPixelPostObjSuperResolution::IsEnableUpscale() const
{
	if (UpscaleMethod == ml::DrUpscaleMethod_TAA)
	{
		return false;
	}

	if (UpscaleMethod == ml::DrUpscaleMethod_FSR)
	{
#if GRLIB_FIDELITYFX
		if (not UpscaleContext)
		{
			return false;
		}
#endif
	}

	return true;
}

bool ml::DrPixelPostObjSuperResolution::IsEnableFrameGeneration() const
{
	if (not bFrameGeneration)
	{
		return false;
	}

	if (FrameGenerationMethod == grlib::FrameGenerationMethod_FSR)
	{
#if GRLIB_FIDELITYFX
		if (not FrameGenerationContext)
		{
			return false;
		}
#endif
	}

	return true;
}

bool ml::DrPixelPostObjSuperResolution::IsSupportUpscale() const
{
	return bSupportUpscaleDLSS or bSupportUpscaleFSR;
}
