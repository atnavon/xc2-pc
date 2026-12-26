#pragma once

#include "gf.h"

#include "GfAssetCommon.h"

#include "mm/InlineQueue.h"
#include "mm/InlineString.h"
#include "mm/InlineVector.h"
#include "mm/Path.h"

MM_NAMESPACE(gf)

struct GfAssetFilesInfo
{
	GfAssetHandle AssetHandle;
	uint32 Priority = 0;
	GfAssetType AssetType;
	mm::InlineQueue<GfAssetType, 4> BackupAssetTypes;
	mm::Str128 AssetName;

	void Setup(GfAssetHandle InAssetHandle, uint32 InPriority)
	{
		AssetHandle = InAssetHandle;
		Priority = InPriority;
	}

	void SetAssetType(GfAssetType InType)
	{
		AssetType = InType;
		BackupAssetTypes.Clear();
	}

	void AddBackupAssetType(GfAssetType InType)
	{
		if (InType != GfAssetType_None)
		{
			BackupAssetTypes.PushBack(InType);
		}
	}

	void SetAssetName(const char* InPath)
	{
		AssetName = mm::Str128::Format("%2d", AssetType);

		AddAssetPath(InPath);
	}

	void AddAssetPath(const char* InPath)
	{
		if (InPath)
		{
			AssetName.Append(mm::Path::GetFileNameWithoutExtension(InPath));
		}
	}

	void AddAssetName(const char* InText)
	{
		if (InText)
		{
			AssetName.Append(InText);
		}
	}
};

struct GfAssetFileInfo
{
	uint32 FileIndex = NO_INDEX;
	uint32 FileSize = 0;
	bool bStream = false;
	mm::Str128 Path;
};

struct GfAssetFileCommonInfo
{
	uint16 FileIndex;
	uint16 CommonFileIndex;
};

class GfAssetFiles : public mm::NoCopy
{
public:
	GfAssetFiles();
	~GfAssetFiles();
	void Initialize(const GfAssetFilesInfo& InInfo);
	void LockEnterResources();
	bool AddResource(uint32 InFileIndex, const char* InPath);
	void ReplaceAssetType(GfAssetType InAssetType);
	uint32 GetCommonFileIndex(uint32 InFileIndex) const;
	const char* GetFilePath(uint32 InFileIndex) const;
	uint32 GetFileSize(uint32 InFileIndex) const;
	uint32 GetFileIndex(uint32 InIndex) const;
	uint32 GetFileCount() const;
	const GfAssetFileInfo* GetFileInfo(uint32 InFileIndex) const;
	bool IsExistSameAsset(const GfAssetFiles& InAssetFiles) const;
	bool IsStream(uint32 InIndex) const;
	bool IsExistFile(uint32 InFileIndex) const;
	bool IsInvalidFile(uint32 InFileIndex) const;
	const char* GetAssetName() const;
	GfAssetType GetAssetType() const;

private:
	GfAssetType AssetType = GfAssetType_None;
	uint32 AssetNameHash = 0;
	bool bLockEnterResources = false;
	mm::Str64 AssetName;
	mm::InlineVector<GfAssetFileInfo*, 16> FileInfos;
	mm::InlineVector<GfAssetFileCommonInfo, 8> CommonInfos;
};

MM_NAMESPACE_END()
