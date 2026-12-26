#pragma once

#include "gmk.h"

#include "Common.h"

#include "mm/IntrusiveList.h"
#include "mm/PtrSingleton.h"

MM_NAMESPACE(gmk)

struct BgmInfo
{
	MM_INTRUSIVE_LIST_OBJ(gmk::BgmInfo);
	gmk::ObjAreaBgm* Owner = nullptr;
	gmk::GameCond Condition;
};

class BgmManager : public mm::PtrSingleton<gmk::BgmManager>
{
public:
	static void AddBgmInfo(gmk::BgmInfo* InBgmInfo);
	static void RemoveBgmInfo(gmk::BgmInfo* InBgmInfo);
	static bool ContainsBgmInfo(const gmk::BgmInfo* InBgmInfo);
	static void ApplyFieldBgm();

	BgmManager();
	virtual ~BgmManager() override;

private:
	mm::IntrusiveList<gmk::BgmInfo> BgmInfos;
};

MM_NAMESPACE_END()
