#pragma once

#include "gf.h"

#include "mm/InlineString.h"

MM_NAMESPACE(gf)

class GfDataSave : public mm::NoInstance
{
public:
	static mm::Str256 GetGamePath(uint32 InSlotIndex);
	static mm::Str256 GetOptionsPath();
	static const char* GetPath();
	static const char* GetGameFileName();
	static const char* GetOptionsFileName();
	static const char* GetChapterFileName();
	static const char* GetFileExtension();
};

MM_NAMESPACE_END()
