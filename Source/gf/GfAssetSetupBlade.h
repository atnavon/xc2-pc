#pragma once

#include "gf.h"

#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupBlade : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupBlade, GfAssetSetup);

	GfAssetSetupBlade();
	virtual ~GfAssetSetupBlade() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetRetargetMotionFileName(GfAssetType InType) override;
	virtual const char* GetEffectPointFileName(GfAssetType InType) override;
	virtual const char* GetEffectAnimFileName(GfAssetType InType) override;
	virtual const char* GetEffectFileName(GfAssetType InType) override;
	virtual const char* GetSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetArchiveFileIndex() override;
	virtual uint32 GetMotionFileIndex() override;
	virtual uint32 GetRetargetMotionFileIndex() override;
	virtual uint32 GetEffectPointFileIndex() override;
	virtual uint32 GetEffectAnimFileIndex() override;
	virtual uint32 GetEffectFileIndex() override;
	virtual uint32 GetSoundAnimFileIndex() override;
	virtual const char* GetPath() override;
	virtual GfAssetType GetAssetType() const override;
	virtual GfAssetType GetAssetTypeMot() const;
	virtual GfAssetType GetAssetTypeEventMot() const;
	virtual GfAssetType GetAssetTypeEfb() const;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsBlade& InParams);
	const char* GetWeaponTrailFileName(GfAssetType InType);
	uint32 GetWeaponTrailFileIndex();
	const char* GetSoundFileName() const;
	GfFootstepType GetFootstepType() const;

protected:
	bool bUseHood = false;
};

MM_NAMESPACE_END()
