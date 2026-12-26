#include "App.h"

#include "Device.h"
#include "WorkControl.h"
#include "WorkUtil.h"

void ml::App::Create()
{
	ml::WorkUtil::CreateWork<ml::App>("App", ml::WorkControl::GetPtr());
}

void ml::App::SetCreateAppCallback(ml::CreateAppCallback InCallback)
{
	CreateAppCallback = InCallback;
}

ml::App::App(const char* InName, ml::WorkObj* InParent)
	: ml::WorkObj(InName, InParent, 8)
{
}

bool ml::App::StandbyLogin()
{
	if (not ml::Device::IsInitialized())
	{
		return false;
	}

	if (CreateAppCallback)
	{
		CreateAppCallback(this);
	}

	return ml::WorkObj::StandbyLogin();
}

bool ml::App::StandbyLogout()
{
	if (not Children.IsEmpty())
	{
		return false;
	}

	ml::WorkRootState::ShutdownAll();

	return true;
}
