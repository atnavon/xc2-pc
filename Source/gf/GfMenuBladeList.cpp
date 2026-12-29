#include "GfMenuBladeList.h"

#include "GfDataAoc.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataFlags.h"
#include "GfDataHana.h"
#include "GfDataMenu.h"
#include "GfDataMercenaries.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfDataUtil.h"
#include "GfGameManager.h"
#include "GfGameUtil.h"
#include "GfMenuCommon.h"
#include "GfMenuManager.h"
#include "GfMenuObjUtil.h"
#include "GfMomoManager.h"
#include "GfObjCommon.h"

#include "bdat/Sheet.h"

#include "mm/InlineVector.h"

static void AddBladeIds(GfMenuBladeList* InBladeList, const GfBladeIdList& InBladeIds)
{
	for (uint32 BladeId : InBladeIds)
	{
		GfMenuBladeInfo BladeInfo;

		BladeInfo.Id = BladeId;
		BladeInfo.DriverId = GfDataBlade::GetCreatorDriverId(BladeId);

		InBladeList->AddContents(BladeInfo);
	}
}

GfMenuBladeList* GfMenuBladeList::Create(const mm::CallInfo& InCallInfo)
{
	return mm::New<GfMenuBladeList>(mm::AllocHandle(GfMem_Program, InCallInfo));
}

GfMenuBladeList::GfMenuBladeList()
	: ui::ListInfo<GfMenuBladeInfo>(GfMem_Program)
{
}

GfMenuBladeList::~GfMenuBladeList()
{
}

void GfMenuBladeList::SetupFromDriver(const GfMenuBladeListDriverParams& InParams)
{
	GfBladeIdList BladeIds;

	switch (InParams.Type)
	{
		case GfMenuBladeListDriverType_All:
		{
			GfDataBlade::GetListPartyForm(BladeIds);
			GfDataBlade::GetListReserve(BladeIds);

			uint32 MercenaryTeamCount = GfDataMercenaries::GetTeamCount();

			for (uint32 i = 0; i < MercenaryTeamCount; ++i)
			{
				if (const GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamDataByIndex(i))
				{
					for (uint32 BladeId : TeamData->BladeIds)
					{
						if (BladeId and not BladeIds.Contains(BladeId))
						{
							BladeIds.Add(BladeId);
						}
					}
				}
			}

			break;
		}
		case GfMenuBladeListDriverType_Driver:
		{
			GfMenuObjUtil::GetDriverBladeIds(InParams.DriverId, BladeIds, InParams.bKeepInvalid);

			break;
		}
		case GfMenuBladeListDriverType_Reserve:
		{
			GfDataBlade::GetListReserve(BladeIds);

			break;
		}
		case GfMenuBladeListDriverType_Party:
		{
			GfDriverIdList DriverIds;

			GfDataDriver::GetListPartyAll(DriverIds);

			for (uint32 DriverId : DriverIds)
			{
				GfMenuObjUtil::GetDriverBladeIds(DriverId, BladeIds, InParams.bKeepInvalid);
			}

			break;
		}
	}

	if (InParams.Type != GfMenuBladeListDriverType_Party and InParams.DriverId)
	{
		BladeIds.RemoveAllWhere([&](uint32 IterBladeId)
		{
			if (mm::OneOf(InParams.DriverId, GfDriverId_Tora, GfDriverId_Vandamme) or not GfDataBlade::IsFreeEngage(IterBladeId))
			{
				if (GfMenuObjUtil::IsValidBlade(IterBladeId) and not GfGameUtil::IsDriverEquipBlade(InParams.DriverId, IterBladeId))
				{
					return true;
				}
			}

			return false;
		});
	}

	BladeIds.RemoveAllWhere([&](uint32 IterBladeId)
	{
		if (InParams.bExcludeHana)
		{
			if (GfDataHana::IsValid(IterBladeId))
			{
				return true;
			}
		}

		if (IterBladeId == GfBladeId_Homura)
		{
			if (GfDataBlade::IsHikariCurrent())
			{
				return true;
			}
		}
		else if (IterBladeId == GfBladeId_Hikari)
		{
			if (not GfDataBlade::IsHikariCurrent())
			{
				return true;
			}
		}
		else if (IterBladeId == GfBladeId_Pneuma)
		{
			return true;
		}
		else if (IterBladeId == GfBladeId_Zantetsu_Metsu)
		{
			return true;
		}

		if (GfDataBlade::IsDisableMomo(IterBladeId))
		{
			return true;
		}

		if (GfDataBlade::IsFreeEngage(IterBladeId))
		{
			if (uint32 DriverId = GfDataBlade::GetDriverId(IterBladeId))
			{
				if (GfDataDriver::IsActivateUnuse(DriverId))
				{
					return true;
				}
			}
		}

		return false;
	});

	if (InParams.bBladeSetFilter)
	{
		GfBladeIdList DriverBladeIds;

		GfMenuObjUtil::GetDriverBladeIds(InParams.DriverId, DriverBladeIds, false);

		BladeIds.RemoveAllWhere([&](uint32 IterBladeId)
		{
			if (IterBladeId == GfBladeId_Homura)
			{
				if (InParams.DriverId != GfDriverId_Rex or (not DriverBladeIds.Contains(GfBladeId_Homura) and DriverBladeIds.Contains(GfBladeId_Hikari)))
				{
					return true;
				}
			}
			else if (IterBladeId == GfBladeId_Hikari)
			{
				if (InParams.DriverId != GfDriverId_Rex or (not DriverBladeIds.Contains(GfBladeId_Hikari) and DriverBladeIds.Contains(GfBladeId_Homura)))
				{
					return true;
				}
			}

			return false;
		});
	}

	Initialize(GfMem_Program, InParams);

	AddBladeIds(this, BladeIds);
}

