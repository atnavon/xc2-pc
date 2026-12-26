#include "GfEventBgmTask.h"

GfEventBgmTask::~GfEventBgmTask()
{
}

bool GfEventBgmTask::IsVolumeTask() const
{
	return false;
}

bool GfEventBgmTask::IsPlayTask() const
{
	return false;
}
