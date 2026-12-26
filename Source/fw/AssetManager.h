#pragma once

#include "fw.h"

#include "AssetLoader.h"
#include "Manager.h"

#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(fw)

class AssetManager : public fw::Manager, public mm::PtrSingleton<fw::AssetManager>
{
public:
	explicit AssetManager(uint32 InCapacity);
	virtual ~AssetManager() override;
	void AddAsset(fw::Asset* InAsset);
	void RemoveAsset(fw::Asset* InAsset);
	void AddLoader(fw::AssetLoader* InLoader);
	void RemoveLoader(fw::AssetLoader* InLoader);
	fw::Asset* SearchAsset(const char* InPath, fw::Asset* InAfterAsset);
	fw::AssetLoader* SearchLoader(mm::MemHandle InMemHandle, const char* InPath);

private:
	mm::Vector<fw::Asset*> Assets;
	mm::Vector<fw::AssetLoader*> Loaders;
};

MM_NAMESPACE_END()
