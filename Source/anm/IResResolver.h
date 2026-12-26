#pragma once

#include "anm.h"

MM_NAMESPACE(anm)

class IResResolver
{
public:
	virtual ~IResResolver() = default;
	virtual anm::Binding* ImportBinding(const char* InFileName, uint32 InPackIndex) = 0;
	virtual anm::Skeleton* GetSkeleton() = 0;
	virtual anm::RetargetMapper* GetRetargetMapper() = 0;
	virtual anm::MirrorMapper* GetMirrorMapper() = 0;
};

MM_NAMESPACE_END()
