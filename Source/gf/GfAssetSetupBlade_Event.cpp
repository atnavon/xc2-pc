#include "GfAssetSetupBlade_Event.h"

#include "GfAssetCommon.h"
#include "GfDataBlade.h"
#include "GfGameUtil.h"

const char* GfAssetSetupBlade_Event::GetAssetCategoryName()
{
	return "Evt";
}

const char* GfAssetSetupBlade_Event::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* Path = GfGameUtil::GetBladeModel(ObjId, not bUseHood);

	if (mm::String::IsNullOrEmpty(Path))
	{
		return nullptr;
	}

	return Path;
}

const char* GfAssetSetupBlade_Event::GetArchiveFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetArchiveFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* FileName = GfGameUtil::GetBladeModel(ObjId, not bUseHood);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupBlade_Event::GetRetargetMotionFileName(GfAssetType InType)
{
	if (InType != GetAssetTypeMot())
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* FileName = GfGameUtil::GetBladeMotion(ObjId, not bUseHood);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupBlade_Event::GetEventMotionFileName(GfAssetType InType)
{
	if (InType != GetAssetTypeEventMot())
	{
		return nullptr;
	}

	GfAssetResourceRef* ResourceRef = GetResourceRef(GetEventMotionFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* FileName = GfGameUtil::GetBladeMotion(ObjId, not bUseHood);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupBlade_Event::GetEventSoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	const char* FileName = GfDataBlade::GetMotionResourceName(ObjId);

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

uint32 GfAssetSetupBlade_Event::GetEventMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion_Event;
}

uint32 GfAssetSetupBlade_Event::GetEventSoundAnimFileIndex()
{
	return GfAssetFileIndex_Pc_SoundAnim_Event;
}

const char* GfAssetSetupBlade_Event::GetEventPath()
{
	return "/event/mot/";
}
