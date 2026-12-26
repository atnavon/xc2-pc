#include "GfPlayComChainAttack.h"

#include "GfChainAttack.h"
#include "GfGameState.h"
#include "GfSequentialPlay.h"

GfPlayComChainAttack* GfPlayComChainAttack::Create()
{
	return mm::New<GfPlayComChainAttack>(MM_TAG_ALLOC(GfMem_Program));
}

GfPlayComChainAttack::GfPlayComChainAttack()
	: GfPlayCom(GfPlayComType_ChainAttack, true)
{
}

void GfPlayComChainAttack::Start()
{
	FrameCounter = 3;
}

void GfPlayComChainAttack::End()
{
	GfChainAttack::Destroy();
}

bool GfPlayComChainAttack::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (State == 0)
	{
		FrameCounter--;

		if (FrameCounter > 0)
		{
			return false;
		}

		if (not GfSequentialPlay::IsInnerState(GfGameStateType_Event))
		{
			if (GfChainAttack* ChainAttack = GfChainAttack::GetPtr())
			{
				ChainAttack->Start();
			}

			State = 1;

			return false;
		}
	}
	else if (State == 1)
	{
		if (GfChainAttack* ChainAttack = GfChainAttack::GetPtr())
		{
			ChainAttack->Update(InUpdateInfo);

			return false;
		}
	}

	return true;
}
