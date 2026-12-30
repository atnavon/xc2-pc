#include "Device.h"

#include "Debug.h"
#include "Display.h"
#include "PipelineVk.h"
#include "ShaderCompiler.h"
#include "SystemContext.h"
#include "TextureReadBuffer.h"

#include "mm/InlineVector.h"
#include "mm/MemManager.h"
#include "mm/PlatformWindows.h"

#define VOLK_IMPLEMENTATION
#define VMA_IMPLEMENTATION
#include <vma/vk_mem_alloc.h>
#include <Volk/volk.h>

#if GRLIB_STREAMLINE
#include <sl.h>
#include <sl_reflex.h>

#pragma comment(lib, "sl.interposer.lib")
#endif

#if GRLIB_FIDELITYFX
#include <FidelityFX/api/include/ffx_api.h>

#pragma comment(lib, "amd_fidelityfx_loader_vk.lib")
#endif

void grlib::Device::Create(mm::MemHandle InMemHandle)
{
	mm::New<grlib::Device>(MM_TAG_ALLOC(InMemHandle));
}

static uint32 DebugCallbackVk(VkDebugUtilsMessageSeverityFlagBitsEXT InSeverity, VkDebugUtilsMessageTypeFlagsEXT InMessageType, const VkDebugUtilsMessengerCallbackDataEXT* InData, void* InUserData)
{
	if (grlib::Device::Get().IsStreamlineEnable())
	{
		switch (InData->messageIdNumber)
		{
			case 1180184443:
			case 622825338:
			case 1219306694:
				return VK_FALSE;
		}
	}

	if (grlib::Device::Get().IsFidelityFXEnable())
	{
		switch (InData->messageIdNumber)
		{
			case 1402107823:
			case -1604639890:
			case 992695928:
				return VK_FALSE;
		}
	}

	if (InSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
	{
		mm::Log::Error("Vulkan", "%s", InData->pMessage);
	}
	else if (InSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
	{
		mm::Log::Warning("Vulkan", "%s", InData->pMessage);
	}
	else if (InSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT)
	{
		mm::Log::Info("Vulkan", "%s", InData->pMessage);
	}
	else if (InSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT)
	{
		mm::Log::Debug("Vulkan", "%s", InData->pMessage);
	}

	if (InSeverity & VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
	{
		if (::IsDebuggerPresent())
		{
			::DebugBreak();
		}
	}

	return VK_FALSE;
}

grlib::Device::~Device()
{
	Finalize();
}

class VulkanFeatureChecker
{
public:
	template <typename T>
	void AddDescriptor(T& InDescriptor, const char* InName)
	{
		VkBaseInStructure* BaseStructure = mm::PtrCast<VkBaseInStructure>(&InDescriptor);

		if (Features.IsEmpty())
		{
			MM_ASSERT(BaseStructure->sType == VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2);
		}
		else
		{
			Features[Features.GetSize() - 1].Descriptor->pNext = BaseStructure;
		}

		FeatureInfo& Feature = Features.Add();

		Feature.Descriptor = BaseStructure;
		Feature.Name = InName;
		Feature.Size = sizeof(InDescriptor);

		TotalSize += Feature.Size;
	}

	void AddField(const VkBool32* InPtr, const char* InName)
	{
		FeatureInfo& Feature = Features[Features.GetSize() - 1];
		FeatureFieldInfo& Field = Feature.Fields.Add();

		Field.Offset = mm::Mem::OffsetOf(Feature.Descriptor, InPtr);
		Field.Name = InName;
	}

	bool Check(VkPhysicalDevice InPhysicalDevice, mm::InlineVector<const char*, 256>* OutMissingFeatures)
	{
		void* MemoryBlock = alloca(TotalSize);
		uint32 Cursor = 0;

		mm::Mem::Zero(MemoryBlock, TotalSize);

		VkBaseInStructure* LastDescriptor = nullptr;

		for (uint32 i = 0; i < Features.GetSize(); ++i)
		{
			VkBaseInStructure* Descriptor = mm::Mem::Offset<VkBaseInStructure>(MemoryBlock, Cursor);

			if (LastDescriptor)
			{
				LastDescriptor->pNext = Descriptor;
			}

			LastDescriptor = Descriptor;
			Descriptor->sType = Features[i].Descriptor->sType;
			Cursor += Features[i].Size;
		}

		vkGetPhysicalDeviceFeatures2(InPhysicalDevice, mm::Cast<VkPhysicalDeviceFeatures2>(MemoryBlock));

		Cursor = 0;

		for (const FeatureInfo& Feature : Features)
		{
			void* RequiredDescriptor = Feature.Descriptor;
			void* AvailableDescriptor = mm::Mem::Offset(MemoryBlock, Cursor);

			for (const FeatureFieldInfo& Field : Feature.Fields)
			{
				VkBool32 RequiredFeature = *mm::Mem::Offset<VkBool32>(RequiredDescriptor, Field.Offset);
				VkBool32 AvailableFeature = *mm::Mem::Offset<VkBool32>(AvailableDescriptor, Field.Offset);

				if (RequiredFeature and not AvailableFeature)
				{
					if (OutMissingFeatures)
					{
						OutMissingFeatures->Add(Field.Name);
					}
					else
					{
						return false;
					}
				}
			}

			Cursor += Feature.Size;
		}

		return true;
	}

private:
	struct FeatureFieldInfo
	{
		uint32 Offset;
		const char* Name;
	};
	struct FeatureInfo
	{
		VkBaseInStructure* Descriptor;
		const char* Name;
		uint32 Size;
		mm::InlineVector<FeatureFieldInfo, 64> Fields;
	};
	mm::InlineVector<FeatureInfo, 64> Features;
	uint32 TotalSize = 0;
};

#if GRLIB_FIDELITYFX
static bool IsSupportFidelityFX(VkPhysicalDevice InPhysicalDevice)
{
	VkPhysicalDeviceFeatures2 Features = {};
	VkPhysicalDeviceVulkan12Features Vulkan12Features = {};

	Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
	Features.pNext = &Vulkan12Features;
	Vulkan12Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;

	vkGetPhysicalDeviceFeatures2(InPhysicalDevice, &Features);

	return Vulkan12Features.separateDepthStencilLayouts and Vulkan12Features.shaderFloat16 and Vulkan12Features.timelineSemaphore;
}

static uint32 FindQueueFamily(VkPhysicalDevice InPhysicalDevice, const mm::InlineVector<VkQueueFamilyProperties, 256>& InProperties, VkQueueFlags InRequiredFlags, VkQueueFlags InExcludedFlags, bool bInPresent)
{
	for (uint32 i = 0; i < InProperties.GetSize(); ++i)
	{
		if (InProperties[i].queueCount == 0
			or (InProperties[i].queueFlags & InRequiredFlags) != InRequiredFlags
			or (InProperties[i].queueFlags & InExcludedFlags) != 0)
		{
			continue;
		}

		if (bInPresent and not vkGetPhysicalDeviceWin32PresentationSupportKHR(InPhysicalDevice, i))
		{
			continue;
		}

		return i;
	}

	return NO_INDEX;
}
#endif

void grlib::Device::Initialize(const grlib::DeviceParams& InParams)
{
	mm::MemInfo MemInfo;

	mm::MemManager::GetMemInfo(InParams.MemHandle, MemInfo);

	uint32 SystemMemorySize = 0x200000;
	uint32 ShaderMemorySize = 0x500000;
	uint32 TempMemorySize = MemInfo.MaxContiguous - SystemMemorySize - ShaderMemorySize - 8192;

	MemHandle = mm::CreateMemSection(InParams.MemHandle, SystemMemorySize + ShaderMemorySize + TempMemorySize + 4096, "GLIBTOP", mm::MemSectionFlag_None);

	grlib::Mem_System = mm::CreateMemSection(MemHandle, SystemMemorySize, "GLIBMEM", mm::MemSectionFlag_Multithread);
	grlib::Mem_Shader = mm::CreateMemSection(MemHandle, ShaderMemorySize, "GLIBSHD", mm::MemSectionFlag_Multithread);
	grlib::Mem_Temp = mm::CreateMemSection(MemHandle, TempMemorySize, "GLIBTMP", mm::MemSectionFlag_Multithread);

	InstanceHandle = InParams.InstanceHandle;
	WindowHandle = InParams.WindowHandle;

#if GRLIB_STREAMLINE
	if (not grlib::Debug::IsNsightConnected() and InParams.bStreamline)
	{
		mm::InlineVector<sl::Feature, 4> FeaturesSl;

		FeaturesSl.Add(sl::kFeatureReflex);
		FeaturesSl.Add(sl::kFeatureDLSS_G);
		FeaturesSl.Add(sl::kFeatureDLSS);

		sl::Preferences PreferencesSl;

#if MM_DEBUG
		PreferencesSl.showConsole = true;
		PreferencesSl.logLevel = sl::LogLevel::eDefault;
#else
		PreferencesSl.showConsole = false;
		PreferencesSl.logLevel = sl::LogLevel::eOff;
#endif
		PreferencesSl.applicationId = 'NOPE';
		PreferencesSl.flags = sl::PreferenceFlags::eDisableCLStateTracking | sl::PreferenceFlags::eUseFrameBasedResourceTagging;
		PreferencesSl.featuresToLoad = FeaturesSl.GetData();
		PreferencesSl.numFeaturesToLoad = FeaturesSl.GetSize();
		PreferencesSl.engine = sl::EngineType::eCustom;
		PreferencesSl.renderAPI = sl::RenderAPI::eVulkan;

		bStreamlineEnable = slInit(PreferencesSl) == sl::Result::eOk;
	}
#endif

#if GRLIB_FIDELITYFX
	bFidelityFXEnable = InParams.bFidelityFX;
#endif

	if (IsStreamlineEnable())
	{
#if GRLIB_STREAMLINE
		HMODULE InterposerLibHandle = LoadLibraryA("sl.interposer.dll");

		volkInitializeCustom((PFN_vkGetInstanceProcAddr)GetProcAddress(InterposerLibHandle, "vkGetInstanceProcAddr"));
#endif
	}
	else
	{
		volkInitialize();
	}

	VkApplicationInfo ApplicationInfo = {};

	ApplicationInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	ApplicationInfo.pApplicationName = InParams.ApplicationName;
	ApplicationInfo.applicationVersion = 1;
	ApplicationInfo.pEngineName = nullptr;
	ApplicationInfo.engineVersion = 1;
	ApplicationInfo.apiVersion = VK_HEADER_VERSION_COMPLETE;

	mm::InlineVector<const char*, 16> InstanceExtensions;

	InstanceExtensions.Add(VK_KHR_SURFACE_EXTENSION_NAME);
	InstanceExtensions.Add(VK_KHR_WIN32_SURFACE_EXTENSION_NAME);
	InstanceExtensions.Add(VK_EXT_SWAPCHAIN_COLOR_SPACE_EXTENSION_NAME);
#if GRLIB_PROFILE
	InstanceExtensions.Add(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
#endif

	mm::InlineVector<VkExtensionProperties, 256> InstanceExtensionProperties;
	uint32 InstanceExtensionPropertyCount = 0;

	vkEnumerateInstanceExtensionProperties(nullptr, &InstanceExtensionPropertyCount, nullptr);

	InstanceExtensionPropertyCount = mm::Math::Min(InstanceExtensionPropertyCount, InstanceExtensionProperties.GetCapacity());
	InstanceExtensionProperties.Resize(InstanceExtensionPropertyCount);

	vkEnumerateInstanceExtensionProperties(nullptr, &InstanceExtensionPropertyCount, InstanceExtensionProperties.GetData());

	for (uint32 i = 0; i < InstanceExtensions.GetSize(); ++i)
	{
		MM_ASSERT(InstanceExtensionProperties.ContainsWhere([InstanceExtension = InstanceExtensions[i]](const VkExtensionProperties& IterExtensionProperties)
		{
			return mm::String::Equals(InstanceExtension, IterExtensionProperties.extensionName);
		}));
	}

	VkInstanceCreateInfo InstanceCreateInfo = {};

	InstanceCreateInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	InstanceCreateInfo.pApplicationInfo = &ApplicationInfo;
	InstanceCreateInfo.enabledExtensionCount = InstanceExtensions.GetSize();
	InstanceCreateInfo.ppEnabledExtensionNames = InstanceExtensions.GetData();

	vkCreateInstance(&InstanceCreateInfo, nullptr, &InstanceVk);

	volkLoadInstanceOnly(InstanceVk);

#if GRLIB_PROFILE
	VkDebugUtilsMessengerCreateInfoEXT DebugUtilsMessengerCreateInfo = {};

	DebugUtilsMessengerCreateInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
	DebugUtilsMessengerCreateInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
	DebugUtilsMessengerCreateInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
	DebugUtilsMessengerCreateInfo.pfnUserCallback = DebugCallbackVk;

	vkCreateDebugUtilsMessengerEXT(InstanceVk, &DebugUtilsMessengerCreateInfo, nullptr, &DebugMessengerVk);
#endif

	mm::InlineVector<VkPhysicalDevice, 16> PhysicalDevices;
	uint32 PhysicalDeviceCount = 0;

	vkEnumeratePhysicalDevices(InstanceVk, &PhysicalDeviceCount, nullptr);

	PhysicalDeviceCount = mm::Math::Min(PhysicalDeviceCount, PhysicalDevices.GetCapacity());
	PhysicalDevices.Resize(PhysicalDeviceCount);

	vkEnumeratePhysicalDevices(InstanceVk, &PhysicalDeviceCount, PhysicalDevices.GetData());

#define CHECK_DESCRIPTOR(descriptor, type, vktype) \
	type descriptor = {}; \
	descriptor.sType = vktype; \
	FeatureChecker.AddDescriptor(descriptor, #descriptor)

#define CHECK_FEATURE(descriptor, field) \
	descriptor.field = VK_TRUE; \
	FeatureChecker.AddField(&descriptor.field, #field)

	VulkanFeatureChecker FeatureChecker;

	CHECK_DESCRIPTOR(PhysicalDeviceFeatures, VkPhysicalDeviceFeatures2, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.depthClamp);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.fillModeNonSolid);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.fragmentStoresAndAtomics);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.geometryShader);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.imageCubeArray);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.independentBlend);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.logicOp);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.occlusionQueryPrecise);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.samplerAnisotropy);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.shaderImageGatherExtended);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.shaderInt16);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.shaderInt64);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.shaderStorageImageReadWithoutFormat);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.shaderStorageImageWriteWithoutFormat);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.sparseBinding);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.sparseResidencyImage2D);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.textureCompressionBC);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.vertexPipelineStoresAndAtomics);
	CHECK_FEATURE(PhysicalDeviceFeatures, features.wideLines);

	CHECK_DESCRIPTOR(Vulkan12Features, VkPhysicalDeviceVulkan12Features, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES);
	CHECK_FEATURE(Vulkan12Features, bufferDeviceAddress);

	CHECK_FEATURE(Vulkan12Features, vulkanMemoryModel);
	CHECK_FEATURE(Vulkan12Features, vulkanMemoryModelDeviceScope);

	CHECK_DESCRIPTOR(Vulkan13Features, VkPhysicalDeviceVulkan13Features, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES);
	CHECK_FEATURE(Vulkan13Features, shaderDemoteToHelperInvocation);
	CHECK_FEATURE(Vulkan13Features, dynamicRendering);
	CHECK_FEATURE(Vulkan13Features, synchronization2);

	if (IsStreamlineEnable())
	{
		CHECK_FEATURE(Vulkan13Features, privateData);
	}

	CHECK_DESCRIPTOR(Vulkan14Features, VkPhysicalDeviceVulkan14Features, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES);
	CHECK_FEATURE(Vulkan14Features, dynamicRenderingLocalRead);
	CHECK_FEATURE(Vulkan14Features, indexTypeUint8);
	CHECK_FEATURE(Vulkan14Features, pushDescriptor);
	CHECK_FEATURE(Vulkan14Features, maintenance5);
	CHECK_FEATURE(Vulkan14Features, maintenance6);

	CHECK_DESCRIPTOR(DeviceAddressCommandsFeatures, VkPhysicalDeviceDeviceAddressCommandsFeaturesKHR, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEVICE_ADDRESS_COMMANDS_FEATURES_KHR);
	CHECK_FEATURE(DeviceAddressCommandsFeatures, deviceAddressCommands);

	CHECK_DESCRIPTOR(ShaderObjectFeatures, VkPhysicalDeviceShaderObjectFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT);
	CHECK_FEATURE(ShaderObjectFeatures, shaderObject);

	CHECK_DESCRIPTOR(DescriptorHeapFeatures, VkPhysicalDeviceDescriptorHeapFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT);
	CHECK_FEATURE(DescriptorHeapFeatures, descriptorHeap);

	CHECK_DESCRIPTOR(LegacyVertexAttributeFeatures, VkPhysicalDeviceLegacyVertexAttributesFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_LEGACY_VERTEX_ATTRIBUTES_FEATURES_EXT);
	CHECK_FEATURE(LegacyVertexAttributeFeatures, legacyVertexAttributes);

