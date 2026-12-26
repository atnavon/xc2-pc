#pragma once

#include "gf.h"

#include "mm/InlineString.h"
#include "mm/RefObj.h"

MM_NAMESPACE(gf)

enum GfAssetResourceType : uint32
{
	GfAssetResourceType_None,
	GfAssetResourceType_Owned,
	GfAssetResourceType_Ref,
};

class GfAssetResource : public mm::RefObj
{
public:
	static GfAssetResource* Create(const char* InName, const char* InPath, mm::MemHandle InMemHandle, uint32 InPriority);
	static GfAssetResource* CreateRef(const char* InName, const char* InPath, void* InData, uint32 InSize);

	GfAssetResource();
	virtual ~GfAssetResource() override;
	void Initialize(const char* InName, const char* InPath, mm::MemHandle InMemHandle, uint32 InPriority);
	void InitializeRef(const char* InName, const char* InPath, void* InData, uint32 InSize);
	void Finalize();
	void CreateStreamObj();
	bool IsLoaded() const;
	bool IsValidData() const;
	GfAssetResourceType GetType() const;
	const char* GetAssetPath() const;
	void* GetAssetData() const;
	uint32 GetAssetSize() const;

private:
	GfAssetResourceType Type = GfAssetResourceType_None;
	fw::CommonResource* CommonResource = nullptr;
	void* Data = nullptr;
	uint32 Size = 0;
	mm::MemHandle MemHandle;
	ml::DrMdoStreamObj* StreamObj = nullptr;
	const char* Name = nullptr;
	mm::Str128 Path;
};

MM_NAMESPACE_END()
