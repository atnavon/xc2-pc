#pragma once

#include "fw.h"

#include "mm/InlineString.h"
#include "mm/RefObj.h"

MM_NAMESPACE(fw)

class Asset : public mm::RefObj
{
public:
	static fw::Asset* CreateFromCache(mm::MemHandle InMemHandle, const char* InPath);
	static fw::Asset* AssignFromMemory(mm::MemHandle InMemHandle, void* InData, uint32 InSize, const char* InPath);

	Asset();
	virtual ~Asset() override;
	fw::Asset* Clone(mm::MemHandle InMemHandle) const;
	uint32 GetPathHash() const;
	const char* GetPath() const;
	void* GetData() const;
	uint32 GetSize() const;

private:
	mm::MemHandle MemHandle;
	void* Data = nullptr;
	uint32 Size = 0;
	uint32 PathHash = 0;
	mm::Str128 Path;
};

MM_NAMESPACE_END()
