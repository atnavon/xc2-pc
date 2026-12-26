#include "PhantomManager.h"

#include "Phantom.h"

#include "fw/Transform.h"

#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfObjAcc.h"

gmk::PhantomManager::PhantomManager()
{
}

gmk::PhantomManager::~PhantomManager()
{
}

void gmk::PhantomManager::Update(float InDeltaTime)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		QueryResults[i] = fw::ColiQueryResult();
	}

	fw::ColiQueryParams QueryParams;

	QueryParams.Type = fw::ColiQueryType_Check;
	QueryParams.Flags = fw::ColiQueryFlag_Char;
	QueryParams.MaterialFlags = fw::ColiMaterialFlag_Trigger;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjAcc GameObjAcc(GfGameParty::GetHandleDriver(i));

		if (GameObjAcc.IsValidTransform())
		{
			fw::ColiQuery::TestSpherePhantom(QueryResults[i], GameObjAcc.GetWorldTransform().Position, 0.0f, QueryParams);
		}
	}

	for (gmk::Phantom* Phantom : Phantoms)
	{
		Phantom->Update(QueryResults);
	}
}

void gmk::PhantomManager::AddPhantom(gmk::Phantom* InPhantom)
{
	Phantoms.Add(InPhantom);
}

void gmk::PhantomManager::RemovePhantom(gmk::Phantom* InPhantom)
{
	Phantoms.Remove(InPhantom);
}
