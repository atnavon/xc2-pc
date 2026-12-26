#include "GfArenaParty.h"

#include "GfArenaUtil.h"
#include "GfBdat_BTL_ChBtl.h"
#include "GfBdat_CHR_Bl.h"
#include "GfBdat_CHR_Dr.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfGameArena.h"
#include "GfGameBladeKizunaRing.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameUtil.h"
#include "GfReqCommand.h"
#include "GfReqManager.h"
#include "GfSmallComFade.h"

#include "bdat/Sheet.h"

GfArenaParty::GfArenaParty()
{
}

GfArenaParty::~GfArenaParty()
{
}

bool GfArenaParty::SetupParty(const GfArenaStartInfo& InStartInfo)
{
	if (not CheckCondition(InStartInfo))
	{
		return false;
	}

	if (not CheckPartyCount(InStartInfo))
	{
		return false;
	}

	if (not CheckDriver(InStartInfo))
	{
		return false;
	}

	ChangeParty(InStartInfo);
	SetupDriverLimit(InStartInfo);
	SetupBladeLimit(InStartInfo);

	return true;
}

bool GfArenaParty::CheckCondition(const GfArenaStartInfo& InStartInfo)
{
	if (not InStartInfo.ChallengeId)
	{
		return false;
	}

	uint32 ConditionId = BTL_ChBtl_Condition(InStartInfo.ChallengeId);

	return not ConditionId or GfGameCondition::IsCondition(ConditionId);
}

bool GfArenaParty::CheckPartyCount(const GfArenaStartInfo& InStartInfo)
{
	if (not InStartInfo.ChallengeId)
	{
		return false;
	}

	if (BTL_ChBtl_Type(InStartInfo.ChallengeId) == GfArenaChallengeType_ThirdParty)
	{
		return true;
	}

	uint32 JoinNumber = BTL_ChBtl_JoinNumber(InStartInfo.ChallengeId);

	if (JoinNumber == 0)
	{
		return true;
	}

	return GfGameParty::GetDriverCount() <= JoinNumber;
}

bool GfArenaParty::CheckDriver(const GfArenaStartInfo& InStartInfo)
{
	if (not InStartInfo.ChallengeId)
	{
		return false;
	}

	if (BTL_ChBtl_Type(InStartInfo.ChallengeId) == GfArenaChallengeType_ThirdParty)
	{
		return true;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (uint32 DriverId = BTL_ChBtl_Driver(InStartInfo.ChallengeId, i))
		{
			if (mm::OneOf(DriverId, GfDriverId_Shin, GfDriverId_Shin_Pc))
			{
				continue;
			}

			if (not GfDataParty::IsExistDriver(DriverId))
			{
				return false;
			}
		}
	}

	return true;
}

void GfArenaParty::ChangeParty(const GfArenaStartInfo& InStartInfo)
{
	GfSmallComFade::Create(0, 15, mm::Col4::Black);

	while (not GfGameManager::IsFadeOut())
	{
		GfGameArena::Sleep();
	}

	PartyInfo = GfGameParty::GetCurrentPartyInfo();

	bool bShinChallenge = false;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (BTL_ChBtl_Driver(InStartInfo.ChallengeId, i) == GfDriverId_Shin_Challenge)
		{
			bShinChallenge = true;

			break;
		}
	}

	if (bShinChallenge)
	{
		GfPartySetupParams PartySetupParams;
		GfPartyMemberInfo& ShinMemberInfo = PartySetupParams.PartyInfo.Members[0];

		ShinMemberInfo.DriverId = GfDriverId_Shin_Challenge;
		ShinMemberInfo.BladeSlot = 0;
		ShinMemberInfo.BladeIds[0] = CHR_Dr_DefBlade1(GfDriverId_Shin_Challenge);

		GfDataBlade::SetWeaponItemId(GfBladeId_ShinDummy_Challenge, CHR_Bl_DefWeapon(GfBladeId_ShinDummy_Challenge));

		if (uint32 LevelMax = BTL_ChBtl_MaxLevel(InStartInfo.ChallengeId))
		{
			GfDataDriver::SetLevel(GfDriverId_Shin_Challenge, LevelMax);
		}

		GfReqCommand::ReqChangeParty(PartySetupParams);

		while (GfReqManager::IsExistCommand())
		{
			GfGameArena::Sleep();
		}

		for (const GfPartyMemberInfo& MemberInfo : PartyInfo.Members)
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(MemberInfo.DriverId);

			for (uint32 i = 0; i < BladeSlotCount; ++i)
			{
				if (MemberInfo.BladeIds[i])
				{
					GfDataBlade::SetUnselect(MemberInfo.BladeIds[i], true);
				}
			}
		}
	}
}