void GfMenuBladeList::SetupFromTeam(const GfMenuBladeListTeamParams& InParams)
{
	GfBladeIdList BladeIds;

	switch (InParams.Type)
	{
		case GfMenuBladeListTeamType_MercTeam:
		{
			if (GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamData(InParams.MercTeamId))
			{
				for (uint32 i = 0; i < GF_MERC_TEAM_BLADE_MAX; ++i)
				{
					uint32 BladeId = TeamData->BladeIds[i];

					if (InParams.bEmptySpots or BladeId)
					{
						BladeIds.Add(BladeId);
					}
				}
			}

			break;
		}
		case GfMenuBladeListTeamType_Party:
		{
			for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
			{
				if (uint32 DriverId = GfDataParty::GetDriverId(i))
				{
					for (uint32 j = 0; j < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++j)
					{
						uint32 BladeId = GfDataDriver::GetBladeId(DriverId, j);

						if (InParams.bEmptySpots or BladeId)
						{
							BladeIds.Add(BladeId);
						}
					}
				}
			}

			break;
		}
		case GfMenuBladeListTeamType_MercAll:
		{
			uint32 TeamCount = GfDataMercenaries::GetTeamCount();

			for (uint32 i = 0; i < TeamCount; ++i)
			{
				if (GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamDataByIndex(i))
				{
					for (uint32 j = 0; j < GF_MERC_TEAM_BLADE_MAX; ++j)
					{
						uint32 BladeId = TeamData->BladeIds[j];

						if (InParams.bEmptySpots or BladeId)
						{
							BladeIds.Add(BladeId);
						}
					}
				}
				else if (InParams.bEmptySpots)
				{
					for (uint32 j = 0; j < GF_MERC_TEAM_BLADE_MAX; ++j)
					{
						BladeIds.Add(0);
					}
				}
			}

			break;
		}
		case GfMenuBladeListTeamType_MercReserve:
		{
			GfDataBlade::GetListPartyForm(BladeIds);
			GfDataBlade::GetListReserve(BladeIds);

			BladeIds.RemoveAllWhere([](uint32 IterBladeId)
			{
				if (GfMenuObjUtil::IsScenarioBlade(IterBladeId)
					and not mm::OneOf(IterBladeId, GfBladeId_Suzaku, GfBladeId_Wadatsumi))
				{
					return true;
				}

				if (GfDataBlade::IsActivateDriver(IterBladeId) and GfDataDriver::IsActivateUnuse(GfDataBlade::GetDriverId(IterBladeId)))
				{
					return true;
				}

				if (IterBladeId == GfBladeId_Pneuma)
				{
					return true;
				}

				if (mm::OneOf(IterBladeId, GfBladeId_Shulk, GfBladeId_Fiorung))
				{
					return not GfGameUtil::IsEnableBladeDlc(GfBladeId_Shulk) or not GfGameManager::IsEnableShulkFiorungField();
				}

				if (IterBladeId == GfBladeId_Elma)
				{
					return not GfGameUtil::IsEnableBladeDlc(GfBladeId_Elma) or not GfGameManager::IsEnableElmaField();
				}

				return GfDataBlade::IsDisableMomo(IterBladeId);
			});

			if (InParams.bEmptySpots)
			{
				uint32 ReserveMax = GfDataMercenaries::GetReserveMax();

				for (uint32 i = BladeIds.GetSize(); i < ReserveMax; ++i)
				{
					BladeIds.Add(0);
				}
			}

			break;
		}
	}

	Initialize(GfMem_Program, InParams);

	AddBladeIds(this, BladeIds);
}

