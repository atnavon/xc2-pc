#include "AccManager.h"

#include "Acc.h"

gmk::AccManager::AccManager()
{
}

gmk::AccManager::~AccManager()
{
	for (gmk::Acc* Acc : AccList)
	{
		Acc->Invalidate();
	}

	for (gmk::Acc* Acc : PendingAccList)
	{
		Acc->Invalidate();
	}
}

void gmk::AccManager::Update()
{
	for (auto Iter = PendingAccList.Iter(); Iter; ++Iter)
	{
		gmk::Acc* Acc = *Iter;

		Acc->Update();

		if (Acc->IsValid())
		{
			Iter.RemoveCurrent();

			AccList.Add(Acc);
		}
	}
}

void gmk::AccManager::Add(gmk::Acc* InAcc)
{
	if (InAcc->IsValid())
	{
		AccList.Add(InAcc);
	}
	else
	{
		PendingAccList.Add(InAcc);
	}
}

void gmk::AccManager::Remove(gmk::Acc* InAcc)
{
	if (not InAcc)
	{
		return;
	}

	if (not InAcc->IsCreate())
	{
		return;
	}

	if (InAcc->IsValid())
	{
		AccList.Remove(InAcc);
	}
	else
	{
		PendingAccList.Remove(InAcc);
	}
}

void gmk::AccManager::Invalidate(gmk::IObjList* InList)
{
	for (gmk::Acc* Acc : PendingAccList)
	{
		if (gmk::Obj* Obj = Acc->GetObj())
		{
			if (Obj->GetList() == InList)
			{
				Acc->Invalidate();
			}
		}
	}

	for (auto Iter = AccList.Iter(); Iter; ++Iter)
	{
		gmk::Acc* Acc = *Iter;
		gmk::Obj* Obj = Acc->GetObj();

		if (Obj->GetList() == InList)
		{
			Acc->Invalidate();

			Iter.RemoveCurrent();

			PendingAccList.Add(Acc);
		}
	}
}