void GfArenaParty::SetupDriverLimit(const GfArenaStartInfo& InStartInfo)
{
	GfArenaUtil::SetupDriverLimit(LimitInfo, InStartInfo);

	for (const GfArenaDriverLimitInfo& DriverInfo : LimitInfo.Drivers)
	{
		GfDataDriver::SetLevel(DriverInfo.DriverId, DriverInfo.NewLevel);
	}

	GfGameArena::GetMenuInfo().LimitInfo.Drivers = LimitInfo.Drivers;
}

void GfArenaParty::RestoreDriverLimit()
{
	for (const GfPartyMemberInfo& MemberInfo : PartyInfo.Members)
	{
		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(MemberInfo.DriverId);

		for (uint32 i = 0; i < BladeSlotCount; ++i)
		{
			if (MemberInfo.BladeIds[i])
			{
				GfDataBlade::SetUnselect(MemberInfo.BladeIds[i], false);
			}
		}
	}

	for (const GfArenaDriverLimitInfo& DriverInfo : LimitInfo.Drivers)
	{
		GfDataDriver::SetLevel(DriverInfo.DriverId, DriverInfo.PrevLevel);
	}

	GfPartySetupParams PartySetupParams;

	PartySetupParams.PartyInfo = PartyInfo;

	GfGameParty::SetupParty(PartySetupParams);

	LimitInfo.Drivers.Clear();
	LimitInfo.Blades.Clear();

	GfGameArena::GetMenuInfo().LimitInfo = LimitInfo;
}

void GfArenaParty::SetupBladeLimit(const GfArenaStartInfo& InStartInfo)
{
	GfArenaUtil::SetupBladeLimit(LimitInfo, InStartInfo);

	GfGameArena::GetMenuInfo().LimitInfo.Blades = LimitInfo.Blades;
}

void GfArenaParty::AddFieldBlade()
{
	for (uint32 IterBladeId : CHR_Bl)
	{
		if (CHR_Bl_OnlyChBtl(IterBladeId)
			and GfGameUtil::IsEnableBladeDlc(IterBladeId)
			and GfDataBlade::IsActivateUnuse(IterBladeId))
		{
			GfDataBlade::SetActivateReserve(IterBladeId);
			GfGameBladeKizunaRing::RefreshAchievementCount(IterBladeId);
		}
	}
}

void GfArenaParty::RemoveFieldBlade()
{
	for (uint32 IterBladeId : CHR_Bl)
	{
		if (CHR_Bl_OnlyChBtl(IterBladeId)
			and GfGameUtil::IsEnableBladeDlc(IterBladeId)
			and not GfDataBlade::IsActivateUnuse(IterBladeId)
			and not (mm::OneOf(IterBladeId, GfBladeId_Shulk, GfBladeId_Fiorung) and GfGameManager::IsEnableShulkFiorungField())
			and not (IterBladeId == GfBladeId_Elma and GfGameManager::IsEnableElmaField()))
		{
			GfDataDriver::UnsetBlade(IterBladeId);
			GfDataBlade::SetActivateUnuse(IterBladeId);
		}
	}

	GfGameUtil::ExecPartyBladeFollow(false, true);
}

uint32 GfArenaParty::GetWeaponDamage(const GfArenaStartInfo& InStartInfo, GfObjHandle InObjHandle) const
{
	GfDataObjAcc DriverDataAcc(InObjHandle);

	return GfArenaUtil::GetWeaponDamage(InStartInfo, DriverDataAcc.GetBladeId());
}
