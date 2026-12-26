#pragma once

#include "gmk.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gmk)

class SquadManager : public mm::PtrSingleton<gmk::SquadManager>
{
public:
	SquadManager();
	virtual ~SquadManager() override;
	void Update(float InDeltaTime);
	void AddSquad(gmk::Squad* InSquad);
	void RemoveSquad(gmk::Squad* InSquad);

private:
	mm::IntrusiveList<gmk::Squad> Squads;
};

MM_NAMESPACE_END()
