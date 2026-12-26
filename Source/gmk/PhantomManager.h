#pragma once

#include "gmk.h"

#include "fw/ColiQuery.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gmk)

class PhantomManager : public mm::PtrSingleton<gmk::PhantomManager>
{
public:
	PhantomManager();
	virtual ~PhantomManager() override;
	void Update(float InDeltaTime);
	void AddPhantom(gmk::Phantom* InPhantom);
	void RemovePhantom(gmk::Phantom* InPhantom);

private:
	mm::IntrusiveList<gmk::Phantom> Phantoms;
	fw::ColiQueryResult QueryResults[GF_PARTY_ACTIVE_MAX];
};

MM_NAMESPACE_END()
