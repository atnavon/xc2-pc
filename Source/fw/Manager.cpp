#include "Manager.h"

#include "ManagerRegistry.h"

fw::Manager::Manager()
{
	fw::ManagerRegistry::Get().Register(this);
}

fw::Manager::~Manager()
{
	fw::ManagerRegistry::Get().Unregister(this);
}

bool fw::Manager::Initialize()
{
	return true;
}

bool fw::Manager::Finalize()
{
	return true;
}

bool fw::Manager::IsInitialized() const
{
	return ManagerFlags.Test(fw::ManagerFlag_Initialized);
}

bool fw::Manager::IsFinalized() const
{
	return ManagerFlags.Test(fw::ManagerFlag_Finalized);
}

void fw::Manager::SetInitialized()
{
	ManagerFlags.Set(fw::ManagerFlag_Initialized);
}

void fw::Manager::SetFinalized()
{
	ManagerFlags.Set(fw::ManagerFlag_Finalized);
}