#ifndef SWITCH2_EDITION
	CHECK_DESCRIPTOR(TransformFeedbackFeatures, VkPhysicalDeviceTransformFeedbackFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_FEATURES_EXT);
	CHECK_FEATURE(TransformFeedbackFeatures, transformFeedback);
#endif

	CHECK_DESCRIPTOR(ColorWriteEnableFeatures, VkPhysicalDeviceColorWriteEnableFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COLOR_WRITE_ENABLE_FEATURES_EXT);
	CHECK_FEATURE(ColorWriteEnableFeatures, colorWriteEnable);

	CHECK_DESCRIPTOR(ExtendedDynamicState3Features, VkPhysicalDeviceExtendedDynamicState3FeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3AlphaToCoverageEnable);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3ColorBlendEnable);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3ColorBlendEquation);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3DepthClampEnable);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3DepthClipNegativeOneToOne);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3ColorWriteMask);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3LogicOpEnable);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3PolygonMode);
	CHECK_FEATURE(ExtendedDynamicState3Features, extendedDynamicState3SampleMask);

	CHECK_DESCRIPTOR(VertexInputDynamicStateFeatures, VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_INPUT_DYNAMIC_STATE_FEATURES_EXT);
	CHECK_FEATURE(VertexInputDynamicStateFeatures, vertexInputDynamicState);

	CHECK_DESCRIPTOR(CustomBorderColorFeatures, VkPhysicalDeviceCustomBorderColorFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CUSTOM_BORDER_COLOR_FEATURES_EXT);
	CHECK_FEATURE(CustomBorderColorFeatures, customBorderColors);
	CHECK_FEATURE(CustomBorderColorFeatures, customBorderColorWithoutFormat);

	CHECK_DESCRIPTOR(DepthClipControlFeatures, VkPhysicalDeviceDepthClipControlFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DEPTH_CLIP_CONTROL_FEATURES_EXT);
	CHECK_FEATURE(DepthClipControlFeatures, depthClipControl);

	CHECK_DESCRIPTOR(ConditionalRenderingFeatures, VkPhysicalDeviceConditionalRenderingFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_CONDITIONAL_RENDERING_FEATURES_EXT);
	CHECK_FEATURE(ConditionalRenderingFeatures, conditionalRendering);

	CHECK_DESCRIPTOR(MemoryPriorityFeatures, VkPhysicalDeviceMemoryPriorityFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PRIORITY_FEATURES_EXT);
	CHECK_FEATURE(MemoryPriorityFeatures, memoryPriority);

	CHECK_DESCRIPTOR(PageableDeviceLocalMemoryFeatures, VkPhysicalDevicePageableDeviceLocalMemoryFeaturesEXT, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PAGEABLE_DEVICE_LOCAL_MEMORY_FEATURES_EXT);
	CHECK_FEATURE(PageableDeviceLocalMemoryFeatures, pageableDeviceLocalMemory);

	mm::InlineVector<uint32, 16> PhysicalDeviceScores;

	PhysicalDeviceScores.Resize(PhysicalDeviceCount);

	for (uint32 i = 0; i < PhysicalDeviceCount; ++i)
	{
		PhysicalDeviceScores[i] = 0;

		if (not FeatureChecker.Check(PhysicalDevices[i], nullptr))
		{
			continue;
		}

		VkPhysicalDeviceProperties PhysicalDeviceProperties;

		vkGetPhysicalDeviceProperties(PhysicalDevices[i], &PhysicalDeviceProperties);

		if (PhysicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
		{
			PhysicalDeviceScores[i] += 10000000;
		}

		PhysicalDeviceScores[i] += PhysicalDeviceProperties.limits.maxImageDimension2D;
	}

	uint32 BestScore = 0;

	for (uint32 i = 0; i < PhysicalDeviceCount; ++i)
	{
		if (PhysicalDeviceScores[i] > BestScore)
		{
			BestScore = PhysicalDeviceScores[i];

			PhysicalDeviceVk = PhysicalDevices[i];
		}
	}

	if (BestScore == 0)
	{
		mm::InlineString<8192> Text;

		Text.Append("No compatible Vulkan adapters found\n");

		for (uint32 i = 0; i < PhysicalDeviceCount; ++i)
		{
			mm::InlineVector<const char*, 256> MissingFeatures;

			FeatureChecker.Check(PhysicalDevices[i], &MissingFeatures);

			VkPhysicalDeviceProperties PhysicalDeviceProperties;

			vkGetPhysicalDeviceProperties(PhysicalDevices[i], &PhysicalDeviceProperties);

			Text.Append(PhysicalDeviceProperties.deviceName);
			Text.Append(": missing ");

			for (uint32 j = 0; j < MissingFeatures.GetSize(); ++j)
			{
				Text.Append(MissingFeatures[j]);

				if (j != MissingFeatures.GetSize() - 1)
				{
					Text.Append(", ");
				}
			}
		}

		MessageBoxA(nullptr, Text, "Error", MB_OK | MB_ICONERROR);
		TerminateProcess(GetCurrentProcess(), 1);

		return;
	}

	mm::InlineVector<const char*, 32> DeviceExtensions;

	DeviceExtensions.Add(VK_KHR_SWAPCHAIN_EXTENSION_NAME);
	DeviceExtensions.Add(VK_KHR_DEVICE_ADDRESS_COMMANDS_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_SHADER_OBJECT_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_LEGACY_VERTEX_ATTRIBUTES_EXTENSION_NAME);
#ifndef SWITCH2_EDITION
	DeviceExtensions.Add(VK_EXT_TRANSFORM_FEEDBACK_EXTENSION_NAME);
#endif
	DeviceExtensions.Add(VK_EXT_COLOR_WRITE_ENABLE_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_VERTEX_INPUT_DYNAMIC_STATE_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_CUSTOM_BORDER_COLOR_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_DEPTH_CLIP_CONTROL_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_CONDITIONAL_RENDERING_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_MEMORY_PRIORITY_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_PAGEABLE_DEVICE_LOCAL_MEMORY_EXTENSION_NAME);
	DeviceExtensions.Add(VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME);

	mm::InlineVector<VkExtensionProperties, 256> DeviceExtensionProperties;
	uint32 DeviceExtensionPropertyCount = 0;

	vkEnumerateDeviceExtensionProperties(PhysicalDeviceVk, nullptr, &DeviceExtensionPropertyCount, nullptr);

	DeviceExtensionPropertyCount = mm::Math::Min(DeviceExtensionPropertyCount, DeviceExtensionProperties.GetCapacity());
	DeviceExtensionProperties.Resize(DeviceExtensionPropertyCount);

	vkEnumerateDeviceExtensionProperties(PhysicalDeviceVk, nullptr, &DeviceExtensionPropertyCount, DeviceExtensionProperties.GetData());

	for (uint32 i = 0; i < DeviceExtensions.GetSize(); ++i)
	{
		MM_ASSERT(DeviceExtensionProperties.ContainsWhere([DeviceExtension = DeviceExtensions[i]](const VkExtensionProperties& IterExtensionProperties)
		{
			return mm::String::Equals(DeviceExtension, IterExtensionProperties.extensionName);
		}));
	}

#if GRLIB_FIDELITYFX
	VkPhysicalDeviceVulkan11Features Vulkan11Features = {};
	VkPhysicalDeviceCooperativeMatrixFeaturesKHR CooperativeMatrixFeatures = {};
	VkPhysicalDeviceShaderFloat8FeaturesEXT ShaderFloat8Features = {};
	VkPhysicalDeviceComputeShaderDerivativesFeaturesKHR ComputeShaderDerivativesFeatures = {};
	VkPhysicalDeviceShaderImageAtomicInt64FeaturesEXT ShaderImageAtomicInt64Features = {};

	if (IsFidelityFXEnable() and not IsSupportFidelityFX(PhysicalDeviceVk))
	{
		mm::Log::Warning("FFX", "The graphics card doesn't support FidelityFX");

		bFidelityFXEnable = false;
	}

	if (IsFidelityFXEnable())
	{
		VkPhysicalDeviceFeatures2 AvailableFeatures = {};
		VkPhysicalDeviceVulkan12Features AvailableVulkan12Features = {};
		VkPhysicalDeviceVulkan13Features AvailableVulkan13Features = {};

		AvailableFeatures.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
		AvailableFeatures.pNext = &AvailableVulkan12Features;
		AvailableVulkan12Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
		AvailableVulkan12Features.pNext = &AvailableVulkan13Features;
		AvailableVulkan13Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
		AvailableVulkan13Features.pNext = &Vulkan11Features;
		Vulkan11Features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;

		VkBaseOutStructure* LastDescriptor = mm::PtrCast<VkBaseOutStructure>(&Vulkan11Features);

		auto AddOptionalExtension = [&](const char* InExtension, void* InDescriptor, VkStructureType InType)
		{
			bool bSupport = DeviceExtensionProperties.ContainsWhere([InExtension](const VkExtensionProperties& IterExtensionProperties)
			{
				return mm::String::Equals(InExtension, IterExtensionProperties.extensionName);
			});

			if (bSupport)
			{
				VkBaseOutStructure* Descriptor = mm::Cast<VkBaseOutStructure>(InDescriptor);

				Descriptor->sType = InType;
				LastDescriptor->pNext = Descriptor;
				LastDescriptor = Descriptor;

				DeviceExtensions.Add(InExtension);
			}
		};

		AddOptionalExtension(VK_KHR_COOPERATIVE_MATRIX_EXTENSION_NAME, &CooperativeMatrixFeatures, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COOPERATIVE_MATRIX_FEATURES_KHR);
		AddOptionalExtension(VK_EXT_SHADER_FLOAT8_EXTENSION_NAME, &ShaderFloat8Features, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_FLOAT8_FEATURES_EXT);
		AddOptionalExtension(VK_KHR_COMPUTE_SHADER_DERIVATIVES_EXTENSION_NAME, &ComputeShaderDerivativesFeatures, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_COMPUTE_SHADER_DERIVATIVES_FEATURES_KHR);
		AddOptionalExtension(VK_EXT_SHADER_IMAGE_ATOMIC_INT64_EXTENSION_NAME, &ShaderImageAtomicInt64Features, VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_IMAGE_ATOMIC_INT64_FEATURES_EXT);

		vkGetPhysicalDeviceFeatures2(PhysicalDeviceVk, &AvailableFeatures);

		AvailableVulkan12Features.pNext = Vulkan12Features.pNext;
		Vulkan12Features = AvailableVulkan12Features;
		Vulkan13Features.computeFullSubgroups = AvailableVulkan13Features.computeFullSubgroups;
		Vulkan13Features.maintenance4 = AvailableVulkan13Features.maintenance4;
		Vulkan13Features.shaderIntegerDotProduct = AvailableVulkan13Features.shaderIntegerDotProduct;
		Vulkan13Features.subgroupSizeControl = AvailableVulkan13Features.subgroupSizeControl;
		PhysicalDeviceFeatures.features.shaderStorageImageExtendedFormats = AvailableFeatures.features.shaderStorageImageExtendedFormats;

		LastDescriptor->pNext = mm::Cast<VkBaseOutStructure>(PhysicalDeviceFeatures.pNext);
		PhysicalDeviceFeatures.pNext = &Vulkan11Features;
	}
#endif

	mm::InlineVector<VkQueueFamilyProperties, 256> QueueFamilyProperties;
	uint32 QueueFamilyPropertyCount = 0;

	vkGetPhysicalDeviceQueueFamilyProperties(PhysicalDeviceVk, &QueueFamilyPropertyCount, nullptr);

	QueueFamilyPropertyCount = mm::Math::Min(QueueFamilyPropertyCount, QueueFamilyProperties.GetCapacity());
	QueueFamilyProperties.Resize(QueueFamilyPropertyCount);

	vkGetPhysicalDeviceQueueFamilyProperties(PhysicalDeviceVk, &QueueFamilyPropertyCount, QueueFamilyProperties.GetData());

	for (uint32 i = 0; i < QueueFamilyPropertyCount; ++i)
	{
		if (QueueFamilyProperties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
		{
			GraphicsQueueFamilyIndex = i;

			break;
		}
	}

	static constexpr float QueuePriorities[] = { 1.0f, 1.0f, 1.0f };

	mm::InlineVector<VkDeviceQueueCreateInfo, 3> QueueCreateInfos;

	auto AddQueue = [&](uint32 InFamilyIndex) -> uint32
	{
		QueueFamilyProperties[InFamilyIndex].queueCount--;

		for (VkDeviceQueueCreateInfo& QueueCreateInfo : QueueCreateInfos)
		{
			if (QueueCreateInfo.queueFamilyIndex == InFamilyIndex)
			{
				return QueueCreateInfo.queueCount++;
			}
		}

		VkDeviceQueueCreateInfo QueueCreateInfo = {};

		QueueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
		QueueCreateInfo.flags = 0;
		QueueCreateInfo.queueFamilyIndex = InFamilyIndex;
		QueueCreateInfo.queueCount = 1;
		QueueCreateInfo.pQueuePriorities = QueuePriorities;

		QueueCreateInfos.Add(QueueCreateInfo);

		return 0;
	};

	AddQueue(GraphicsQueueFamilyIndex);

#if GRLIB_STREAMLINE
	if (IsStreamlineEnable())
	{
		sl::AdapterInfo AdapterInfoSl;

		AdapterInfoSl.vkPhysicalDevice = PhysicalDeviceVk;

		bSupportFrameGenerationDLSS = slIsFeatureSupported(sl::kFeatureDLSS_G, AdapterInfoSl) == sl::Result::eOk;
	}
#endif

#if GRLIB_FIDELITYFX
	mm::InlineVector<VkDeviceQueueCreateInfo, 3> BaseQueueCreateInfos = QueueCreateInfos;
	uint32 PresentQueueIndex = 0;
	uint32 ImageAcquireQueueIndex = 0;

	if (IsFidelityFXEnable())
	{
		PresentQueueFamilyIndex = FindQueueFamily(PhysicalDeviceVk, QueueFamilyProperties, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT, 0, true);

		if (PresentQueueFamilyIndex == NO_INDEX)
		{
			PresentQueueFamilyIndex = FindQueueFamily(PhysicalDeviceVk, QueueFamilyProperties, VK_QUEUE_COMPUTE_BIT, 0, true);
		}

		if (PresentQueueFamilyIndex == NO_INDEX)
		{
			PresentQueueFamilyIndex = FindQueueFamily(PhysicalDeviceVk, QueueFamilyProperties, VK_QUEUE_TRANSFER_BIT, 0, true);
		}

		if (PresentQueueFamilyIndex != NO_INDEX)
		{
			PresentQueueIndex = AddQueue(PresentQueueFamilyIndex);

			ImageAcquireQueueFamilyIndex = FindQueueFamily(PhysicalDeviceVk, QueueFamilyProperties, 0, VK_QUEUE_GRAPHICS_BIT | VK_QUEUE_COMPUTE_BIT, false);

			if (ImageAcquireQueueFamilyIndex == NO_INDEX)
			{
				ImageAcquireQueueFamilyIndex = FindQueueFamily(PhysicalDeviceVk, QueueFamilyProperties, 0, VK_QUEUE_GRAPHICS_BIT, false);
			}

			if (ImageAcquireQueueFamilyIndex == NO_INDEX)
			{
				ImageAcquireQueueFamilyIndex = FindQueueFamily(PhysicalDeviceVk, QueueFamilyProperties, 0, 0, false);
			}

			if (ImageAcquireQueueFamilyIndex != NO_INDEX)
			{
				ImageAcquireQueueIndex = AddQueue(ImageAcquireQueueFamilyIndex);
			}
		}

		if (ImageAcquireQueueFamilyIndex != NO_INDEX)
		{
			bSupportFrameGenerationFSR = true;
		}
		else
		{
			mm::Log::Warning("FFX", "The graphics card has not enough queues for frame generation");
		}
	}
#endif

	if (IsSupportFrameGeneration(InParams.FrameGenerationMethod))
	{
		FrameGenerationMethod = InParams.FrameGenerationMethod;
	}

#if GRLIB_FIDELITYFX
	if (FrameGenerationMethod != grlib::FrameGenerationMethod_FSR)
	{
		QueueCreateInfos = BaseQueueCreateInfos;
		PresentQueueFamilyIndex = NO_INDEX;
		ImageAcquireQueueFamilyIndex = NO_INDEX;
	}
#endif

	VkDeviceCreateInfo DeviceCreateInfo = {};

	DeviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	DeviceCreateInfo.pNext = &PhysicalDeviceFeatures;
	DeviceCreateInfo.flags = 0;
	DeviceCreateInfo.queueCreateInfoCount = QueueCreateInfos.GetSize();
	DeviceCreateInfo.pQueueCreateInfos = QueueCreateInfos.GetData();
	DeviceCreateInfo.enabledExtensionCount = DeviceExtensions.GetSize();
	DeviceCreateInfo.ppEnabledExtensionNames = DeviceExtensions.GetData();

	vkCreateDevice(PhysicalDeviceVk, &DeviceCreateInfo, nullptr, &DeviceVk);

	volkLoadDevice(DeviceVk);

#if GRLIB_STREAMLINE
	if (bSupportFrameGenerationDLSS and FrameGenerationMethod != grlib::FrameGenerationMethod_DLSS)
	{
		slSetFeatureLoaded(sl::kFeatureDLSS_G, false);
	}
#endif

	VmaAllocatorCreateInfo AllocatorCreateInfo = {};

	AllocatorCreateInfo.flags = VMA_ALLOCATOR_CREATE_EXT_MEMORY_PRIORITY_BIT | VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT;
	AllocatorCreateInfo.physicalDevice = PhysicalDeviceVk;
	AllocatorCreateInfo.device = DeviceVk;
	AllocatorCreateInfo.instance = InstanceVk;
	AllocatorCreateInfo.vulkanApiVersion = VK_HEADER_VERSION_COMPLETE;

	vmaCreateAllocator(&AllocatorCreateInfo, &AllocatorVk);

	vkGetDeviceQueue(DeviceVk, GraphicsQueueFamilyIndex, 0, &GraphicsQueueVk);

#if GRLIB_FIDELITYFX
	if (ImageAcquireQueueFamilyIndex != NO_INDEX)
	{
		vkGetDeviceQueue(DeviceVk, PresentQueueFamilyIndex, PresentQueueIndex, &PresentQueueVk);
		vkGetDeviceQueue(DeviceVk, ImageAcquireQueueFamilyIndex, ImageAcquireQueueIndex, &ImageAcquireQueueVk);
	}
#endif

	grlib::PipelineVk::Initialize(InstanceVk, PhysicalDeviceVk, DeviceVk, AllocatorVk, GraphicsQueueFamilyIndex, GraphicsQueueVk);

	SystemContext = mm::New<grlib::SystemContext>(MM_TAG_ALLOC(grlib::Mem_System));
	SystemContext->Initialize();

	Display = mm::New<grlib::Display>(MM_TAG_ALLOC(grlib::Mem_System));
	Display->Initialize();

	ShaderCompiler = mm::New<grlib::ShaderCompiler>(MM_TAG_ALLOC(grlib::Mem_System));
	ShaderCompiler->Initialize(*InParams.ShaderCompiler);

	grlib::Debug::Initialize();

	if (IsStreamlineEnable())
	{
#if GRLIB_STREAMLINE
		sl::ReflexOptions ReflexOptionsSl;

		ReflexOptionsSl.mode = sl::ReflexMode::eLowLatencyWithBoost;

		slReflexSetOptions(ReflexOptionsSl);
#endif
	}
}

void grlib::Device::Finalize()
{
	vkDeviceWaitIdle(DeviceVk);

	if (IsStreamlineEnable())
	{
#if GRLIB_STREAMLINE
		slShutdown();
#endif
	}

	mm::SafeDelete(grlib::Mem_System, ShaderCompiler);
	mm::SafeDelete(grlib::Mem_System, SystemContext);
	mm::SafeDelete(grlib::Mem_System, Display);

	for (uint32 i = 0; i < 2; ++i)
	{
		mm::SafeDelete(grlib::Mem_Temp, PendingScreenshots_Dbl[i].ReadBuffer);
	}

	grlib::PipelineVk::Finalize();

	vmaDestroyAllocator(AllocatorVk);

	vkDestroyDevice(DeviceVk, nullptr);
#if GRLIB_PROFILE
	vkDestroyDebugUtilsMessengerEXT(InstanceVk, DebugMessengerVk, nullptr);
#endif
	vkDestroyInstance(InstanceVk, nullptr);

	volkFinalize();

	mm::SafeDeleteMemSection(grlib::Mem_Temp);
	mm::SafeDeleteMemSection(grlib::Mem_Shader);
	mm::SafeDeleteMemSection(grlib::Mem_System);
	mm::SafeDeleteMemSection(MemHandle);
}

void grlib::Device::Begin()
{
	Display->Begin();
	SystemContext->Begin();

	grlib::PipelineVk::Begin();

	if (IsStreamlineEnable())
	{
#if GRLIB_STREAMLINE
		slGetNewFrameToken(FrameTokenSl);
#endif
	}

	grlib::ScreenshotInfo& PendingScreenshot = PendingScreenshots_Dbl[grlib::DblNow];

	if (PendingScreenshot.ReadBuffer)
	{
		PendingScreenshot.Callback(PendingScreenshot.ReadBuffer->GetBuffer(), PendingScreenshot.Width, PendingScreenshot.Height);

		mm::SafeDelete(grlib::Mem_Temp, PendingScreenshot.ReadBuffer);
	}
}

void grlib::Device::End()
{
	Display->End();
	SystemContext->End();

	grlib::PipelineVk::End();
}

void grlib::Device::Swap()
{
	Display->Swap();
	SystemContext->Swap();

	grlib::DblPrev = grlib::DblNow;
	grlib::DblNow = 1 - grlib::DblNow;

	grlib::TriNow = (grlib::TriNow + 1) % 3;
	grlib::TriNext = (grlib::TriNow + 1) % 3;
	grlib::TriPrev = (grlib::TriNow + 2) % 3;
}

void grlib::Device::TakeScreenshot(grlib::ScreenshotCallback InCallback)
{
	if (not InCallback)
	{
		return;
	}

	grlib::ScreenshotInfo& ScreenshotInfo = PendingScreenshots_Dbl[grlib::DblNow];

	mm::SafeDelete(grlib::Mem_Temp, ScreenshotInfo.ReadBuffer);

	ScreenshotInfo.Width = Display->GetMainRenderTarget()->GetWidth();
	ScreenshotInfo.Height = Display->GetMainRenderTarget()->GetHeight();
	ScreenshotInfo.Callback = InCallback;
	ScreenshotInfo.ReadBuffer = mm::New<grlib::TextureReadBuffer>(MM_TAG_ALLOC(grlib::Mem_Temp));
	ScreenshotInfo.ReadBuffer->Initialize(ScreenshotInfo.Width * ScreenshotInfo.Height * sizeof(uint32));

	if (Display->IsHDREnable())
	{
		grlib::ColorTarget ScreenshotTarget;

		ScreenshotTarget.InitializeColorTarget(ScreenshotInfo.Width, ScreenshotInfo.Height, grlib::Format_RGBA8, grlib::TextureUsageFlag_Texture | grlib::TextureUsageFlag_Transfer | grlib::TextureUsageFlag_Copy);
		ScreenshotTarget.SetDebugName("Screenshot");

		grlib::PipelineVk::Blit(grlib::PipelineVk::GetTailCommandBuffer(), Display->GetMainRenderTarget()->GetImageVk(), ScreenshotInfo.Width, ScreenshotInfo.Height, ScreenshotTarget.GetImageVk(), ScreenshotInfo.Width, ScreenshotInfo.Height);

		ScreenshotInfo.ReadBuffer->Read(&ScreenshotTarget, 0, 0);
	}
	else
	{
		ScreenshotInfo.ReadBuffer->Read(Display->GetMainRenderTarget(), 0, 0);
	}
}

::HINSTANCE grlib::Device::GetInstanceHandle()
{
	return InstanceHandle;
}

::HWND grlib::Device::GetWindowHandle()
{
	return WindowHandle;
}

#if GRLIB_STREAMLINE
const sl::FrameToken& grlib::Device::GetStreamlineFrameToken() const
{
	return *FrameTokenSl;
}
#endif

#if GRLIB_FIDELITYFX
VkQueue grlib::Device::GetPresentQueueVk() const
{
	return PresentQueueVk;
}

VkQueue grlib::Device::GetImageAcquireQueueVk() const
{
	return ImageAcquireQueueVk;
}

uint32 grlib::Device::GetPresentQueueFamilyIndex() const
{
	return PresentQueueFamilyIndex;
}

uint32 grlib::Device::GetImageAcquireQueueFamilyIndex() const
{
	return ImageAcquireQueueFamilyIndex;
}
#endif

grlib::FrameGenerationMethod grlib::Device::GetFrameGenerationMethod() const
{
	return FrameGenerationMethod;
}

bool grlib::Device::IsSupportFrameGeneration(grlib::FrameGenerationMethod InMethod) const
{
	switch (InMethod)
	{
		case grlib::FrameGenerationMethod_DLSS:
			return bSupportFrameGenerationDLSS;
		case grlib::FrameGenerationMethod_FSR:
			return bSupportFrameGenerationFSR;
	}

	return true;
}
