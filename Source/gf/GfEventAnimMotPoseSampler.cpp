#include "GfEventAnimMotPoseSampler.h"

#include "anm/Pose.h"

void GfEventAnimMotPoseSampler::Reset()
{
	if (not Pose)
	{
		return;
	}

	Pose->SetReferencePose();
}
