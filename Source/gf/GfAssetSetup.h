#pragma once

#include "gf.h"

#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/RTTI.h"

MM_NAMESPACE(gf)

inline static constexpr uint32 GF_ASSET_POSTFIX_UI = 98;
inline static constexpr uint32 GF_ASSET_POSTFIX_SALVAGE = 99;

struct GfAssetResourceRef
{
	uint32 FileIndex = 0;
	uint32 Size = 0;
	void* Data = nullptr;
	mm::Str128 Path;
};

class GfAssetSetup : public mm::NoCopy
{
public:
	static bool IsBaseNoponMotionResource(const char* InResourceName);
	static bool IsBaseNoponAssetType(GfAssetType InAssetType);

	MM_RTTI(GfAssetSetup);

	GfAssetSetup();
	virtual ~GfAssetSetup();
	virtual const char* GetAssetCategoryName();
	virtual const char* GetModelFileName(GfAssetType InType);
	virtual const char* GetArchiveFileName(GfAssetType InType);
	virtual const char* GetMotionFileName(GfAssetType InType);
	virtual const char* GetRetargetMotionFileName(GfAssetType InType);
	virtual const char* GetEventMotionFileName(GfAssetType InType);
	virtual const char* GetUIMotionFileName(GfAssetType InType);
	virtual const char* GetSalvageMotionFileName(GfAssetType InType);
	virtual const char* GetEffectPointFileName(GfAssetType InType);
	virtual const char* GetEffectAnimFileName(GfAssetType InType);
	virtual const char* GetEffectFileName(GfAssetType InType);
	virtual const char* GetSoundAnimFileName(GfAssetType InType);
	virtual const char* GetEventSoundAnimFileName(GfAssetType InType);
	virtual const char* GetUISoundAnimFileName(GfAssetType InType);
	virtual const char* GetSalvageSoundAnimFileName(GfAssetType InType);
	virtual uint32 GetModelFileIndex();
	virtual uint32 GetArchiveFileIndex();
	virtual uint32 GetMotionFileIndex();
	virtual uint32 GetRetargetMotionFileIndex();
	virtual uint32 GetEventMotionFileIndex();
	virtual uint32 GetUIMotionFileIndex();
	virtual uint32 GetSalvageMotionFileIndex();
	virtual uint32 GetEffectPointFileIndex();
	virtual uint32 GetEffectAnimFileIndex();
	virtual uint32 GetEffectFileIndex();
	virtual uint32 GetSoundAnimFileIndex();
	virtual uint32 GetEventSoundAnimFileIndex();
	virtual uint32 GetUISoundAnimFileIndex();
	virtual uint32 GetSalvageSoundAnimFileIndex();
	virtual const char* GetPath();
	virtual const char* GetEventPath();
	virtual const char* GetEffectPath();
	virtual const char* GetSoundAnimPath();
	virtual const char* GetSoundPath();
	virtual void RequestCoreResource(GfAssetPack* InAssetPack, GfAssetHandle InAssetHandle, GfAssetType InAssetType);
	virtual GfAssetType GetAssetType() const;
	void SetupParams(GfAssetHandle InAssetHandle, const GfObjParams& InObjParams);
	void AddResourceRef(uint32 InFileIndex, const char* InPath, void* InData, uint32 InSize);
	bool SetupResourceRef(GfAssetPack* InAssetPack, uint32 InFileIndex, const char* InPath);
	bool CheckValidResource();
	void RequestFootstepSePack(GfAssetHandle InAssetHandle, GfFootstepType InFootstepType, uint32 InFileIndex0, uint32 InFileIndex1);
	GfAssetResourceRef* GetResourceRef(uint32 InFileIndex);
	GfAssetHandle GetAssetHandle() const;

protected:
	GfAssetHandle AssetHandle;
	uint32 ObjId = 0;
	const GfObjParams* ObjParams = nullptr;
	mm::InlineVector<GfAssetResourceRef*, 24> ResourceRefs;
};

MM_NAMESPACE_END()
