#pragma once

#include "gf.h"

#include "GfAssetPackInfo.h"
#include "GfSingleton.h"

#include "mm/Counter.h"
#include "mm/InlineList.h"
#include "mm/InlinePool.h"

MM_NAMESPACE(gf)

class GfAssetManager : public GfSingleton<GfAssetManager>
{
public:
	static void Clear();
	static void Update(const fw::UpdateInfo& InUpdateInfo);
	static void UpdateLoad();
	static void UpdateDestroy();
	static void UpdateCache();
	static GfAssetHandle CreateAsset(const GfObjParams& InObjInitParams);
	static void DestroyAsset(GfAssetHandle InHandle);
	static void LockEnterResources(GfAssetHandle InHandle);
	static void RequestSlotLoad(GfAssetHandle InHandle, GfAssetPack* InPack);
	static bool IsSlotRequest(GfAssetPack* InPack);
	static bool IsExistSlotData(GfSlotHandle InHandle);
	static void ReleaseSlotHandle(GfSlotHandle InHandle);
	static void ReleaseRefResource(void* InAddress);
	static void DestroyExtendResource(GfAssetHandle InHandle);
	static void DestroySlotCache(GfAssetType InAssetType);
	static GfAssetPack* CreateAssetPack(const GfAssetFilesInfo& InFilesInfo);
	static void SetObjHandle(GfAssetHandle InHandle, GfObjHandle InObjHandle);
	static GfObjHandle GetObjHandle(GfAssetHandle InHandle);
	static void SetModelResourceName(GfAssetHandle InHandle, const char* InFileName);
	static const char* GetModelResourceName(GfAssetHandle InHandle);
	static void SetMotionResourceName(GfAssetHandle InHandle, const char* InFileName);
	static const char* GetMotionResourceName(GfAssetHandle InHandle);
	static void SetExtendPacking(GfAssetHandle InHandle, GfExtendPacking* InExtendPacking);
	static GfExtendPacking* GetExtendPacking(GfAssetHandle InHandle);
	static void SetRetargetLoad(GfAssetHandle InHandle, bool bInRetargetLoad);
	static bool IsRetargetLoad(GfAssetHandle InHandle);
	static void EnableGameResource(GfAssetHandle InHandle);
	static void DisableGameResource(GfAssetHandle InHandle);
	static void SetupLoadStart(GfAssetHandle InHandle);
	static void SetupStreamObj(GfAssetHandle InHandle);
	static void LoadStart(GfAssetPack* InPack, mm::MemHandle InMemHandle);
	static bool IsLoading(GfAssetPack* InPack);
	static bool IsExistSameAsset(GfAssetPack* InPack);
	static bool IsLoaded(GfAssetHandle InHandle);
	static bool IsDestroy(GfAssetHandle InHandle);
	static bool IsExistResource(GfAssetHandle InHandle, uint32 InFileIndex);
	static bool IsExistResourceName(GfAssetHandle InHandle, const char* InFileName);
	static bool IsFullResource(GfAssetHandle InHandle);
	static bool IsSameResource(GfAssetHandle InHandle1, GfAssetHandle InHandle2);
	static uint32 GetPackInfoCount();
	static GfAssetPackInfo* GetPackInfo(GfAssetHandle InHandle);
	static GfAssetPack* GetPack(GfAssetHandle InHandle, uint32 InFileIndex);
	static GfAssetResource* GetResource(GfAssetHandle InHandle, uint32 InFileIndex);
	static GfAssetResource* GetResource(GfAssetHandle InHandle, const char* InPath);
	static bool GetResourcePathsByExtension(GfAssetHandle InHandle, mm::InlineVector<const char*, 128>& OutPaths, const char* InExtension);
	static fw::SoundPack* GetSoundPack(GfAssetHandle InHandle, uint32 InFileIndex);
	static GfSlotMapping* GetSlotMapping();
	static GfSlotHandle GetSlotHandle(GfAssetHandle InHandle);

	GfAssetManager();
	virtual ~GfAssetManager() override;

private:
	bool bFinalizing = false;
	mm::FixedCounter<uint32, 1, 0x3FFFFF> AssetHandleCounter;
	GfSlotMapping* SlotMapping = nullptr;
	mm::InlineList<GfAssetHandle, 1024> LoadedAssets;
	mm::InlineList<GfAssetHandle, 1024> PendingLoadAssets;
	mm::InlineList<GfAssetHandle, 1024> PendingDestroyAssets;
	mm::InlineList<GfAssetPack*, 1024> AssetPacks;
	mm::InlineList<GfAssetType, 32> PendingDestroySlotCacheAssetTypes;
	mm::InlinePool<GfAssetPackInfo, 1024, 0> AssetPackInfoPool;
};

MM_NAMESPACE_END()
