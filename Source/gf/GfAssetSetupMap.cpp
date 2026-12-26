#include "GfAssetSetupMap.h"

#include "GfAssetFiles.h"
#include "GfAssetManager.h"
#include "GfAssetPack.h"
#include "GfDataMap.h"
#include "GfObjSetupMap.h"

#include "mm/Path.h"

GfAssetSetupMap::GfAssetSetupMap()
{
}

GfAssetSetupMap::~GfAssetSetupMap()
{
}

const char* GfAssetSetupMap::GetModelFileName(GfAssetType InType)
{
	GfAssetResourceRef* ResourceRef = GetResourceRef(GetModelFileIndex());

	if (ResourceRef)
	{
		return ResourceRef->Path;
	}

	const char* FileName;

	if (bMap)
	{
		FileName = GfDataMap::GetMapResourceNameByMapId(ObjId);
	}
	else
	{
		FileName = GfDataMap::GetMapResourceName(ObjId);
	}

	if (mm::String::IsNullOrEmpty(FileName))
	{
		return nullptr;
	}

	return FileName;
}

const char* GfAssetSetupMap::GetEffectFileName(GfAssetType InType)
{
	EffectFileName = GetModelFileName(InType);

	mm::Path::RemovePath(EffectFileName);

	if (EffectFileName.IsEmpty())
	{
		return nullptr;
	}

	if (EffectFileName.EndsWith('a'))
	{
		EffectFileName.Remove(EffectFileName.GetLength() - 1, 1);
	}

	EffectFileName.Append("_pack");

	return EffectFileName;
}

uint32 GfAssetSetupMap::GetModelFileIndex()
{
	return GfAssetFileIndex_Map_Model;
}

uint32 GfAssetSetupMap::GetEffectFileIndex()
{
	return GfAssetFileIndex_Map_Effect;
}

const char* GfAssetSetupMap::GetPath()
{
	return "/map/";
}

GfAssetType GfAssetSetupMap::GetAssetType() const
{
	return GfAssetType_Map;
}

void GfAssetSetupMap::RequestCoreResource(GfAssetPack* InAssetPack, GfAssetHandle InAssetHandle, GfAssetType InType)
{
	if (not InAssetPack)
	{
		return;
	}

	if (const char* ModelFileName = GetModelFileName(GetAssetType()))
	{
		if (not SetupResourceRef(InAssetPack, GetModelFileIndex(), ModelFileName))
		{
			InAssetPack->AddResource(GetModelFileIndex(), "%s%s.wismhd", GetPath(), ModelFileName);
		}
	}

	if (const char* ColiFileName = GetColiFileName(GetAssetType()))
	{
		if (not SetupResourceRef(InAssetPack, GetColiFileIndex(), ColiFileName))
		{
			InAssetPack->AddResource(GetColiFileIndex(), "%s%s.wiidcm", GetPath(), ColiFileName);
		}
	}

	if (const char* NaviFileName = GetNaviFileName(GetAssetType()))
	{
		if (not SetupResourceRef(InAssetPack, GetNaviFileIndex(), NaviFileName))
		{
			InAssetPack->AddResource(GetNaviFileIndex(), "%s%s.winvhe", GetPath(), NaviFileName);
		}
	}

	if (const char* EffectFileName = GetEffectFileName(GetAssetType()))
	{
		if (not SetupResourceRef(InAssetPack, GetEffectFileIndex(), EffectFileName))
		{
			InAssetPack->AddResource(GetEffectFileIndex(), "/effect/ma/%s.wiefb", EffectFileName);
		}
	}
}

const char* GfAssetSetupMap::GetColiFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

uint32 GfAssetSetupMap::GetColiFileIndex()
{
	return GfAssetFileIndex_Map_Coli;
}

const char* GfAssetSetupMap::GetNaviFileName(GfAssetType InType)
{
	return GetModelFileName(InType);
}

uint32 GfAssetSetupMap::GetNaviFileIndex()
{
	return GfAssetFileIndex_Map_Navi;
}

void GfAssetSetupMap::Initialize(GfAssetHandle InAssetHandle, const GfObjParamsMap& InParams)
{
	SetupParams(InAssetHandle, InParams);

	bMap = InParams.bMap;

	if (not CheckValidResource())
	{
		return;
	}

	GfAssetFilesInfo FilesInfo;

	FilesInfo.Setup(AssetHandle, ObjParams->Priority);
	FilesInfo.SetAssetType(GetAssetType());
	FilesInfo.SetAssetName(GetModelFileName(FilesInfo.AssetType));

	GfAssetPack* CoreAssetPack = GfAssetManager::CreateAssetPack(FilesInfo);

	RequestCoreResource(CoreAssetPack, AssetHandle, FilesInfo.AssetType);
}
