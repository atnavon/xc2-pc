#include "GfAssetSetupBlade_UI.h"

#include "GfAssetCommon.h"
#include "GfDataBlade.h"
#include "GfObjCommon.h"

const char* GfAssetSetupBlade_UI::GetUIMotionFileName(GfAssetType InType)
{
	if (InType != GetAssetTypeMot())
	{
		return nullptr;
	}

	static mm::Str128 FileName;

	FileName = mm::Str128::Format("%s_%d", GfDataBlade::GetMotionResourceName(ObjId), GF_ASSET_POSTFIX_UI);

	return FileName;
}

const char* GfAssetSetupBlade_UI::GetUISoundAnimFileName(GfAssetType InType)
{
	if (InType != GetAssetType())
	{
		return nullptr;
	}

	static mm::Str128 FileName;

	FileName = mm::Str128::Format("%s_%d", GfDataBlade::GetMotionResourceName(ObjId), GF_ASSET_POSTFIX_UI);

	return FileName;
}

uint32 GfAssetSetupBlade_UI::GetUIMotionFileIndex()
{
	return GfAssetFileIndex_Pc_Motion_UI;
}

uint32 GfAssetSetupBlade_UI::GetUISoundAnimFileIndex()
{
	return GfAssetFileIndex_Pc_SoundAnim_UI;
}

GfAssetType GfAssetSetupBlade_UI::GetAssetType() const
{
	return GfAssetType_Temp;
}

GfAssetType GfAssetSetupBlade_UI::GetAssetTypeMot() const
{
	return GfAssetType_Temp;
}

GfAssetType GfAssetSetupBlade_UI::GetAssetTypeEventMot() const
{
	return GfAssetType_Temp;
}

GfAssetType GfAssetSetupBlade_UI::GetAssetTypeEfb() const
{
	return GfAssetType_Temp;
}
