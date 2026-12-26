#pragma once

#include "gf.h"

#include "GfAssetFiles.h"

#include "mm/InlineVector.h"
#include "mm/RefObj.h"

MM_NAMESPACE(gf)

struct GfAssetResourceInfo
{
	GfAssetResource* Resource = nullptr;
	uint32 FileIndex = NO_INDEX;
};

class GfAssetPack : public mm::RefObj
{
public:
	static GfAssetPack* Create(const GfAssetFilesInfo& InFilesInfo);
	static uint64 CalcHash(const char* InName, GfAssetType InType);

	explicit GfAssetPack(const GfAssetFilesInfo& InFilesInfo);
	virtual ~GfAssetPack() override;
	void AddUse();
	void RemoveUse();
	void UpdateCacheCounter();
	void LockEnterResources();
	void AddResource(uint32 InFileIndex, GfAssetResource* InResource);
	void AddResource(uint32 InFileIndex, const char* InFormat, ...);
	void AddSoundResource(uint32 InFileIndex, const char* InFormat, ...);
	void ReleaseResources();
	void ReleaseSlotHandle();
	void ReleaseEmptySlot();
	bool ReleaseRefResource(void* InAddress);
	void LoadStart(mm::MemHandle InMemHandle);
	bool ChangeBackupAssetType();
	void SetupStreamObj();
	void CreateSoundPack();
	void DestroySoundPack();
	void SetTimeout();
	void SetFullResource(bool bInFull);
	void SetSlotCount(uint32 InCount);
	void SetSlotHandle(GfSlotHandle InSlotHandle);
	void SetForceDestroy();
	bool IsForceDestroy() const;
	bool IsNoCache() const;
	bool IsNeedLoad() const;
	bool IsLoaded() const;
	bool IsCached();
	bool IsFullResource() const;
	bool IsExistReferenceMemory() const;
	bool IsExistSameAsset(GfAssetPack* InPack) const;
	uint32 GetUseCount() const;
	uint32 GetPriority() const;
	uint64 GetHash() const;
	GfSlotHandle GetSlotHandle() const;
	GfAssetFiles& GetAssetFiles();
	const char* GetAssetName() const;
	GfAssetType GetAssetType() const;
	GfAssetResource* GetResource(uint32 InFileIndex) const;
	GfAssetResource* GetResource(const char* InPath) const;
	bool IsExistResourceName(const char* InFileName) const;
	bool GetResourcePathsByExtension(mm::InlineVector<const char*, 128>& OutPaths, const char* InExtension);
	uint32 GetNeedLoadFileSize(uint32 InBlockSize) const;
	void SetRetargetSkeletonName(const char* InName);
	const char* GetRetargetSkeletonName() const;
	fw::SoundPack* GetSoundPack() const;

private:
	uint32 UseCount = 0;
	uint32 CacheFrameCounter = 0;
	uint32 Priority = 0;
	uint32 SoundFileIndex = NO_INDEX;
	uint32 SoundPackRefCount = 0;
	uint64 Hash = 0;
	uint32 SlotCount = 0;
	bool bLockEnterResources = false;
	bool bForceDestroy = false;
	bool bNoCache = false;
	bool bTimeout = false;
	bool bFullResource = false;
	GfSlotHandle SlotHandle;
	GfAssetFiles AssetFiles;
	mm::InlineVector<GfAssetResourceInfo, 16> ResourceInfos;
	mm::InlineQueue<GfAssetType, 4> BackupAssetTypes;
	fw::SoundPack* SoundPack = nullptr;
	mm::Str32 RetargetSkeletonName;
};

MM_NAMESPACE_END()
