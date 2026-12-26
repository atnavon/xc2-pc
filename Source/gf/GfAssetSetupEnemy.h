#pragma once

#include "gf.h"

#include "GfAssetSetup.h"

MM_NAMESPACE(gf)

class GfAssetSetupEnemy : public GfAssetSetup
{
public:
	MM_RTTI_CHILD(GfAssetSetupEnemy, GfAssetSetup);

	GfAssetSetupEnemy();
	virtual ~GfAssetSetupEnemy() override;
	virtual const char* GetModelFileName(GfAssetType InType) override;
	virtual const char* GetArchiveFileName(GfAssetType InType) override;
	virtual const char* GetMotionFileName(GfAssetType InType) override;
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
	virtual void Initialize(GfAssetHandle InAssetHandle, const GfObjParamsEnemy& InParams);
	virtual uint32 GetAddMotionFileIndex();
	virtual GfAssetType GetMotionAssetType() const;
	virtual GfAssetType GetArchiveAssetType() const;
	GfAttribute GetAttribute(uint32 InArrangeId, uint32 InBladeId);
	const char* GetSoundFileName() const;
	GfFootstepType GetFootstepType() const;

protected:
	static const char* ReplaceEnemyModel(const char* InModelFileName, bool bInEventCutscene);

	const GfObjParamsEnemy* EnemyParams = nullptr;
};

MM_NAMESPACE_END()
