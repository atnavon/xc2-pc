#pragma once

#include "gf.h"

#include "mm/IAllocator.h"

MM_NAMESPACE(gf)

class GfAllocator : public mm::NoCopy, public mm::IAllocator
{
public:
	GfAllocator();
	virtual ~GfAllocator() override;
	virtual void* IAllocator_Allocate(uint64 InSize, uint32 InAlignment, const mm::CallInfo& InCallInfo, const mm::TypeInfo& InTypeInfo) override;
	virtual void IAllocator_Deallocate(void* InAddress) override;
};

MM_NAMESPACE_END()