void GfMenuBladeList::SetupFromReleasable(const GfMenuBladeListReleasableParams& InParams)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListPartyForm(BladeIds);
	GfDataBlade::GetListReserve(BladeIds);

	BladeIds.RemoveAllWhere([](uint32 IterBladeId)
	{
		if (uint32 DriverId = GfDataBlade::GetDriverId(IterBladeId))
		{
			if (GfDataDriver::IsActivateUnuse(DriverId))
			{
				return true;
			}
		}

		return false;
	});

	uint32 TeamCount = GfDataMercenaries::GetTeamCount();

	for (uint32 i = 0; i < TeamCount; ++i)
	{
		if (const GfMercenaryTeamData* TeamData = GfDataMercenaries::GetTeamDataByIndex(i))
		{
			for (uint32 j = 0; j < GF_MERC_TEAM_BLADE_MAX; ++j)
			{
				if (GfMenuObjUtil::IsValidBlade(TeamData->BladeIds[j]))
				{
					BladeIds.Add(TeamData->BladeIds[j]);
				}
			}
		}
	}

	BladeIds.RemoveAllWhere([](uint32 IterBladeId)
	{
		if (IterBladeId == GfBladeId_Pneuma)
		{
			return true;
		}
		else if (IterBladeId == GfBladeId_Zantetsu_Metsu)
		{
			return true;
		}
		else if (IterBladeId == GfBladeId_Hikari and not GfDataBlade::IsHikariCurrent())
		{
			return true;
		}
		else if (IterBladeId == GfBladeId_Homura and GfDataBlade::IsHikariCurrent())
		{
			return true;
		}

		return GfDataBlade::IsDisableMomo(IterBladeId);
	});

	Initialize(GfMem_Program, InParams);

	AddBladeIds(this, BladeIds);
}

