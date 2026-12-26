#pragma once

#include "gf.h"

#include "GfAllocator.h"

MM_NAMESPACE(gf)

class GfMemManager : public mm::NoInstance
{
public:
	static void Create(const GfCreateParams& InParams);
	static void Destroy();

private:
	static inline GfAllocator LargeAllocator;
};

MM_NAMESPACE_END()
