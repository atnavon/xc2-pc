#pragma once

#include "mm.h"

MM_NAMESPACE(mm)
MM_NAMESPACE(Threading)

void Initialize();
uint32 GetCpuCount();
mm::THREADID GetCurrentThreadId();
mm::CPU GetCurrentCpu();
mm::CPU GetCpu(uint32 InIndex);
uint32 GetCpuIndex(mm::CPU InCpu);
void Yield();
void Spin();
void Sleep(uint32 InTimeMsec);
void SetThreadCpu(mm::CPU InCpu);
void SetPriority(mm::THREADID InThread, mm::ThreadPriority InPriority);

MM_NAMESPACE_END()
MM_NAMESPACE_END()
