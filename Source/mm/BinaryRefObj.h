#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class BinaryRefObj : public mm::NoCopy
{
public:
	BinaryRefObj();
	explicit BinaryRefObj(mm::MemHandle InMemHandle);
	virtual ~BinaryRefObj();
	void AddRef() const;
	void Release() const;
	int16 GetRefCount() const;
	void SetTrackId(uint32 InId);

protected:
	mutable int16 RefCount;
	uint16 Type;
	mm::MemHandle MemHandle;
};

static_assert(sizeof(mm::BinaryRefObj) == 0x18);

MM_NAMESPACE_END()
