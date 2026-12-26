#include "GfPlayComBattleChallenge.h"

#include "GfEventManager.h"
#include "GfGameArena.h"

GfPlayComBattleChallenge* GfPlayComBattleChallenge::Create(const GfArenaStartInfo& InStartInfo)
{
	return mm::New<GfPlayComBattleChallenge>(MM_TAG_ALLOC(GfMem_Program), InStartInfo);
}

GfPlayComBattleChallenge::GfPlayComBattleChallenge(const GfArenaStartInfo& InStartInfo)
	: GfPlayCom(GfPlayComType_BattleChallenge, false)
{
	StartInfo = InStartInfo;
}

void GfPlayComBattleChallenge::Start()
{
	GfEventManager::AddListener(this);
	GfGameArena::Start(StartInfo);
}

void GfPlayComBattleChallenge::End()
{
	GfEventManager::RemoveListener(this);
}

bool GfPlayComBattleChallenge::Update(const fw::UpdateInfo& InUpdateInfo, bool bInExiting)
{
	if (bInExiting)
	{
		return true;
	}

	if (GfGameArena::IsPlayEvent())
	{
		return true;
	}

	if (bExit)
	{
		return true;
	}

	return false;
}

void GfPlayComBattleChallenge::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpFadeOut)
	{
		bExit = true;
	}
}
