#include "SeManager.h"

#include "Se.h"

gmk::SeManager::SeManager()
{
}

gmk::SeManager::~SeManager()
{
}

void gmk::SeManager::Update(float InDeltaTime)
{
	for (gmk::Se* Se : ActiveSe)
	{
		Se->Update(InDeltaTime);
	}

	for (auto Iter = ActiveSe.Iter(); Iter; ++Iter)
	{
		gmk::Se* Se = *Iter;

		if (Se->IsPlayEnd())
		{
			Iter.RemoveCurrent();
		}
	}
}

void gmk::SeManager::AddActiveSe(gmk::Se* InSe)
{
	if (not ActiveSe.Contains(InSe))
	{
		ActiveSe.Add(InSe);
	}
}

void gmk::SeManager::RemoveActiveSe(gmk::Se* InSe)
{
	if (ActiveSe.Contains(InSe))
	{
		ActiveSe.Remove(InSe);
	}
}
