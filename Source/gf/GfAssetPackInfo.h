#pragma once

#include "gf.h"

#include "GfAssetCommon.h"

#include "mm/InlineString.h"
#include "mm/Vector.h"

MM_NAMESPACE(gf)

class GfAssetPackInfo : public mm::NoCopy
{
public:
	explicit GfAssetPackInfo(GfObjType InObjType);
	~GfAssetPackInfo();
	void SetAssetHandle(GfAssetHandle InHandle);
	void SetObjHandle(GfObjHandle InObjHandle);
	void SetModelResourceName(const char* InFileName);
	void SetMotionResourceName(const char* InFileName);
	void SetExtendPacking(GfExtendPacking* InExtendPacking);
	void ReleaseExtendPacking();
	void ReleaseEmptySlot();
	void Reload();
	void SetRetargetLoad(bool bInRetargetLoad);
	void LockEnterResources();
	void AddAssetPack(GfAssetType InAssetType, GfAssetPack* InAssetPack);
	void SetDestroy();
	void SetupLoadStart();
	void SetupStreamObj();
	void SetUsingGame(bool bInEnable);
	bool IsDestroy() const;
	bool IsCached() const;
	bool IsLoaded();
	bool IsRetargetLoad() const;
	bool IsUsingGame() const;
	bool IsFullResource() const;
	bool IsExistAssetPack(GfAssetPack* InPack) const;
	bool IsSameResource(GfAssetPackInfo* InPackInfo) const;
	GfAssetHandle GetAssetHandle() const;
	GfObjHandle GetObjHandle() const;
	GfSlotHandle GetSlotHandle() const;
	GfAssetPack* GetPack(uint32 InFileIndex) const;
	GfAssetResource* GetResource(uint32 InFileIndex) const;
	GfAssetResource* GetResource(const char* InPath) const;
	bool IsExistResourceName(const char* InFileName) const;
	bool GetResourcePathsByExtension(mm::InlineVector<const char*, 128>& OutPaths, const char* InExtension) const;
	fw::SoundPack* GetSoundPack(uint32 InFileIndex) const;
	const char* GetModelResourceName() const;
	const char* GetMotionResourceName() const;
	GfExtendPacking* GetExtendPacking() const;

private:
	GfAssetHandle AssetHandle;
	GfAssetType BaseAssetType = GfAssetType_None;
	GfObjHandle ObjHandle;
	mm::Vector<GfAssetPack*> AssetPacks;
	bool bDestroy = false;
	bool bRetargetLoad = false;
	bool bUsingGame = false;
	float TimeoutElapsed = 0.0f;
	GfExtendPacking* ExtendPacking = nullptr;
	mm::Str16 ModelResourceName;
	mm::Str16 MotionResourceName;
};

MM_NAMESPACE_END()
