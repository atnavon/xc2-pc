#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

struct CallStack
{
	uint16 FrameCount = 0;
	uint64* Frames = nullptr;
};

class CallStackManager : public mm::NoInstance
{
public:
	static void Initialize();
	static void Finalize();
	static mm::CallStack* Alloc(uint32 InSkipFrameCount = 0);
	static void Free(mm::CallStack* InCallStack);
	static void Dump(mm::CallStack* InCallStack);
	static void Dump();

private:
	static inline ::HANDLE ProcessHandle = nullptr;
};

MM_NAMESPACE_END()
