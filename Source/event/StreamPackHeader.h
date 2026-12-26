#pragma once

#include "event.h"

MM_NAMESPACE(event)

class StreamPackHeader : public mm::NoCopy
{
public:
	StreamPackHeader();
	~StreamPackHeader();
	void Load(const char* InPath);
	void Unload();
	uint32 GetFileCount() const;
	uint32 GetDataOffset(uint32 InFileIndex) const;
	uint32 GetDataSize(uint32 InFileIndex) const;
	uint32 GetCutFrame(uint32 InFileIndex) const;
	const char* GetPath(uint32 InFileIndex) const;
	bool IsLoading() const;

private:
	mm::Ref<fw::CommonResource> Resource;
};

MM_NAMESPACE_END()
