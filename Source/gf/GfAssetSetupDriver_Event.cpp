#include "GfAssetSetupDriver_Event.h"

#include "GfAssetCommon.h"
#include "GfDataDriver.h"
#include "GfObjSetupDriver.h"

const char* GfAssetSetupDriver_Event::GetAssetCategoryName()
{
	return "Evt";
}

const char* GfAssetSetupDriver_Event::GetEventMotionFileName(GfAssetType InType)
{
	if (InType != GetEventMotionAssetType())
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetEventMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* FileName = GfDataDriver::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupDriver_Event::GetEventSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* FileName = GfDataDriver::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

uint32 GfAssetSetupDriver_Event::GetEventMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion_Event;
}

uint32 GfAssetSetupDriver_Event::GetEventSoundAnimFileIndex()
{
	return GfAssetFileIndex_Pc_SoundAnim_Event;
}

const char* GfAssetSetupDriver_Event::GetEventPath()
{
	return "/event/mot/";
}
