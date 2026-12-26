#include "Debug.h"

#include "PipelineVk.h"

#include "mm/CallStackManager.h"
#include "mm/InlineVector.h"

#include <Volk/volk.h>

static bool bNsightConnected;

void grlib::Debug::Initialize()
{
	mm::InlineVector<VkPhysicalDeviceToolProperties, 16> PhysicalDeviceToolProperties;
	uint32 PhysicalDeviceToolPropertyCount = 0;

	vkGetPhysicalDeviceToolProperties(grlib::PipelineVk::GetPhysicalDevice(), &PhysicalDeviceToolPropertyCount, nullptr);

	PhysicalDeviceToolPropertyCount = mm::Math::Min(PhysicalDeviceToolPropertyCount, PhysicalDeviceToolProperties.GetCapacity());
	PhysicalDeviceToolProperties.Resize(PhysicalDeviceToolPropertyCount);

	for (uint32 i = 0; i < PhysicalDeviceToolPropertyCount; ++i)
	{
		PhysicalDeviceToolProperties[i].sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TOOL_PROPERTIES;
	}

	vkGetPhysicalDeviceToolProperties(grlib::PipelineVk::GetPhysicalDevice(), &PhysicalDeviceToolPropertyCount, PhysicalDeviceToolProperties.GetData());

	for (uint32 i = 0; i < PhysicalDeviceToolPropertyCount; ++i)
	{
		if (mm::String::Equals(PhysicalDeviceToolProperties[i].name, "NVIDIA Nsight Graphics"))
		{
			bNsightConnected = true;
		}
	}
}

void grlib::Debug::PushGroup(const char* InName)
{
#if GRLIB_PROFILE
	grlib::PipelineVk::PushGroup(InName);
#endif
}

void grlib::Debug::PopGroup()
{
#if GRLIB_PROFILE
	grlib::PipelineVk::PopGroup();
#endif
}

void grlib::Debug::SetMarker(const char* InName)
{
#if GRLIB_PROFILE
	grlib::PipelineVk::SetMarker(InName);
#endif
}

bool grlib::Debug::IsNsightConnected()
{
	return bNsightConnected;
}

void grlib::Debug::SetObjectName(uint32 InTypeVk, void* InObjectVk, const char* InName)
{
#if GRLIB_PROFILE
	MM_ASSERT(InTypeVk);
	MM_ASSERT(InObjectVk);

	VkDebugUtilsObjectNameInfoEXT NameInfo = {};

	NameInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT;
	NameInfo.objectType = VkObjectType(InTypeVk);
	NameInfo.objectHandle = (uint64)InObjectVk;
	NameInfo.pObjectName = InName;

	vkSetDebugUtilsObjectNameEXT(grlib::PipelineVk::GetDevice(), &NameInfo);
#endif
}

grlib::GPUScope::GPUScope(const char* InText)
{
#if GRLIB_PROFILE
	if (not mm::String::IsNullOrEmpty(InText))
	{
		bValid = true;

		grlib::Debug::PushGroup(InText);
	}
#endif
}

grlib::GPUScope::~GPUScope()
{
#if GRLIB_PROFILE
	if (bValid)
	{
		grlib::Debug::PopGroup();
	}
#endif
}
