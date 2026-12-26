#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfDataSound : public mm::NoInstance
{
public:
	static mm::Str128 GetFullPath(const char* InFileName);
	static bool GetFootstepSePackFiles(mm::InlineVector<const char*, 2>& OutPackFileNames, GfFootstepType InFootstepType);
	static const char* GetWeaponSePackFile(uint32 InWeaponTypeId);
};

MM_NAMESPACE_END()
