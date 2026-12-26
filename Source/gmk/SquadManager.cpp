#include "SquadManager.h"

#include "Squad.h"

gmk::SquadManager::SquadManager()
{
}

gmk::SquadManager::~SquadManager()
{
}

void gmk::SquadManager::Update(float InDeltaTime)
{
	for (gmk::Squad* Squad : Squads)
	{
		Squad->Update(InDeltaTime);
	}
}

void gmk::SquadManager::AddSquad(gmk::Squad* InSquad)
{
	if (not Squads.Contains(InSquad))
	{
		Squads.Add(InSquad);
	}
}

void gmk::SquadManager::RemoveSquad(gmk::Squad* InSquad)
{
	if (InSquad and Squads.Contains(InSquad))
	{
		Squads.Remove(InSquad);
	}
}
