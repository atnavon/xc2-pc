#include "ObjectPartyList.h"

#include "gf/GfGameEvent.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameUtil.h"
#include "gf/GfObjAcc.h"

event::ObjectPartyList::ObjectPartyList()
{
}

event::ObjectPartyList::~ObjectPartyList()
{
}

void event::ObjectPartyList::Init()
{
	GfObjHandle LeaderDriverGameObjHandle = GfGameManager::GetPartyLeader();
	GfObjHandle PartyDriverGameObjHandles[GF_PARTY_ACTIVE_MAX];
	GfObjHandle PartyBladeGameObjHandles[GF_PARTY_ACTIVE_MAX];

	DriverGameObjHandles.Clear();
	BladeGameObjHandles.Clear();

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		PartyDriverGameObjHandles[i] = GfGameParty::GetHandleDriver(i);
		PartyBladeGameObjHandles[i] = GfGameParty::GetHandleBlade(i);

		if (GfGameUtil::IsDummyBlade(PartyBladeGameObjHandles[i]))
		{
			PartyBladeGameObjHandles[i] = GfObjHandle();
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (PartyDriverGameObjHandles[i] == LeaderDriverGameObjHandle
			and not IsInvalidChara(PartyDriverGameObjHandles[i])
			and not IsTemporaryChara(PartyDriverGameObjHandles[i]))
		{
			DriverGameObjHandles.Add(PartyDriverGameObjHandles[i]);
			BladeGameObjHandles.Add(PartyBladeGameObjHandles[i]);
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (PartyDriverGameObjHandles[i] != LeaderDriverGameObjHandle
			and not IsInvalidChara(PartyDriverGameObjHandles[i])
			and not IsTemporaryChara(PartyDriverGameObjHandles[i]))
		{
			DriverGameObjHandles.Add(PartyDriverGameObjHandles[i]);
			BladeGameObjHandles.Add(PartyBladeGameObjHandles[i]);
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (not IsInvalidChara(PartyDriverGameObjHandles[i]) and IsTemporaryChara(PartyDriverGameObjHandles[i]))
		{
			DriverGameObjHandles.Add(PartyDriverGameObjHandles[i]);
			BladeGameObjHandles.Add(PartyBladeGameObjHandles[i]);
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (IsInvalidChara(PartyDriverGameObjHandles[i]))
		{
			DriverGameObjHandles.Add(PartyDriverGameObjHandles[i]);
			BladeGameObjHandles.Add(PartyBladeGameObjHandles[i]);
		}
	}
}

GfObjHandle event::ObjectPartyList::GetDriverByWalkId(uint32 InWalkId)
{
	if (not InWalkId or InWalkId > DriverGameObjHandles.GetSize())
	{
		return GfObjHandle();
	}

	return DriverGameObjHandles[InWalkId - 1];
}

GfObjHandle event::ObjectPartyList::GetDriverByBladeId(uint32 InBladeId)
{
	for (uint32 i = 0; i < DriverGameObjHandles.GetSize(); ++i)
	{
		if (GfObjAcc(BladeGameObjHandles[i]).GetId() == InBladeId)
		{
			return DriverGameObjHandles[i];
		}
	}

	return GfGameManager::GetPartyLeader();
}

GfObjHandle event::ObjectPartyList::GetBladeByWalkId(uint32 InWalkId)
{
	if (not InWalkId or InWalkId > BladeGameObjHandles.GetSize())
	{
		return GfObjHandle();
	}

	return BladeGameObjHandles[InWalkId - 1];
}

GfObjHandle event::ObjectPartyList::GetBladeByDriverId(uint32 InDriverId)
{
	for (uint32 i = 0; i < BladeGameObjHandles.GetSize(); ++i)
	{
		if (GfObjAcc(DriverGameObjHandles[i]).GetId() == InDriverId)
		{
			return BladeGameObjHandles[i];
		}
	}

	return GfObjHandle();
}

uint32 event::ObjectPartyList::GetLeaderDriverId() const
{
	if (DriverGameObjHandles.GetSize() > 0 and DriverGameObjHandles[0])
	{
		GfObjAcc GameObjAcc(DriverGameObjHandles[0]);

		return GameObjAcc.GetId();
	}

	return GfDriverId_Rex;
}

bool event::ObjectPartyList::IsInvalidChara(GfObjHandle InGameObjHandle) const
{
	return not InGameObjHandle;
}

bool event::ObjectPartyList::IsTemporaryChara(GfObjHandle InGameObjHandle) const
{
	if (IsInvalidChara(InGameObjHandle))
	{
		return true;
	}

	GfObjAcc GameObjAcc(InGameObjHandle);

	return GfGameEvent::IsTemporaryCharacter(GameObjAcc.GetId());
}
