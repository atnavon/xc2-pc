#include "BgmManager.h"

#include "ObjAreaBgm.h"

#include "gf/GfFieldBgm.h"

void gmk::BgmManager::AddBgmInfo(gmk::BgmInfo* InBgmInfo)
{
	This->BgmInfos.AddFront(InBgmInfo);

	ApplyFieldBgm();
}

void gmk::BgmManager::RemoveBgmInfo(gmk::BgmInfo* InBgmInfo)
{
	if (InBgmInfo and This->BgmInfos.Remove(InBgmInfo))
	{
		ApplyFieldBgm();
	}
}

bool gmk::BgmManager::ContainsBgmInfo(const gmk::BgmInfo* InBgmInfo)
{
	return This->BgmInfos.Contains(InBgmInfo);
}

void gmk::BgmManager::ApplyFieldBgm()
{
	if (gmk::BgmInfo* BgmCondInfo = This->BgmInfos.GetHead())
	{
		GfFieldBgm::SetGimmickBgm(BgmCondInfo->Owner->GetBgmConditionId());
	}
	else
	{
		GfFieldBgm::SetGimmickBgm(0);
	}
}

gmk::BgmManager::BgmManager()
{
}

gmk::BgmManager::~BgmManager()
{
}
