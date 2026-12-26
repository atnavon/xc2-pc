#include "gf.h"

#include "GfMemManager.h"

#include "ml/MicroThread.h"
#include "ml/WorkCpu.h"

void gf::GfSleepTicks(uint32 InTicks)
{
	ml::MicroThread::SleepTicks(InTicks);
}

void gf::GfSleepFrame(float InFrame)
{
	while (InFrame > MM_SMALL_FLOAT)
	{
		GfSleepTicks();

		InFrame -= ml::TimeToFrame(ml::WorkCpu::GetFrameElapsedTime());
	}
}
