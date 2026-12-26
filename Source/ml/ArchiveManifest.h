#pragma once

#include "ml.h"

#include "FileDictionary.h"

#include "mm/InlineString.h"

MM_NAMESPACE(ml)

struct ArchiveFile
{
	uint64 Offset;
	uint32 Size;
	uint32 UncompressedSize;
};

class ArchiveManifest : public mm::NoCopy
{
public:
	explicit ArchiveManifest(mm::MemHandle InMemHandle, void* InBinManifestData);
	~ArchiveManifest();
	bool GetFileInfo(ml::ArchiveFile& OutFileInfo, const char* InPath);
	bool GetFileInfo(ml::ArchiveFile& OutFileInfo, uint32 InFileIndex);
	void EnumFiles(mm::Vector<mm::Str256>& OutFiles, const char* InPath, bool bInRecursive);

private:
	mm::MemHandle MemHandle;
	void* ManifestData = nullptr;
	const ml::bin::ArchiveManifest* BinManifest = nullptr;
	ml::FileDictionary FileDictionary;
};

MM_NAMESPACE_END()
