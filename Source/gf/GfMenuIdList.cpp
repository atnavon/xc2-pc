#include "GfMenuIdList.h"

#include "GfBdat_MNU_ShopChange.h"
#include "GfBdat_MNU_ShopChangeNopon.h"
#include "GfDataMercenaries.h"
#include "GfDataShop.h"
#include "GfGameCondition.h"
#include "GfMenuCommon.h"
#include "GfMenuObjUtil.h"

#include "bdat/Sheet.h"

#include "mm/InlineVector.h"

GfMenuIdList* GfMenuIdList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuIdList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuIdList::GfMenuIdList()
	: ui::ListInfo<GfMenuIdInfo>(GfMem_Program)
{
}

void GfMenuIdList::SetupShopExchangeTask(const GfMenuIdListShopExchangeParams& InParams)
{
	Initialize(GfMem_Program, InParams);

	if (not GfDataShop::IsValid(InParams.ShopId))
	{
		return;
	}

	if (GfDataShop::GetType(InParams.ShopId) != GfShopType_Exchange)
	{
		return;
	}

	if (InParams.ShopId == GfShopId_NoponstoneExchange)
	{
		for (uint32 IterNoponExchangeId : MNU_ShopChangeNopon)
		{
			if (uint32 ConditionId = MNU_ShopChangeNopon_Condition(IterNoponExchangeId))
			{
				if (not GfGameCondition::IsCondition(ConditionId))
				{
					continue;
				}
			}

			if (uint32 ConditionId2 = MNU_ShopChangeNopon_Condition2(IterNoponExchangeId))
			{
				if (not GfGameCondition::IsCondition(ConditionId2))
				{
					continue;
				}
			}

			if (uint32 TaskId = MNU_ShopChangeNopon_TaskSet(IterNoponExchangeId))
			{
				AddId(TaskId);
			}
		}
	}
	else if (uint32 ShopExchangeId = GfDataShop::GetTableId(InParams.ShopId))
	{
		for (uint32 i = 0; i < MNU_ShopChange_DefTaskSet_COUNT; ++i)
		{
			if (uint32 TaskId = MNU_ShopChange_DefTaskSet(ShopExchangeId, i))
			{
				AddId(TaskId);
			}
		}

		for (uint32 i = 0; i < MNU_ShopChange_AddTaskSet_COUNT; ++i)
		{
			if (uint32 TaskId = MNU_ShopChange_AddTaskSet(ShopExchangeId, i))
			{
				if (GfGameCondition::IsCondition(MNU_ShopChange_AddCondition(ShopExchangeId, i)))
				{
					AddId(TaskId);
				}
			}
		}
	}
}

void GfMenuIdList::SetupMercenaryZone(const GfMenuIdListMercenaryZoneParams& InParams)
{
	Initialize(GfMem_Program, InParams);

	struct ZoneInfo
	{
		uint16 ZoneId;
		uint16 MenuConditionId;
	};

	static constexpr ZoneInfo ZoneInfos[] =
	{
		{ GfZoneId_Avaritia, GfMenuConditionId_AvaritiaMercEnable },
		{ GfZoneId_Gula, GfMenuConditionId_GulaMercEnable },
		{ GfZoneId_Invidia, GfMenuConditionId_InvidiaMercEnable },
		{ GfZoneId_Superbia, GfMenuConditionId_SuperbiaMercEnable },
		{ GfZoneId_Liberalitas, GfMenuConditionId_LiberalitasMercEnable },
		{ GfZoneId_Acedia, GfMenuConditionId_AcediaMercEnable },
		{ GfZoneId_Luxuria, GfMenuConditionId_LuxuriaMercEnable },
	};

	for (uint32 i = 0; i < mm::CountOf(ZoneInfos); ++i)
	{
		if (InParams.bCheckCondition)
		{
			if (not GfMenuObjUtil::CheckMenuCondition(ZoneInfos[i].MenuConditionId))
			{
				continue;
			}
		}

		mm::InlineVector<uint16, 500> MissionList;

		if (GfDataMercenaries::GetZoneMission(MissionList, ZoneInfos[i].ZoneId))
		{
			AddId(ZoneInfos[i].ZoneId, 0);
		}
	}
}

void GfMenuIdList::SetupMercenaryMission(const GfMenuIdListMercenaryMissionParams& InParams)
{
	Initialize(GfMem_Program, InParams);

	mm::InlineVector<uint16, 500> MissionList;

	GfDataMercenaries::GetZoneMission(MissionList, InParams.ZoneId);

	for (uint16 MissionId : MissionList)
	{
		AddId(MissionId);
	}

	Sort([](const GfMenuIdInfo& InItem1, const GfMenuIdInfo& InItem2)
	{
		bool bComplete1 = GfDataMercenaries::IsOrderOnlyOne(InItem1.Id) and GfDataMercenaries::IsMissionCompleteFlag(InItem1.Id);
		bool bComplete2 = GfDataMercenaries::IsOrderOnlyOne(InItem2.Id) and GfDataMercenaries::IsMissionCompleteFlag(InItem2.Id);

		if (bComplete1 != bComplete2)
		{
			return not bComplete1;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuIdList::SortByUserData(bool bInDescending)
{
	if (IsEmpty())
	{
		return;
	}

	if (bInDescending)
	{
		Sort([](const GfMenuIdInfo& InItem1, const GfMenuIdInfo& InItem2)
		{
			if (InItem1.UserData != InItem2.UserData)
			{
				return InItem1.UserData > InItem2.UserData;
			}

			return InItem1.Id < InItem2.Id;
		});
	}
	else
	{
		Sort([](const GfMenuIdInfo& InItem1, const GfMenuIdInfo& InItem2)
		{
			if (InItem1.UserData != InItem2.UserData)
			{
				return InItem1.UserData < InItem2.UserData;
			}

			return InItem1.Id < InItem2.Id;
		});
	}
}

void GfMenuIdList::AddId(uint32 InId, uint32 InSortKey)
{
	GfMenuIdInfo IdInfo;

	IdInfo.Id = InId;
	IdInfo.UserData = InSortKey;

	AddContents(IdInfo);
}

uint32 GfMenuIdList::GetSelectId() const
{
	return GetId(NO_INDEX, false);
}

uint32 GfMenuIdList::GetId(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Id;
}
