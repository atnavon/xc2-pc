#include "ManagerRegistry.h"

#include "Manager.h"

bool fw::ManagerRegistry::Initialize()
{
	bool bAllDone = true;

	for (fw::Manager* Manager : Managers)
	{
		if (not Manager->IsInitialized())
		{
			bAllDone = false;

			if (Manager->Initialize())
			{
				Manager->SetInitialized();
			}
		}
	}

	return bAllDone;
}

bool fw::ManagerRegistry::Finalize()
{
	bool bAllDone = true;

	for (int32 i = Managers.GetSize() - 1; i >= 0; --i)
	{
		fw::Manager* Manager = Managers[i];

		if (not Manager->IsFinalized())
		{
			bAllDone = false;

			if (Manager->Finalize())
			{
				Manager->SetFinalized();
			}
		}
	}

	return bAllDone;
}

void fw::ManagerRegistry::Register(fw::Manager* InManager)
{
	if (not InManager)
	{
		return;
	}

	if (Managers.Contains(InManager))
	{
		return;
	}

	Managers.Add(InManager);
}

void fw::ManagerRegistry::Unregister(fw::Manager* InManager)
{
	if (not InManager)
	{
		return;
	}

	Managers.Remove(InManager);
}
