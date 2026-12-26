#include "GfPlayComResetBlade.h"

#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfMenuManager.h"
#include "GfObjAcc.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSequentialPlay.h"

#include "mm/InlineVector.h"

GfPlayComResetBlade* GfPlayComResetBlade::Create(uint32 InPartyIndex, uint32 InBladeSlot)
{
	return mm::New<GfPlayComResetBlade>(MM_TAG_ALLOC(GfMem_Program), InPartyIndex, InBladeSlot);
}

bool GfPlayComResetBlade::IsPlaying(uint32 InPartyIndex)
{
	return ActivePartyIndices.Contains(InPartyIndex);
}

GfPlayComResetBlade::GfPlayComResetBlade(uint32 InPartyIndex, uint32 InBladeSlot)
	: GfPlayCom(GfPlayComType_ResetBlade, true)
{
	PartyIndex = InPartyIndex;
	BladeSlot = InBladeSlot;

	if (InPartyIndex < GF_PARTY_ACTIVE_MAX)
	{
		ActivePartyIndices.Add(InPartyIndex);
	}
}

GfPlayComResetBlade::~GfPlayComResetBlade()
{
	ActivePartyIndices.Remove(PartyIndex);
}

void GfPlayComResetBlade::Start()
{
	DelayFrameCounter = 3;
}

bool GfPlayComResetBlade::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bReqDispatched)
	{
		if (GfReqManager::IsValid(ReqHandle))
		{
			return false;
		}

		ReqHandle = GfReqHandle();

		return true;
	}

	if (GfGameManager::IsBattle())
	{
		return true;
	}

	if (PartyIndex < GF_PARTY_ACTIVE_MAX)
	{
		GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(PartyIndex));

		if (DriverObjAcc.IsBattle())
		{
			return true;
		}
	}

	--DelayFrameCounter;

	if (DelayFrameCounter <= 0 and not GfSequentialPlay::IsSequenceSpecialAction())
	{
		ReqHandle = GfReqCommand::ReqChangeBladeSlot(PartyIndex, BladeSlot, true);
		bReqDispatched = true;
	}

	return false;
}

uint32 GfPlayComResetBlade::GetPartyIndex() const
{
	return PartyIndex;
}