void GfMenuBladeList::SetupFromBook(const GfMenuBladeListBookParams& InParams)
{
	GfBladeIdList BladeIds;

	GfDataBlade::GetListRegular(BladeIds);
	GfDataBlade::GetListRare(BladeIds);

	BladeIds.RemoveAllWhere([](uint32 IterBladeId)
	{
		if (IterBladeId == GfBladeId_Pneuma)
		{
			return true;
		}
		else if (IterBladeId == GfBladeId_Zantetsu_Metsu)
		{
			return true;
		}
		else if (IterBladeId == GfBladeId_Kubira_Powered)
		{
			return true;
		}
		else if (IterBladeId == GfBladeId_T_Elos)
		{
			return true;
		}
		else if (GfMomoManager::IsMomo(IterBladeId))
		{
			return true;
		}
		else if (GfDataBlade::IsIraBlade(IterBladeId))
		{
			if (not GfGameUtil::IsEnableIraBlade())
			{
				return true;
			}
		}

		return false;
	});

	if (GfDataAoc::IsInstalled(GfDataAocType_RareBladePack))
	{
		BladeIds.Add(GfBladeId_Hanabuster);
	}

	if (GfDataAoc::IsInstalled(GfDataAocType_ChallengeModePack))
	{
		BladeIds.Add(GfBladeId_Shulk);
		BladeIds.Add(GfBladeId_Fiorung);
	}

	if (GfDataAoc::IsInstalled(GfDataAocType_RareBladePack))
	{
		BladeIds.Add(GfBladeId_Hibana);
		BladeIds.Add(GfBladeId_Kamuya);
		BladeIds.Add(GfBladeId_Elma);
	}

	if (GfMomoManager::IsEnable())
	{
		BladeIds.Add(GfBladeId_Momo);
		BladeIds.Add(GfBladeId_MomoImaginary);
	}

	Initialize(GfMem_Program, InParams);

	AddBladeIds(this, BladeIds);
}

