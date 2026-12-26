#include "ObjAreaBgm.h"

#include "Util.h"

#include "bdat/Sheet.h"

gmk::ObjAreaBgm::ObjAreaBgm()
{
}

gmk::ObjAreaBgm::~ObjAreaBgm()
{
	gmk::ObjAreaBgm::Dispose();
}

void gmk::ObjAreaBgm::Create(const gmk::ObjParams& InParams)
{
	gmk::Obj::Create(InParams);

	if (not InParams.Id)
	{
		Dispose();

		return;
	}

	const bdat::Sheet* Sheet = GetSheet();

	BgmConditionId = Sheet->GetUInt16Check("bgmCondition", Params.Id);

	CreateBgmInfos();
}

void gmk::ObjAreaBgm::Dispose()
{
	DisposeBgmInfos();

	Phantom.Dispose();

	BgmConditionId = 0;

	gmk::Obj::Dispose();
}

void gmk::ObjAreaBgm::Update(float InDeltaTime)
{
	gmk::BgmInfo* BgmInfo = FindBgmInfoCondMatched();

	if (ActiveBgmInfo != BgmInfo)
	{
		if (ActiveBgmInfo)
		{
			if (not BgmInfo)
			{
				Phantom.Dispose();
			}
		}
		else
		{
			CreatePhantom();
		}

		gmk::BgmManager::RemoveBgmInfo(ActiveBgmInfo);

		ActiveBgmInfo = BgmInfo;
	}

	if (BgmInfo and not gmk::BgmManager::ContainsBgmInfo(BgmInfo) and Phantom.IsEnter())
	{
		gmk::BgmManager::AddBgmInfo(BgmInfo);
	}
}

void gmk::ObjAreaBgm::IPhantomEventListener_OnEnter(const gmk::PhantomEnterInfo& InEnterInfo)
{
}

void gmk::ObjAreaBgm::IPhantomEventListener_OnLeave(const gmk::PhantomLeaveInfo& InLeaveInfo)
{
	for (gmk::BgmInfo& BgmInfo : BgmInfos)
	{
		gmk::BgmManager::RemoveBgmInfo(&BgmInfo);
	}
}

void gmk::ObjAreaBgm::CreateBgmInfos()
{
	DisposeBgmInfos();

	for (uint32 i = 0; i < RSC_BgmCondition_Condition_COUNT; ++i)
	{
		gmk::BgmInfo& BgmInfo = BgmInfos[i];

		BgmInfo.Owner = this;

		gmk::Util::InitGameCond(BgmInfo.Condition, RSC_BgmCondition_Condition(BgmConditionId, i));
	}
}

void gmk::ObjAreaBgm::DisposeBgmInfos()
{
	for (gmk::BgmInfo& BgmCondInfo : BgmInfos)
	{
		gmk::BgmManager::RemoveBgmInfo(&BgmCondInfo);
	}

	ActiveBgmInfo = nullptr;
}

void gmk::ObjAreaBgm::CreatePhantom()
{
	if (not CanCreateGameObj())
	{
		return;
	}

	Phantom.Create(this, this, false);
}

gmk::BgmInfo* gmk::ObjAreaBgm::FindBgmInfoCondMatched()
{
	for (gmk::BgmInfo& BgmInfo : BgmInfos)
	{
		if (gmk::Util::CheckGameCond(BgmInfo.Condition))
		{
			return &BgmInfo;
		}
	}

	return nullptr;
}

uint32 gmk::ObjAreaBgm::GetBgmConditionId() const
{
	return BgmConditionId;
}
