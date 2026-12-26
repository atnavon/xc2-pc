#include "WorkSystem.h"

#include "App.h"
#include "MicroThread.h"
#include "WorkControl.h"
#include "WorkUtil.h"

void ml::WorkSystem::Create()
{
	ml::WorkUtil::CreateWork<ml::WorkSystem>("WorkSystem", ml::WorkControl::GetPtr());
}

ml::WorkSystem::WorkSystem(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 32)
{
}

void ml::WorkSystem::Tail()
{
	ml::MicroThread::Tail();
}

bool ml::WorkSystem::StandbyLogin()
{
	if (not ml::MicroThread::GetPtr())
	{
		ml::MicroThread::Create();
	}

	return ml::WorkObj::StandbyLogin();
}

bool ml::WorkSystem::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	if (ml::App::GetPtr())
	{
		return false;
	}

	ml::MicroThread::Destroy();

	return true;
}
