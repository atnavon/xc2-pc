#pragma once

#include "fw.h"

#include "ml/File.h"

MM_NAMESPACE(fw)

class AssetLoader : public ml::File
{
public:
	static fw::AssetLoader* Create(mm::MemHandle InMemHandle, const char* InPath, uint32 InPriority);

	AssetLoader();
	virtual ~AssetLoader() override;
	fw::Asset* GetOrCreateAsset();
	mm::MemHandle GetMemHandle() const;
	uint32 GetPathHash() const;

private:
	mm::MemHandle MemHandle;
	uint32 PathHash = 0;
	fw::Asset* Asset = nullptr;
};

MM_NAMESPACE_END()
