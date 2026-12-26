#pragma once

#include "fw.h"

#include "Resource.h"

MM_NAMESPACE(fw)

enum CommonResourceState : uint32
{
	CommonResourceState_None,
	CommonResourceState_Loading,
	CommonResourceState_Loaded,
};

class CommonResource : public fw::Resource
{
public:
	static fw::CommonResource* Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority = ml::FILE_PRIO_DEFAULT, bool bInDelayRelease = false);
	static fw::CommonResource* RequestBlock(mm::MemHandle InMemHandle, const char* InPath, bool bInDelayRelease);
	static fw::CommonResource* Request(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority, bool bInDelayRelease, bool bInBlock);
	static fw::CommonResource* Search(mm::MemHandle InMemHandle, const char* InPath);

	explicit CommonResource(fw::ResourceType InType, mm::MemHandle InMemHandle, uint32 InPriority);
	virtual ~CommonResource() override;
	virtual void Update() override;
	virtual bool IsLoaded() const override;
	virtual const char* GetAssetPath() const;
	void UpdateBlock();
	void* GetAssetData() const;
	uint32 GetAssetSize() const;

protected:
	fw::CommonResourceState State = fw::CommonResourceState_None;
	bool bDelayRelease = false;
	mm::Ref<fw::AssetLoader> AssetLoader;
	mm::Ref<fw::Asset> Asset;
};

MM_NAMESPACE_END()
