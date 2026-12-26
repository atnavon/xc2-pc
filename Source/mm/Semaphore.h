#pragma once

#include "mm.h"

MM_NAMESPACE(mm)

class Semaphore : public mm::NoCopy
{
public:
	Semaphore();
	~Semaphore();
	void Wait();
	bool Wait(float InTimeoutSec);
	void Notify(uint32 InCount = 1);

private:
	uint32 Count = 0;
};

MM_NAMESPACE_END()
