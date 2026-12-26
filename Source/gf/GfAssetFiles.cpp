#include "GfAssetFiles.h"

#include "ml/DeviceFile.h"

GfAssetFiles::GfAssetFiles()
{
}

GfAssetFiles::~GfAssetFiles()
{
	for (GfAssetFileInfo* FileInfo : FileInfos)
	{
		mm::Delete(GfMem_Program, FileInfo);
	}
}

void GfAssetFiles::Initialize(const GfAssetFilesInfo& InInfo)
{
	AssetType = InInfo.AssetType;

	if (InInfo.AssetName)
	{
		AssetName = InInfo.AssetName;
		AssetNameHash = mm::String::Hash(InInfo.AssetName);
	}
	else
	{
		AssetName.Clear();
		AssetNameHash = 0;
	}

	for (GfAssetFileInfo* FileInfo : FileInfos)
	{
		mm::Delete(GfMem_Program, FileInfo);
	}

	CommonInfos.Clear();
	FileInfos.Clear();
}

void GfAssetFiles::LockEnterResources()
{
	bLockEnterResources = true;
}

bool GfAssetFiles::AddResource(uint32 InFileIndex, const char* InPath)
{
	for (GfAssetFileInfo* FileInfo : FileInfos)
	{
		if (FileInfo->FileIndex == InFileIndex and FileInfo->Path.Equals(InPath))
		{
			return true;
		}
	}

	for (GfAssetFileInfo* FileInfo : FileInfos)
	{
		if (FileInfo->FileIndex != InFileIndex)
		{
			for (const GfAssetFileCommonInfo& CommonInfo : CommonInfos)
			{
				if (CommonInfo.FileIndex == InFileIndex and CommonInfo.CommonFileIndex == FileInfo->FileIndex)
				{
					return true;
				}
			}

			if (FileInfo->Path.Equals(InPath))
			{
				GfAssetFileCommonInfo& CommonInfo = CommonInfos.Add();

				CommonInfo.FileIndex = InFileIndex;
				CommonInfo.CommonFileIndex = FileInfo->FileIndex;

				return true;
			}
		}
	}

	MM_ASSERT(not bLockEnterResources);

	GfAssetFileInfo* FileInfo = mm::New<GfAssetFileInfo>(MM_TAG_ALLOC(GfMem_Program));

	FileInfo->FileIndex = InFileIndex;
	FileInfo->Path = InPath;

	uint64 FileSize;

	if (ml::DeviceFile::CheckSync(InPath, &FileSize))
	{
		FileInfo->FileSize = FileSize;
	}

	FileInfo->bStream = FileInfo->Path.FindBack(".wimdo") != NO_INDEX;

	FileInfos.Add(FileInfo);

	return not bLockEnterResources;
}

void GfAssetFiles::ReplaceAssetType(GfAssetType InAssetType)
{
	if (InAssetType != GfAssetType_None)
	{
		AssetType = InAssetType;
	}
}

uint32 GfAssetFiles::GetCommonFileIndex(uint32 InFileIndex) const
{
	for (const GfAssetFileCommonInfo& CommonInfo : CommonInfos)
	{
		if (CommonInfo.FileIndex == InFileIndex)
		{
			return CommonInfo.CommonFileIndex;
		}
	}

	return NO_INDEX;
}

const char* GfAssetFiles::GetFilePath(uint32 InFileIndex) const
{
	if (const GfAssetFileInfo* FileInfo = GetFileInfo(InFileIndex))
	{
		return FileInfo->Path;
	}

	return "";
}

uint32 GfAssetFiles::GetFileSize(uint32 InFileIndex) const
{
	if (const GfAssetFileInfo* FileInfo = GetFileInfo(InFileIndex))
	{
		return FileInfo->FileSize;
	}

	return 0;
}

uint32 GfAssetFiles::GetFileIndex(uint32 InIndex) const
{
	return FileInfos[InIndex]->FileIndex;
}

uint32 GfAssetFiles::GetFileCount() const
{
	return FileInfos.GetSize();
}

const GfAssetFileInfo* GfAssetFiles::GetFileInfo(uint32 InFileIndex) const
{
	uint32 FileIndex = GetCommonFileIndex(InFileIndex);

	if (FileIndex == NO_INDEX)
	{
		FileIndex = InFileIndex;
	}

	for (const GfAssetFileInfo* FileInfo : FileInfos)
	{
		if (FileInfo->FileIndex == FileIndex)
		{
			return FileInfo;
		}
	}

	return nullptr;
}

bool GfAssetFiles::IsExistSameAsset(const GfAssetFiles& InAssetFiles) const
{
	for (const GfAssetFileInfo* FileInfo : FileInfos)
	{
		uint32 FileIndex = FileInfo->FileIndex;
		bool bFile1 = GetFileInfo(FileIndex) != nullptr;
		bool bFile2 = InAssetFiles.GetFileInfo(FileIndex) != nullptr;

		if (bFile1 != bFile2)
		{
			return false;
		}

		if (bFile1)
		{
			const char* Path1 = GetFilePath(FileIndex);
			const char* Path2 = InAssetFiles.GetFilePath(FileIndex);

			if (not mm::String::Equals(Path1, Path2))
			{
				return false;
			}
		}
	}

	return true;
}

bool GfAssetFiles::IsStream(uint32 InIndex) const
{
	return FileInfos[InIndex]->bStream;
}

bool GfAssetFiles::IsExistFile(uint32 InFileIndex) const
{
	return GetFileInfo(InFileIndex);
}

bool GfAssetFiles::IsInvalidFile(uint32 InFileIndex) const
{
	if (const GfAssetFileInfo* FileInfo = GetFileInfo(InFileIndex))
	{
		return FileInfo->FileSize == 0;
	}

	return false;
}

const char* GfAssetFiles::GetAssetName() const
{
	return AssetName;
}

GfAssetType GfAssetFiles::GetAssetType() const
{
	return AssetType;
}