void GfMenuBladeList::Sort(uint32 InSortId, bool bInReverse)
{
	if (InSortId == GfMenuSortId_Time)
	{
		SortByTime(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Name)
	{
		SortByName(bInReverse);
	}
	else if (InSortId == GfMenuSortId_Rarity)
	{
		SortByRarity(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_WeaponType)
	{
		SortByWeaponType(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Attribute)
	{
		SortByAttribute(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Creator)
	{
		SortByCreator(not bInReverse);
	}
	else if (InSortId == GfMenuSortId_Gender)
	{
		SortByGender(bInReverse);
	}
	else if (InSortId == GfMenuSortId_FavoriteDescending)
	{
		SortByFavorite(true);
	}
	else if (InSortId == GfMenuSortId_FavoriteAscending)
	{
		SortByFavorite(false);
	}
	else if (InSortId == GfMenuSortId_TrustDescending)
	{
		SortByTrust(true);
	}
	else if (InSortId == GfMenuSortId_TrustAscending)
	{
		SortByTrust(false);
	}
	else if (InSortId > GfMenuSortId_FieldSkillStart)
	{
		SortByFieldSkill(InSortId - GfMenuSortId_FieldSkillStart);
	}
}

void GfMenuBladeList::SortByTime(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		uint32 Time1 = GfDataBlade::GetBornTime(InItem1.Id);
		uint32 Time2 = GfDataBlade::GetBornTime(InItem2.Id);

		if (Time1 != Time2)
		{
			return bInDescending ? (Time1 > Time2) : (Time1 < Time2);
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByName(bool bInDescending)
{
	const char* SortKeyName = GfDataMenu::GetSortKeyName();

	ui::ListInfo<GfMenuBladeInfo>::Sort([SortKeyName, bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		uint32 DataId1;
		uint32 DataId2;
		const bdat::Sheet* DataSheet1 = GfDataMenu::GetBladeDataSheet(InItem1.Id, DataId1);
		const bdat::Sheet* DataSheet2 = GfDataMenu::GetBladeDataSheet(InItem2.Id, DataId2);
		uint32 SortKey1;
		uint32 SortKey2;

		if (DataSheet1 and DataSheet2 and DataId1 and DataId2)
		{
			SortKey1 = DataSheet1->GetUInt32(SortKeyName, DataId1);
			SortKey2 = DataSheet2->GetUInt32(SortKeyName, DataId2);
		}
		else
		{
			SortKey1 = InItem1.Id;
			SortKey2 = InItem2.Id;
		}

		if (SortKey1 != SortKey2)
		{
			return bInDescending ? (SortKey1 > SortKey2) : (SortKey1 < SortKey2);
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByRarity(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		uint32 Rarity1 = GfDataBlade::GetRarity(InItem1.Id);
		uint32 Rarity2 = GfDataBlade::GetRarity(InItem2.Id);

		if (Rarity1 != Rarity2)
		{
			return bInDescending ? (Rarity1 > Rarity2) : (Rarity1 < Rarity2);
		}

		uint32 Rank1 = GfDataBlade::GetRank(InItem1.Id);
		uint32 Rank2 = GfDataBlade::GetRank(InItem2.Id);

		if (Rank1 != Rank2)
		{
			return bInDescending ? (Rank1 > Rank2) : (Rank1 < Rank2);
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByWeaponType(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		uint32 WeaponTypeId1 = GfDataBlade::GetWeaponTypeId(InItem1.Id);
		uint32 WeaponTypeId2 = GfDataBlade::GetWeaponTypeId(InItem2.Id);

		if (WeaponTypeId1 != WeaponTypeId2)
		{
			return bInDescending ? (WeaponTypeId1 > WeaponTypeId2) : (WeaponTypeId1 < WeaponTypeId2);
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByAttribute(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		GfAttribute Attribute1 = GfDataBlade::GetAttribute(InItem1.Id);
		GfAttribute Attribute2 = GfDataBlade::GetAttribute(InItem2.Id);

		if (Attribute1 != Attribute2)
		{
			return bInDescending ? (Attribute1 > Attribute2) : (Attribute1 < Attribute2);
		}

		return InItem1.Id < InItem2.Id;
	});
}

static uint32 GetDriverPriority(uint32 InDriverId)
{
	switch (InDriverId)
	{
		case GfDriverId_Rex:
			return 0;
		case GfDriverId_Nia:
			return 1;
		case GfDriverId_Sieg:
			return 5;
		case GfDriverId_Tora:
			return 2;
		case GfDriverId_Vandamme:
			return 3;
		case GfDriverId_Melef:
			return 4;
	}

	return 6;
}

void GfMenuBladeList::SortByCreator(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		uint32 DriverPriority1 = GetDriverPriority(InItem1.DriverId);
		uint32 DriverPriority2 = GetDriverPriority(InItem2.DriverId);

		if (DriverPriority1 != DriverPriority2)
		{
			return DriverPriority1 < DriverPriority2;
		}

		uint32 Attribute1 = GfDataBlade::GetAttribute(InItem1.Id);
		uint32 Attribute2 = GfDataBlade::GetAttribute(InItem2.Id);

		if (Attribute1 != Attribute2)
		{
			return Attribute1 < Attribute2;
		}

		uint32 Rarity1 = GfDataBlade::GetRarity(InItem1.Id);
		uint32 Rarity2 = GfDataBlade::GetRarity(InItem2.Id);

		if (Rarity1 != Rarity2)
		{
			return Rarity1 > Rarity2;
		}

		uint32 Rank1 = GfDataBlade::GetRank(InItem1.Id);
		uint32 Rank2 = GfDataBlade::GetRank(InItem2.Id);

		if (Rank1 != Rank2)
		{
			return Rank1 > Rank2;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByGender(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		GfGender Gender1 = GfDataBlade::GetGender(InItem1.Id);
		GfGender Gender2 = GfDataBlade::GetGender(InItem2.Id);

		if (Gender1 != Gender2)
		{
			return bInDescending ? (Gender1 > Gender2) : (Gender1 < Gender2);
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByFavorite(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		bool bFavorite1 = GfDataBlade::IsFavorite(InItem1.Id);
		bool bFavorite2 = GfDataBlade::IsFavorite(InItem2.Id);

		if (bFavorite1 != bFavorite2)
		{
			return bInDescending ? (bFavorite1 and not bFavorite2) : (not bFavorite1 and bFavorite2);
		}

		uint32 Time1 = GfDataBlade::GetBornTime(InItem1.Id);
		uint32 Time2 = GfDataBlade::GetBornTime(InItem2.Id);

		if (Time1 != Time2)
		{
			return Time1 > Time2;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByTrust(bool bInDescending)
{
	ui::ListInfo<GfMenuBladeInfo>::Sort([bInDescending](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		uint32 Trust1 = GfDataBlade::GetTrustRank(InItem1.Id);
		uint32 Trust2 = GfDataBlade::GetTrustRank(InItem2.Id);

		if (Trust1 != Trust2)
		{
			return bInDescending ? (Trust1 > Trust2) : (Trust1 < Trust2);
		}

		uint32 Rarity1 = GfDataBlade::GetRarity(InItem1.Id);
		uint32 Rarity2 = GfDataBlade::GetRarity(InItem2.Id);

		if (Rarity1 != Rarity2)
		{
			return Rarity1 > Rarity2;
		}

		uint32 Rank1 = GfDataBlade::GetRank(InItem1.Id);
		uint32 Rank2 = GfDataBlade::GetRank(InItem2.Id);

		if (Rank1 != Rank2)
		{
			return Rank1 > Rank2;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::SortByFieldSkill(uint32 InFieldSkillId)
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuBladeInfo& BladeInfo = GetContents(i);
		GfDataObjAcc BladeDataAcc(GfObjType_Blade, BladeInfo.Id);

		BladeInfo.UserData = 0;

		for (uint32 j = 0; j < GF_BLADE_FIELD_SKILL_MAX; ++j)
		{
			if (BladeDataAcc.GetBladeFieldSkillId(j) == InFieldSkillId)
			{
				BladeInfo.UserData = BladeDataAcc.GetBladeFieldSkillLevel(j);

				break;
			}
		}
	}

	ui::ListInfo<GfMenuBladeInfo>::Sort([](const GfMenuBladeInfo& InItem1, const GfMenuBladeInfo& InItem2)
	{
		if (InItem1.UserData != InItem2.UserData)
		{
			return InItem1.UserData > InItem2.UserData;
		}

		uint32 DriverPriority1 = GetDriverPriority(InItem1.DriverId);
		uint32 DriverPriority2 = GetDriverPriority(InItem2.DriverId);

		if (DriverPriority1 != DriverPriority2)
		{
			return DriverPriority1 < DriverPriority2;
		}

		uint32 Rarity1 = GfDataBlade::GetRarity(InItem1.Id);
		uint32 Rarity2 = GfDataBlade::GetRarity(InItem2.Id);

		if (Rarity1 != Rarity2)
		{
			return Rarity1 > Rarity2;
		}

		uint32 Rank1 = GfDataBlade::GetRank(InItem1.Id);
		uint32 Rank2 = GfDataBlade::GetRank(InItem2.Id);

		if (Rank1 != Rank2)
		{
			return Rank1 > Rank2;
		}

		return InItem1.Id < InItem2.Id;
	});
}

void GfMenuBladeList::UpdateOwner()
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		GfMenuBladeInfo& BladeInfo = GetContents(i);

		BladeInfo.DriverId = GfDataBlade::GetCreatorDriverId(BladeInfo.Id);
	}
}

uint32 GfMenuBladeList::GetSelectId() const
{
	return GetId(NO_INDEX, false);
}

uint32 GfMenuBladeList::GetId(uint32 InIndex, bool bInPageRelative) const
{
	return GetContents(InIndex, bInPageRelative).Id;
}

uint32 GfMenuBladeList::FindId(uint32 InId) const
{
	for (uint32 i = 0; i < GetSize(); ++i)
	{
		if (GetId(i) == InId)
		{
			return i;
		}
	}

	return NO_INDEX;
}
