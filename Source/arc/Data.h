#pragma once

#include "arc.h"

MM_NAMESPACE(arc)

class ArcData
{
public:
	ArcData();
	explicit ArcData(const void* InBinData);
	uint32 FindFile(const char* InFileName) const;
	const void* GetFileAddress(const char* InFileName) const;
	const void* GetFileAddress(uint32 InFileIndex) const;
	const char* GetFileName(uint32 InFileIndex) const;
	uint32 GetFileNameHash(uint32 InFileIndex) const;
	uint32 GetFileSize(uint32 InFileIndex) const;
	bool GetFileMetadata(uint32 InFileIndex, void* OutData, uint32 InSize) const;
	bool IsValid() const;
	uint32 GetFileCount() const;
	const char* GetPath() const;

private:
	const arc::bin::ArcHeader* BinHeader = nullptr;
	uint32 FileStride = 0;
	uint32 MetadataSize = 0;
};

MM_NAMESPACE_END()
