#include "GfSmallComBattleArenaJingle.h"

#include "GfGameArena.h"
#include "GfReqSmallComManager.h"

GfSmallComHandle GfSmallComBattleArenaJingle::Create(uint32 InBgmId, float InVolume, float InDelay)
{
	return GfReqSmallComManager::AddRequest(mm::New<GfSmallComBattleArenaJingle>(MM_TAG_ALLOC(GfMem_Program), InBgmId, InVolume, InDelay));
}

GfSmallComBattleArenaJingle::GfSmallComBattleArenaJingle(uint32 InBgmId, float InVolume, float InDelay)
	: GfSmallCom(GfSmallComType_BattleArenaJingle)
{
	BgmId = InBgmId;
	Volume = InVolume;
	Delay = InDelay;
}

bool GfSmallComBattleArenaJingle::Update(const fw::UpdateInfo& InUpdateInfo)
{
	GfGameArena::PlayJingle(BgmId, Volume, Delay);

	return true;
}
