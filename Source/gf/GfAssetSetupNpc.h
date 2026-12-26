#pragma once

#include "gf.h"

#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupNpc : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupNpc, GfAssetSetup);

	GfAssetSetupNpc();
	virtual ~GfAssetSetupNpc() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetMotionFileName(GfAssetType InType) override;
	virtual const char* GetRetargetMotionFileName(GfAssetType InType) override;
	virtual const char* GetEventMotionFileName(GfAssetType InType) override;
	virtual const char* GetEffectPointFileName(GfAssetType InType) override;
	virtual const char* GetEffectAnimFileName(GfAssetType InType) override;
	virtual const char* GetEffectFileName(GfAssetType InType) override;
	virtual const char* GetSoundAnimFileName(GfAssetType InType) override;
	virtual uint32 GetModelFileIndex() override;
	virtual uint32 GetArchiveFileIndex() override;
	virtual uint32 GetMotionFileIndex() override;
	virtual uint32 GetRetargetMotionFileIndex() override;
	virtual uint32 GetEventMotionFileIndex() override;
	virtual uint32 GetEffectPointFileIndex() override;
	virtual uint32 GetEffectAnimFileIndex() override;
	virtual uint32 GetEffectFileIndex() override;
	virtual uint32 GetSoundAnimFileIndex() override;
	virtual const char* GetPath() override;
	virtual const char* GetEventPath() override;
	virtual GfAssetType GetAssetType() const override;
	virtual GfAssetType GetMotionAssetType() const;
	virtual GfAssetType GetArchiveAssetType() const;
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsNpc& InParams);
	GfFootstepType GetFootstepType() const;
};

MM_NAMESPACE_END()
