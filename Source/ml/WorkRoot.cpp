#include "WorkRoot.h"

ml::WorkRoot::WorkRoot(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 32)
{
}

bool ml::WorkRoot::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	return ml::WorkObj::StandbyLogout();
}
