#pragma once

#include "gf.h"

#include "mm/InlineList.h"
#include "mm/InlineString.h"

MM_NAMESPACE(gf)

struct GfStaticResourceInfo
{
	fw::CommonResource* Resource = nullptr;
	mm::Str64 Path;
};

class GfStaticResourceManager : public mm::NoInstance
{
public:
	static void Initialize();
	static void Finalize();
	static void LoadGameResources();
	static void Load(const char* InPath);
	static fw::CommonResource* Search(const char* InPath);

private:
	static inline mm::MemHandle MemHandle;
	static inline mm::InlineList<GfStaticResourceInfo, 64> ResourceInfos;
};

MM_NAMESPACE_END()
