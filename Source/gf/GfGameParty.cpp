#include "GfGameParty.h"

#include "GfAppendHandles.h"
#include "GfComProperty.h"
#include "GfDataBlade.h"
#include "GfDataDriver.h"
#include "GfDataObjAcc.h"
#include "GfDataParty.h"
#include "GfEventManager.h"
#include "GfGameManager.h"
#include "GfGameMount.h"
#include "GfGameObjManager.h"
#include "GfGamePlayerFormation.h"
#include "GfGameScene.h"
#include "GfGameUtil.h"
#include "GfManager.h"
#include "GfMessage.h"
#include "GfMomoManager.h"
#include "GfMountManager.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjFactory.h"
#include "GfObjManager.h"
#include "GfObjSetupBlade.h"
#include "GfObjSetupDriver.h"
#include "GfObjSetupWeapon.h"
#include "GfObjUtil.h"
#include "GfReqSmallComManager.h"
#include "GfSaveData.h"
#include "GfSmallCom.h"
#include "GfSmallComObjWarp.h"

#include "fw/ColiQuery.h"
#include "fw/NaviUtil.h"

#include "navi/AccUtil.h"

static bool CheckReadyObj(GfObjHandle InObjHandle, bool bInCheckFormation)
{
	if (GfGameObjManager::IsValidGameObj(InObjHandle, true))
	{
		if (bInCheckFormation)
		{
			if (not GfObjUtil::IsTrinityBlade(InObjHandle))
			{
				uint32 FormationIndex = GfGamePlayerFormation::GetFormationIndex(InObjHandle);

				if (FormationIndex == NO_INDEX)
				{
					return false;
				}
				else
				{
					uint32 FollowFormationIndex = GfGamePlayerFormation::GetFollowIndex(FormationIndex);

					if (FollowFormationIndex != NO_INDEX and not GfGamePlayerFormation::GetObjHandle(FollowFormationIndex))
					{
						return false;
					}
				}
			}
		}
	}
	else if (not GfGameObjManager::IsEnterGameObj(InObjHandle))
	{
		return false;
	}

	return true;
}

void GfGameParty::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdatePartyObjReady();
}

void GfGameParty::Event_GameObjEnter(GfObjHandle InObjHandle)
{
}

void GfGameParty::Event_GameObjLeave(GfObjHandle InObjHandle)
{
}

void GfGameParty::Event_PartyMemberOk(bool bInOk, uint32 InPartyIndex)
{
	if (bInOk)
	{
		GfGameScene::SetRideOn(InPartyIndex);
	}
}

void GfGameParty::Event_BladeChange(GfObjHandle InObjHandle, uint32 InPrevIndex, uint32 InIndex)
{
	uint32 PartyIndex = GetPartyIndex(InObjHandle);

	if (PartyIndex == NO_INDEX)
	{
		return;
	}

	GfObjHandle DriverObjHandle = GetHandleDriver(PartyIndex);
	GfObjHandle BladeObjHandle = GfMomoManager::GetNextObjHandle(GetHandleBlade(PartyIndex));
	GfObjMountType MountType = GfMountManager::GetMountType(DriverObjHandle, GfObjMountSlot_Weapon);
	GfMountHandle MountHandle = GfObjUtil::GetMountHandle(BladeObjHandle, GfObjMountSlot_Weapon);

	GfMountManager::RemoveMountHandle(DriverObjHandle, GfObjMountSlot_Weapon);
	GfMountManager::AddMountHandle(DriverObjHandle, MountHandle);
	GfMountManager::SetMountType(DriverObjHandle, GfObjMountSlot_Weapon, MountType);
}

bool GfGameParty::IsExistDestroyObj()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfObjHandle DriverObjHandle = GetHandleDriver(i))
		{
			GfObjAcc DriverObjAcc(DriverObjHandle);

			if (DriverObjAcc.IsDestroy())
			{
				return true;
			}
		}

		if (GfObjHandle BladeObjHandle = GetHandleBlade(i, NO_INDEX, false))
		{
			GfObjAcc BladeObjAcc(BladeObjHandle);

			if (BladeObjAcc.IsDestroy())
			{
				return true;
			}
		}
	}

	return false;
}

bool GfGameParty::IsReadyObj()
{
	if (GfReqSmallComManager::IsExistCommand(GfSmallComType_CreatePartyObj))
	{
		return false;
	}

	if (IsMemberEmpty())
	{
		return true;
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfObjHandle DriverObjHandle = GetHandleDriver(i))
		{
			if (not CheckReadyObj(DriverObjHandle, false))
			{
				return false;
			}
		}

		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(GfDataParty::GetMemberData(i).DriverId);

		for (uint32 j = 0; j < BladeSlotCount; ++j)
		{
			if (GfObjHandle BladeObjHandle = GetHandleBlade(i, j, false))
			{
				GfObjAcc BladeObjAcc(BladeObjHandle);

				if (not GfDataBlade::IsDummyBlade(BladeObjAcc.GetId()))
				{
					if (not BladeObjAcc.TestFlag(GfObjFlag_Stay) or not GfObjUtil::IsLoading(BladeObjHandle))
					{
						if (not CheckReadyObj(BladeObjHandle, false))
						{
							return false;
						}
					}
				}
			}
		}
	}

	if (not GfGameManager::GetControlMover())
	{
		return false;
	}

	return true;
}

bool GfGameParty::IsPartyMemberInGameObj()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfObjHandle DriverObjHandle = GetHandleDriver(i))
		{
			if (not CheckReadyObj(DriverObjHandle, true))
			{
				return false;
			}

			if (GfObjHandle BladeObjHandle = GetHandleBlade(i))
			{
				if (not CheckReadyObj(BladeObjHandle, true))
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool GfGameParty::IsMemberEmpty()
{
	return GfDataParty::IsEmpty();
}

bool GfGameParty::IsExistMismatchScenarioMask(uint32 InPartyIndex)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (InPartyIndex != NO_INDEX and i != InPartyIndex)
		{
			continue;
		}

		GfObjHandle DriverObjHandle = This->Members[i].DriverObjHandle;

		if (not DriverObjHandle)
		{
			continue;
		}

		if (GfGameObjManager::IsValidGameObj(DriverObjHandle, true) == GfDataDriver::IsScenarioMask(GetDriverId(i)))
		{
			return true;
		}
	}

	return false;
}

void GfGameParty::RecalcHierarchy()
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfPartyMemberData& MemberData = GfDataParty::GetMemberData(i);

		MemberData.DriverHierarchy = 0;
		MemberData.BladeHierarchy = 0;
	}

	uint32 LeaderPartyIndex = 0;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfPartyMemberData& MemberData = GfDataParty::GetMemberData(i);

		if (MemberData.DriverId)
		{
			MemberData.DriverHierarchy = 1;

			LeaderPartyIndex = i;

			break;
		}
	}

	uint32 HierarchyIndex = 2;
	GfPartyMemberData& LeaderMemberData = GfDataParty::GetMemberData(LeaderPartyIndex);

	if (LeaderMemberData.DriverId)
	{
		if (LeaderMemberData.DriverHierarchy)
		{
			if (not LeaderMemberData.BladeHierarchy)
			{
				LeaderMemberData.BladeHierarchy = HierarchyIndex++;
			}
		}
		else if (LeaderMemberData.BladeHierarchy)
		{
			LeaderMemberData.DriverHierarchy = HierarchyIndex++;
		}
		else
		{
			if (GfDataDriver::IsScenarioMask(LeaderMemberData.DriverId))
			{
				LeaderMemberData.BladeHierarchy = HierarchyIndex++;
				LeaderMemberData.DriverHierarchy = HierarchyIndex++;
			}
			else
			{
				LeaderMemberData.DriverHierarchy = HierarchyIndex++;
				LeaderMemberData.BladeHierarchy = HierarchyIndex++;
			}
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfPartyMemberData& MemberData = GfDataParty::GetMemberData(i);

		if (MemberData.DriverId)
		{
			if (MemberData.DriverHierarchy)
			{
				if (not MemberData.BladeHierarchy)
				{
					MemberData.BladeHierarchy = HierarchyIndex++;
				}
			}
			else if (MemberData.BladeHierarchy)
			{
				MemberData.DriverHierarchy = HierarchyIndex++;
			}
			else
			{
				if (GfDataDriver::IsScenarioMask(MemberData.DriverId))
				{
					MemberData.BladeHierarchy = HierarchyIndex++;
					MemberData.DriverHierarchy = HierarchyIndex++;
				}
				else
				{
					MemberData.DriverHierarchy = HierarchyIndex++;
					MemberData.BladeHierarchy = HierarchyIndex++;
				}
			}
		}
	}
}

void GfGameParty::SetupNewGameParty()
{
	GfPartySetupParams Params;

	Params.PartyInfo.Members[0].DriverId = GfDriverId_Rex;
	Params.PartyInfo.Members[0].BladeSlot = 0;
	Params.PartyInfo.Members[0].BladeIds[0] = GfBladeId_RexDummy;

	SetupParty(Params);
}

static uint32 ReplaceActBlade(uint32 InBladeId)
{
	uint32 ActBladeId = GfDataBlade::GetActCommonBladeIdFromTemplate(InBladeId);

	if (ActBladeId != InBladeId)
	{
		GfBladeData& ActBladeData = GfDataBlade::GetBladeData(ActBladeId);

		if (not ActBladeData.Id)
		{
			ActBladeData = GfDataBlade::GetBladeData(InBladeId);
			ActBladeData.Id = ActBladeId;
		}
	}

	return ActBladeId;
};

void GfGameParty::SetupParty(const GfPartySetupParams& InParams)
{
	GfPartySetupParams Params = InParams;

	for (GfPartyMemberInfo& MemberInfo : Params.PartyInfo.Members)
	{
		for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_RULE; ++i)
		{
			MemberInfo.BladeIds[i] = ReplaceActBlade(MemberInfo.BladeIds[i]);
		}
	}

	GfPartyDriverInfo CurrentPartyDriverInfo = GetCurrentPartyDriverInfo();

	for (uint32 i = GfDriverId_Rex; i <= GfDriverId_Shin_Challenge; ++i)
	{
		uint32 PrevState = 0;
		uint32 NewState = 0;

		for (uint32 j = 0; j < GF_PARTY_MAX; ++j)
		{
			if (CurrentPartyDriverInfo.DriverIds[j] == i)
			{
				if (j < GF_PARTY_ACTIVE_MAX)
				{
					PrevState = 1;
				}
				else
				{
					PrevState = 2;
				}

				break;
			}
		}

		for (uint32 j = 0; j < GF_PARTY_MAX; ++j)
		{
			if (Params.PartyInfo.Members[j].DriverId == i)
			{
				if (j < GF_PARTY_ACTIVE_MAX)
				{
					NewState = 1;
				}
				else
				{
					NewState = 2;
				}

				break;
			}
		}

		if (PrevState != NewState)
		{
			if (PrevState == 1 and NewState == 0)
			{
				GfDataDriver::SetActivateUnuse(i);
			}
			else if (PrevState == 1 and NewState == 2)
			{
				GfDataDriver::SetActivateReserve(i, NO_INDEX);
			}
		}
	}

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (uint32 DriverId = Params.PartyInfo.Members[i].DriverId)
		{
			if (i < GF_PARTY_ACTIVE_MAX)
			{
				GfDataDriver::SetActivateParty(DriverId, i);
			}
			else
			{
				GfDataDriver::SetActivateReserve(DriverId, i);
			}
		}
	}

	GfPartyInfo CurPartyInfo = GetCurrentPartyInfo();
	bool bHikariCurrent = GfDataBlade::IsHikariCurrent();
	GfBladeIdList EnableEngageRexBladeIds;

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		const GfPartyMemberInfo& CurMemberInfo = CurPartyInfo.Members[i];
		const GfPartyMemberInfo& MemberInfo = Params.PartyInfo.Members[i];

		if (CurMemberInfo.DriverId)
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(CurMemberInfo.DriverId);

			for (uint32 j = 0; j < BladeSlotCount; ++j)
			{
				if (uint32 CurBladeId = CurMemberInfo.BladeIds[j])
				{
					if (CurMemberInfo.DriverId != MemberInfo.DriverId or CurMemberInfo.BladeIds[j] != MemberInfo.BladeIds[j])
					{
						if (GfDataBlade::IsEnableEngageRex(CurBladeId))
						{
							EnableEngageRexBladeIds.Add(CurBladeId);
						}

						GfDataDriver::UnsetBlade(CurBladeId);
					}
				}
			}
		}
	}

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		const GfPartyMemberInfo& MemberInfo = Params.PartyInfo.Members[i];

		if (uint32 DriverId = MemberInfo.DriverId)
		{
			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(MemberInfo.DriverId);

			for (uint32 j = 0; j < BladeSlotCount; ++j)
			{
				if (uint32 BladeId = MemberInfo.BladeIds[j])
				{
					if (GfDataBlade::IsActivateUnuse(BladeId))
					{
						GfGameUtil::ExecBladeActivateReserve(BladeId);
						GfDataBlade::SetActivateDriver(BladeId, j, DriverId, 0);
					}

					if (not GfManager::IsExecModeGame())
					{
						if (uint32 ActiveDriverId = GfDataBlade::GetDriverId(BladeId))
						{
							if (ActiveDriverId != DriverId)
							{
								GfDataDriver::UnsetBlade(BladeId);
							}
						}
					}

					GfDataDriver::SetBlade(DriverId, BladeId, j);

					if (GfDataBlade::GetDriverId(BladeId) == GfDriverId_Rex and EnableEngageRexBladeIds.Contains(BladeId))
					{
						GfDataBlade::SetEnableEngageRex(BladeId, true);
					}
				}
			}

			GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

			DriverDataAcc.SetActiveBladeSlot(MemberInfo.BladeSlot);
		}
	}

	if (bHikariCurrent != GfDataBlade::IsHikariCurrent())
	{
		bool bHomuraSet = GfDataDriver::GetBladeSlot(GfDriverId_Rex, GfBladeId_Homura) != NO_INDEX;
		bool bHikariSet = GfDataDriver::GetBladeSlot(GfDriverId_Rex, GfBladeId_Hikari) != NO_INDEX;

		if (bHomuraSet == bHikariSet)
		{
			GfDataBlade::SetHikariCurrent(bHikariCurrent);
		}
	}

	GfGameUtil::ExecPartyBladeFollow(false, true);
	GfGameParty::RecalcHierarchy();
}

void GfGameParty::CreateParty(const GfPartyCreateParams& InParams)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		uint32 DriverId = GetDriverId(i);
		GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);

		if (DriverDataAcc.IsValid() and not GfDataDriver::IsActivateUnuse(DriverId))
		{
			GfObjParamsDriver DriverParams;

			DriverParams.Use = GfObjUse_Party;
			DriverParams.PartyIndex = i;
			DriverParams.Id = DriverId;

			if (i == 0)
			{
				DriverParams.Health = InParams.LeaderHealth;

				if (InParams.bPosition)
				{
					DriverParams.bPosition = true;
					DriverParams.Position = InParams.Position;
					DriverParams.Rotation = mm::Vec3(0.0f, InParams.Rotation, 0.0f);
				}
			}

			GfObjFactory::CreateDriver(DriverParams);
		}
		else
		{
			GfObjUtil::Destroy(GetHandleDriver(i));
		}
	}
}

void GfGameParty::DestroyParty(mm::InlineVector<GfObjHandle, 32>& OutObjHandles)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjHandle DriverObjHandle = GetHandleDriver(i);
		GfObjAcc DriverObjAcc(DriverObjHandle);

		if (DriverObjAcc)
		{
			GfObjUtil::Destroy(DriverObjHandle);

			OutObjHandles.Add(DriverObjHandle);

			uint32 BattleStartBladeSlot = GetBattleStartBladeSlot(i);

			if (BattleStartBladeSlot != NO_INDEX)
			{
				GfDataObjAcc DriverDataAcc(DriverObjHandle);

				DriverDataAcc.SetActiveBladeSlot(BattleStartBladeSlot);
			}

			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(GfDataParty::GetMemberData(i).DriverId);

			for (uint32 j = 0; j < BladeSlotCount; ++j)
			{
				GfObjHandle BladeObjHandle = GetHandleBlade(i, j, false);
				GfObjAcc BladeObjAcc(BladeObjHandle);

				if (BladeObjAcc)
				{
					GfObjUtil::Destroy(BladeObjHandle);

					OutObjHandles.Add(BladeObjHandle);

					if (GfAppendHandles* AppendHandles = GfGameParty::GetWeaponAppendHandles(i, j, false))
					{
						AppendHandles->DestroyObjHandles();
					}

					GfMomoManager::DestroyExtraBlade(BladeObjHandle);
				}
			}
		}
	}
}

void GfGameParty::SetupBattleStartBladeSlot(uint32 InPartyIndex)
{
	GfGamePartyActiveMemberInfo& Member = This->Members[InPartyIndex];

	Member.BattleStartBladeSlot = GfDataObjAcc(Member.DriverObjHandle).GetActiveBladeSlot();
}

void GfGameParty::ResetBattleStartBladeSlot(uint32 InPartyIndex)
{
	GfGamePartyActiveMemberInfo& Member = This->Members[InPartyIndex];

	Member.BattleStartBladeSlot = NO_INDEX;
}

void GfGameParty::CreateStatusProperty(uint32 InPartyIndex, uint32 InHpMax, uint32 InHp)
{
	GfGamePartyActiveMemberInfo& Member = This->Members[InPartyIndex];

	Member.StatusProperty <<= mm::New<GfStatusProperty>(MM_TAG_ALLOC(GfMem_Program), GfMem_Program);
	Member.StatusProperty->InitialHpMax = InHpMax;
	Member.StatusProperty->HpMax = InHpMax;
	Member.StatusProperty->Hp = InHp;
}

void GfGameParty::RefreshPartyMemberPosition()
{
	GfPartyPositionInfo PositionInfo;

	PositionInfo.Members[0].Position = GfGameManager::GetControlMoverPosition();
	PositionInfo.Members[0].Rotation = GfGameManager::GetControlMoverRotation().Y;
	PositionInfo.Members[0].bValid = true;

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		GfObjHandle ObjHandle = GfGameParty::GetHandleByHierarchy(i + 1);

		if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(ObjHandle))
		{
			if (PositionInfo.Members[i].bValid)
			{
				ObjSetup->Position = PositionInfo.Members[i].Position;
				ObjSetup->Rotation = mm::Vec3(0.0f, PositionInfo.Members[i].Rotation, 0.0f);
			}
			else
			{
				ApplyPartyMemberPosition(ObjHandle, PositionInfo);
			}

			if (i > 0 and ObjHandle != GfGameManager::GetControlMover())
			{
				GfSmallComObjWarp::Create(ObjHandle, ObjSetup->Position, ObjSetup->Rotation, true);
			}
		}
	}
}

void GfGameParty::ApplyPartyMemberPosition(const GfPartyPositionInfo& InPositionInfo)
{
	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		GfObjHandle ObjHandle = GfGameParty::GetHandleByHierarchy(i + 1);

		if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(ObjHandle))
		{
			if (InPositionInfo.Members[i].bValid)
			{
				ObjSetup->Position = InPositionInfo.Members[i].Position;
				ObjSetup->Rotation = mm::Vec3(0.0f, InPositionInfo.Members[i].Rotation, 0.0f);
			}
			else
			{
				ApplyPartyMemberPosition(ObjHandle, InPositionInfo);
			}
		}
	}
}

void GfGameParty::ApplyPartyMemberPosition(GfObjHandle InObjHandle, const GfPartyPositionInfo& InPositionInfo)
{
	if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle))
	{
		static constexpr uint32 IterCount = 20;

		mm::Vec3 LeaderPos = InPositionInfo.Members[0].Position;
		float LeaderRot = InPositionInfo.Members[0].Rotation;
		uint32 FormationIndex = GfGamePlayerFormation::GetFormationIndex(InObjHandle);
		mm::Vec3 TargetPos = GfGamePlayerFormation::CalcFormationPosition(FormationIndex, fw::Transform(LeaderPos, mm::Quat::Yaw(LeaderRot)));
		mm::Vec3 TestVector = (TargetPos - LeaderPos) / IterCount;
		mm::Vec3 TestStartPos = LeaderPos;
		fw::ColiQueryResult QueryResult;
		fw::ColiQueryParams QueryParams;

		QueryParams.Type = fw::ColiQueryType_ResultOne;
		QueryParams.Flags = fw::ColiQueryFlag_Grand | fw::ColiQueryFlag_GrandChar;
		QueryParams.MaterialFlags = fw::ColiMaterialFlag_Solid;

		uint32 IterIndex = 0;

		while (IterIndex < IterCount)
		{
			mm::Vec3 TestEndPos = TestStartPos + TestVector;

			if (not fw::ColiQuery::TestLine(QueryResult, TestEndPos + mm::Vec3(0.0f, 0.5f, 0.0f), TestEndPos, QueryParams))
			{
				break;
			}

			TestEndPos = QueryResult.Hits[0].Position;

			if (fw::NaviUtil::TestStraightLine(TestStartPos, TestEndPos, 3.0f, 1.0f) != navi::StraightLineResult_Valid)
			{
				break;
			}

			TestStartPos = TestEndPos;
			IterIndex++;
		}

		if (IterIndex == 0)
		{
			TestStartPos -= (TestVector * 0.1f);
		}

		ObjSetup->Position = TestStartPos;
		ObjSetup->Rotation = mm::Vec3(0.0f, LeaderRot, 0.0f);
	}
}

void GfGameParty::JudgeRandomTalkWarp()
{
	bool bWarp[GF_FORMATION_MAX] = {};
	GfObjHandle LeaderObjHandle = GfGamePlayerFormation::GetObjHandle(0);

	for (uint32 i = 1; i < GF_FORMATION_MAX; ++i)
	{
		uint32 FollowIndex = GfGamePlayerFormation::GetFollowIndex(i);

		if (FollowIndex != NO_INDEX)
		{
			if (GfGamePlayerFormation::GetObjHandle(FollowIndex) == LeaderObjHandle)
			{
				bWarp[i] = GfGamePlayerFormation::IsFarRandomTalk(GfGamePlayerFormation::GetObjHandle(i));
			}
			else
			{
				bWarp[i] = bWarp[FollowIndex];
			}
		}
	}

	for (uint32 i = 1; i < GF_FORMATION_MAX; ++i)
	{
		if (bWarp[i])
		{
			if (GfObj* Obj = GfObjUtil::GetObj(GfGamePlayerFormation::GetObjHandle(i)))
			{
				GfMsgPcFieldWarp Msg;

				Msg.Transform = GfGamePlayerFormation::GetFollowTransform(GfGamePlayerFormation::GetFollowIndex(i));
				Msg.Transform.Position = GfGamePlayerFormation::GetTargetPos(i);
				Msg.bImmediate = false;

				Obj->ReceiveMessage(Msg);
			}
		}
	}
}

uint32 GfGameParty::GetPartyIndex(GfObjHandle InObjHandle)
{
	InObjHandle = GfMomoManager::GetHomeObjHandle(InObjHandle);

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfGamePartyActiveMemberInfo& Member = This->Members[i];

		if (Member.TrinityBladeObjHandle == InObjHandle)
		{
			return i;
		}

		if (Member.DriverObjHandle == InObjHandle)
		{
			return i;
		}

		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(GfDataParty::GetMemberData(i).DriverId);

		for (uint32 j = 0; j < BladeSlotCount; ++j)
		{
			if (Member.BladeObjHandles[j] == InObjHandle)
			{
				return i;
			}

			if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(Member.BladeObjHandles[j], GfObjMountSlot_Weapon))
			{
				if (AppendHandles->FindObjHandle(InObjHandle) != NO_INDEX)
				{
					return i;
				}
			}
		}
	}

	return NO_INDEX;
}

uint32 GfGameParty::GetPartyIndex(GfObjType InObjType, uint32 InObjId)
{
	if (InObjType == GfObjType_Blade)
	{
		InObjId = GfMomoManager::GetHomeBladeId(InObjId);
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfGamePartyActiveMemberInfo& Member = This->Members[i];

		if (InObjType == GfObjType_Driver)
		{
			GfDataObjAcc DriverDataAcc(Member.DriverObjHandle);

			if (DriverDataAcc.IsValid() and DriverDataAcc.GetType() == InObjType and DriverDataAcc.GetId() == InObjId)
			{
				return i;
			}
		}

		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(GetDriverId(i));

		for (uint32 j = 0; j < BladeSlotCount; ++j)
		{
			if (InObjType == GfObjType_Blade)
			{
				GfDataObjAcc BladeDataAcc(Member.BladeObjHandles[j]);

				if (BladeDataAcc.IsValid() and BladeDataAcc.GetType() == InObjType and BladeDataAcc.GetId() == InObjId)
				{
					return i;
				}
			}
			else if (InObjType == GfObjType_DriverWeapon)
			{
				GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(Member.BladeObjHandles[j], GfObjMountSlot_Weapon);

				for (uint32 k = 0; k < GF_APPEND_MAX; ++k)
				{
					GfDataObjAcc WeaponDataAcc(AppendHandles->GetObjHandle(k));

					if (WeaponDataAcc.IsValid() and WeaponDataAcc.GetType() == InObjType and WeaponDataAcc.GetId() == InObjId)
					{
						return i;
					}
				}
			}
		}
	}

	return NO_INDEX;
}

uint32 GfGameParty::GetDriverPartyIndex(uint32 InDriverId)
{
	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		if (InDriverId == GetDriverId(i))
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint32 GfGameParty::GetDriverId(uint32 InPartyIndex)
{
	if (InPartyIndex == NO_INDEX)
	{
		return 0;
	}

	return GfDataParty::GetDriverId(InPartyIndex);
}

uint32 GfGameParty::GetBladeId(uint32 InPartyIndex, uint32 InBladeSlot)
{
	GfDataObjAcc DriverDataAcc(GfObjType_Driver, GetDriverId(InPartyIndex));

	return DriverDataAcc.GetBladeId(InBladeSlot);
}

uint32 GfGameParty::GetActiveBladeSlot(uint32 InPartyIndex, uint32 InBladeSlot)
{
	if (InBladeSlot != NO_INDEX)
	{
		return InBladeSlot;
	}

	return GfDataDriver::GetActiveBladeSlot(GetDriverId(InPartyIndex));
}

uint32 GfGameParty::GetHierarchyMax()
{
	uint32 HierarchyMax = 0;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		const GfPartyMemberData& MemberData = GfDataParty::GetMemberData(i);

		HierarchyMax = mm::Math::Max(HierarchyMax, MemberData.DriverHierarchy);
		HierarchyMax = mm::Math::Max(HierarchyMax, MemberData.BladeHierarchy);
	}

	return HierarchyMax;
}

uint32 GfGameParty::GetHierarchyByHandle(GfObjHandle InObjHandle)
{
	uint32 PartyIndex = GetPartyIndex(InObjHandle);

	if (PartyIndex == NO_INDEX)
	{
		return 0;
	}

	const GfPartyMemberData& MemberData = GfDataParty::GetMemberData(PartyIndex);

	if (This->Members[PartyIndex].DriverObjHandle == InObjHandle)
	{
		return MemberData.DriverHierarchy;
	}

	uint32 BladeSlot = GfDataDriver::GetActiveBladeSlot(MemberData.DriverId);

	if (BladeSlot != NO_INDEX and This->Members[PartyIndex].BladeObjHandles[BladeSlot] == InObjHandle)
	{
		return MemberData.BladeHierarchy;
	}

	GfObjAcc ObjAcc(InObjHandle);

	if (ObjAcc.GetType() == GfObjType_Blade)
	{
		return MemberData.BladeHierarchy;
	}

	return 0;
}

GfObjHandle GfGameParty::GetHandleByHierarchy(uint32 InHierarchy)
{
	if (not InHierarchy)
	{
		return GfObjHandle();
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		const GfPartyMemberData& MemberData = GfDataParty::GetMemberData(i);

		if (MemberData.DriverHierarchy == InHierarchy)
		{
			return GetHandleDriver(i);
		}
		else if (MemberData.BladeHierarchy == InHierarchy)
		{
			return GetHandleBlade(i);
		}
	}

	return GfObjHandle();
}

GfObjHandle GfGameParty::GetHandleMover(uint32 InPartyIndex)
{
	if (InPartyIndex == 0)
	{
		return GfGameManager::GetControlMover();
	}

	return GetHandleDriver(InPartyIndex);
}

GfObjHandle GfGameParty::GetHandleDriver(uint32 InPartyIndex)
{
	if (InPartyIndex == NO_INDEX)
	{
		return GfObjHandle();
	}

	return This->Members[InPartyIndex].DriverObjHandle;
}

GfObjHandle GfGameParty::GetHandleDriverById(uint32 InDriverId)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GetDriverId(i) == InDriverId)
		{
			return GetHandleDriver(i);
		}
	}

	return GfObjHandle();
}

GfObjHandle GfGameParty::GetHandleBladeById(uint32 InBladeId)
{
	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GetBladeId(i) == InBladeId)
		{
			return GetHandleBlade(i);
		}
	}

	return GfObjHandle();
}

GfObjHandle GfGameParty::GetHandleBlade(uint32 InPartyIndex, uint32 InBladeSlot, bool bInMomoCurrent)
{
	if (InPartyIndex == NO_INDEX)
	{
		return GfObjHandle();
	}

	if (InBladeSlot == NO_INDEX)
	{
		InBladeSlot = GetActiveBladeSlot(InPartyIndex);
	}

	if (InBladeSlot == NO_INDEX)
	{
		return GfObjHandle();
	}

	if (InBladeSlot == GF_DRIVER_BLADE_SLOT_MOMO)
	{
		uint32 HomeBladeSlot = GfMomoManager::GetHomeBladeSlot(InBladeSlot);

		if (HomeBladeSlot != InBladeSlot)
		{
			GfObjHandle HomeObjHandle = This->Members[InPartyIndex].BladeObjHandles[HomeBladeSlot];

			if (GfMomoManager::IsMomo(HomeObjHandle))
			{
				return GfMomoManager::GetModeInfoBySlot(InBladeSlot)->ObjHandle;
			}
		}

		return GfObjHandle();
	}

	GfObjHandle BladeObjHandle = This->Members[InPartyIndex].BladeObjHandles[InBladeSlot];

	return bInMomoCurrent ? GfMomoManager::GetCurrentObjHandle(BladeObjHandle) : BladeObjHandle;
}

GfAppendHandles* GfGameParty::GetWeaponAppendHandles(uint32 InPartyIndex, uint32 InBladeSlot, bool bInMomoCurrent)
{
	return GfMountManager::GetAppendHandles(GetHandleBlade(InPartyIndex, InBladeSlot, bInMomoCurrent), GfObjMountSlot_Weapon);
}

GfStatusProperty* GfGameParty::GetStatusProperty(uint32 InPartyIndex)
{
	if (InPartyIndex == NO_INDEX)
	{
		return nullptr;
	}

	return This->Members[InPartyIndex].StatusProperty;
}

GfObjHandle GfGameParty::GetLeader()
{
	return GetHandleByHierarchy(1);
}

uint32 GfGameParty::GetPartyMemberCount()
{
	uint32 MemberCount = 0;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (uint32 DriverId = GetDriverId(i))
		{
			MemberCount++;

			uint32 BladeSlot = GfDataDriver::GetActiveBladeSlot(DriverId);

			if (BladeSlot != NO_INDEX)
			{
				MemberCount++;
			}

			uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(DriverId);

			for (uint32 j = 0; j < BladeSlotCount; ++j)
			{
				GfDataObjAcc DriverDataAcc(GfObjType_Driver, DriverId);
				uint32 BladeId = DriverDataAcc.GetBladeId(j);

				if (j != BladeSlot and BladeId)
				{
					MemberCount++;
				}

				if (GfMomoManager::IsMomo(BladeId))
				{
					MemberCount++;
				}
			}
		}
	}

	return MemberCount;
}

uint32 GfGameParty::GetDriverCount()
{
	uint32 DriverCount = 0;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfObjUtil::IsValid(GetHandleDriver(i)))
		{
			DriverCount++;
		}
	}

	return DriverCount;
}

uint32 GfGameParty::GetBattleStartBladeSlot(uint32 InPartyIndex)
{
	return This->Members[InPartyIndex].BattleStartBladeSlot;
}

GfComTransform* GfGameParty::GetLeaderTransform()
{
	if (GfObj* Obj = GfObjUtil::GetObj(GfGameManager::GetControlMover()))
	{
		return Obj->GetTransformComponent();
	}

	return nullptr;
}

GfPartyInfo GfGameParty::GetCurrentPartyInfo()
{
	GfPartyInfo PartyInfo;

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		GfPartyMemberInfo& MemberInfo = PartyInfo.Members[i];

		MemberInfo.DriverId = GetDriverId(i);
		MemberInfo.BladeSlot = GetActiveBladeSlot(i);

		uint32 BladeSlotCount = GfDataDriver::GetBladeSlotCount(MemberInfo.DriverId);

		for (uint32 j = 0; j < BladeSlotCount; ++j)
		{
			MemberInfo.BladeIds[j] = GetBladeId(i, j);
		}
	}

	return PartyInfo;
}

GfPartyDriverInfo GfGameParty::GetCurrentPartyDriverInfo()
{
	GfPartyDriverInfo PartyInfo;

	for (uint32 i = 0; i < GF_PARTY_MAX; ++i)
	{
		PartyInfo.DriverIds[i] = GetDriverId(i);
	}

	return PartyInfo;
}

GfPartyPositionInfo GfGameParty::GetCurrentPartyPosition()
{
	GfPartyPositionInfo PositionInfo;

	for (uint32 i = 0; i < GF_FORMATION_MAX; ++i)
	{
		GfPartyPositionMemberInfo& MemberInfo = PositionInfo.Members[i];
		GfObjAcc ObjAcc(GetHandleByHierarchy(i + 1));

		MemberInfo.bValid = ObjAcc.GetObjPosRot(MemberInfo.Position, MemberInfo.Rotation);
	}

	return PositionInfo;
}

void GfGameParty::SetPartyGauge(uint32 InValue)
{
	GfDataParty::GetPartyData().Gauge = InValue;
}

uint32 GfGameParty::GetPartyGauge()
{
	return GfDataParty::GetPartyData().Gauge;
}

GfGameParty::GfGameParty()
{
	GfObjManager::AddListener(this, GfObjEventType_All);
}

GfGameParty::~GfGameParty()
{
	GfObjManager::RemoveListener(this);
}

void GfGameParty::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (mm::OneOf(InObjType, GfObjType_Driver, GfObjType_Blade, GfObjType_DriverWeapon, GfObjType_EventObj))
	{
		switch (InType)
		{
			case GfObjEventType_CreateBegin:
			{
				AddObjHandle(InObjHandle, InObjType);

				break;
			}
			case GfObjEventType_CreateEnd:
			{
				CreatedObject(InObjHandle);

				break;
			}
			case GfObjEventType_DestroyBegin:
			{
				DestroyedObject(InObjHandle);

				break;
			}
			case GfObjEventType_DestroyEnd:
			{
				RemoveObjHandle(InObjHandle);

				break;
			}
		}
	}
}

void GfGameParty::AddObjHandle(GfObjHandle InObjHandle, GfObjType InObjType)
{
	switch (InObjType)
	{
		case GfObjType_Driver:
		{
			GfObjSetupDriver* ObjSetup = GfObjUtil::GetSetupDriver(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX)
			{
				Members[ObjSetup->PartyIndex].DriverObjHandle = InObjHandle;
			}

			break;
		}
		case GfObjType_Blade:
		{
			GfObjSetupBlade* ObjSetup = GfObjUtil::GetSetupBlade(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX and not GfObjUseIsPartyMomo(ObjSetup->Use))
			{
				if (GfObjUtil::IsTrinityBlade(InObjHandle))
				{
					Members[ObjSetup->PartyIndex].TrinityBladeObjHandle = InObjHandle;
				}
				else
				{
					uint32 BladeSlot = GetActiveBladeSlot(ObjSetup->PartyIndex, ObjSetup->BladeSlot);

					Members[ObjSetup->PartyIndex].BladeObjHandles[BladeSlot] = InObjHandle;
				}
			}

			break;
		}
		case GfObjType_DriverWeapon:
		{
			GfObjSetupWeapon* ObjSetup = GfObjUtil::GetSetupWeapon(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX)
			{
				GfObjHandle BladeObjHandle;

				if (GfObjUseIsPartyMomo(ObjSetup->Use))
				{
					BladeObjHandle = GfObjManager::GetObjInfo(InObjHandle)->MasterObjHandle;
				}
				else
				{
					BladeObjHandle = GetHandleBlade(ObjSetup->PartyIndex, ObjSetup->BladeSlot);
				}

				if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(BladeObjHandle, GfObjMountSlot_Weapon))
				{
					if (GfAppend* Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_Weapon))
					{
						AppendHandles->SetObjHandle(Append->GetMountIndex(), InObjHandle);
					}
				}
			}

			break;
		}
	}
}

void GfGameParty::RemoveObjHandle(GfObjHandle InObjHandle)
{
	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Driver:
		{
			GfObjSetupDriver* ObjSetup = GfObjUtil::GetSetupDriver(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX)
			{
				GfGamePartyActiveMemberInfo& Member = Members[ObjSetup->PartyIndex];

				Member.DriverObjHandle = GfObjHandle();
			}

			break;
		}
		case GfObjType_Blade:
		{
			GfObjSetupBlade* ObjSetup = GfObjUtil::GetSetupBlade(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX and not GfObjUseIsPartyMomo(ObjSetup->Use))
			{
				GfGamePartyActiveMemberInfo& Member = Members[ObjSetup->PartyIndex];

				if (GfObjUtil::IsTrinityBlade(InObjHandle))
				{
					Member.TrinityBladeObjHandle = GfObjHandle();
				}
				else
				{
					uint32 BladeSlot = GetActiveBladeSlot(ObjSetup->PartyIndex, ObjSetup->BladeSlot);

					Member.BladeObjHandles[BladeSlot] = GfObjHandle();
				}
			}

			break;
		}
		case GfObjType_DriverWeapon:
		{
			GfObjSetupWeapon* ObjSetup = GfObjUtil::GetSetupWeapon(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX)
			{
				GfObjHandle BladeObjHandle;

				if (GfObjUseIsPartyMomo(ObjSetup->Use))
				{
					BladeObjHandle = GfObjManager::GetObjInfo(InObjHandle)->MasterObjHandle;
				}
				else
				{
					BladeObjHandle = GetHandleBlade(ObjSetup->PartyIndex, ObjSetup->BladeSlot);
				}

				if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(BladeObjHandle, GfObjMountSlot_Weapon))
				{
					if (GfAppend* Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_Weapon))
					{
						AppendHandles->SetObjHandle(Append->GetMountIndex(), GfObjHandle());
					}
				}
			}

			break;
		}
	}
}

void GfGameParty::CreatedObject(GfObjHandle InObjHandle)
{
	switch (GfObjUtil::GetType(InObjHandle))
	{
		case GfObjType_Driver:
		{
			GfObjSetupDriver* ObjSetup = GfObjUtil::GetSetupDriver(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX)
			{
				GfGamePartyActiveMemberInfo& Member = Members[ObjSetup->PartyIndex];

				if (not Member.DriverObjHandle)
				{
					Member.DriverObjHandle = InObjHandle;
				}
			}

			break;
		}
		case GfObjType_Blade:
		{
			GfObjSetupBlade* ObjSetup = GfObjUtil::GetSetupBlade(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX and not GfObjUseIsPartyMomo(ObjSetup->Use))
			{
				GfGamePartyActiveMemberInfo& Member = Members[ObjSetup->PartyIndex];

				if (GfObjUtil::IsTrinityBlade(InObjHandle))
				{
					Member.TrinityBladeObjHandle = InObjHandle;
				}
				else
				{
					uint32 BladeSlot = GetActiveBladeSlot(ObjSetup->PartyIndex, ObjSetup->BladeSlot);

					if (not Member.BladeObjHandles[BladeSlot])
					{
						Member.BladeObjHandles[BladeSlot] = InObjHandle;
					}
				}
			}

			break;
		}
		case GfObjType_DriverWeapon:
		{
			GfObjSetupWeapon* ObjSetup = GfObjUtil::GetSetupWeapon(InObjHandle);

			if (ObjSetup->PartyIndex != NO_INDEX)
			{
				if (GfAppendHandles* AppendHandles = GfMountManager::GetAppendHandles(InObjHandle, GfObjMountSlot_Weapon))
				{
					if (GfAppend* Append = GfObjUtil::GetAppend(InObjHandle, GfObjMountSlot_Weapon))
					{
						if (not AppendHandles->GetObjHandle(Append->GetMountIndex(), ObjSetup->bAlternate))
						{
							AppendHandles->SetObjHandle(Append->GetMountIndex(), InObjHandle);
						}
					}
				}
			}

			break;
		}
	}
}

void GfGameParty::DestroyedObject(GfObjHandle InObjHandle)
{
	if (PartyLeaderObjHandle == InObjHandle)
	{
		PartyLeaderObjHandle = GfObjHandle();
	}

	SetPartyStateForObjDestroy(InObjHandle);
}

void GfGameParty::UpdatePartyObjReady()
{
	CheckPartyObjReady();

	if (ObjReadyFrameCounter == 2)
	{
		if (bObjNotReady)
		{
			bObjNotReady = false;
			ObjReadyFrameCounter = 0;

			GfEventManager::CallPartyMembersOk(false);
		}
		else
		{
			GfEventManager::CallPartyMembersOk(true);
		}
	}
	else
	{
		if (bObjNotReady)
		{
			bObjNotReady = false;
			ObjReadyFrameCounter = 0;

			GfEventManager::CallPartyMembersOk(false);
		}
	}

	if (ObjReadyFrameCounter > 0 and ObjReadyFrameCounter < 100)
	{
		ObjReadyFrameCounter++;
	}

	GfObjHandle NewPartyLeaderObjHandle = GetLeader();

	if (NewPartyLeaderObjHandle and PartyLeaderObjHandle != NewPartyLeaderObjHandle)
	{
		PartyLeaderObjHandle = NewPartyLeaderObjHandle;

		GfEventManager::CallPartyLeaderChange(NewPartyLeaderObjHandle);
	}
}

void GfGameParty::CheckPartyObjReady()
{
	if (ObjReadyFrameCounter)
	{
		if (not IsReadyAllObjDisplay(false))
		{
			bObjNotReady = true;
		}
	}
	else
	{
		if (IsReadyAllObjDisplay(true))
		{
			ObjReadyFrameCounter = 1;
		}
	}

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfGamePartyActiveMemberInfo& Member = Members[i];

		if (Member.DriverObjHandle)
		{
			GfObjAcc DriverObjAcc(Member.DriverObjHandle);

			if (not CheckReadyObj(Member.DriverObjHandle, false) and not DriverObjAcc.IsDestroy() and not DriverObjAcc.IsRebuild())
			{
				SetPartyObjState(i, GfPartyObjState_NotOk);
			}
			else
			{
				GfDataObjAcc DriverDataAcc(Member.DriverObjHandle);
				uint32 BladeSlot = DriverDataAcc.GetActiveBladeSlot();

				if (BladeSlot != NO_INDEX)
				{
					if (GfObjHandle BladeObjHandle = Member.BladeObjHandles[BladeSlot])
					{
						GfObjAcc BladeObjAcc(BladeObjHandle);

						if (GfDataBlade::IsDummyBlade(BladeObjAcc.GetBladeId()))
						{
							SetPartyObjState(i, GfPartyObjState_Ok);
						}
						else if (BladeObjAcc.TestFlag(GfObjFlag_Stay) and GfObjUtil::IsLoading(BladeObjHandle))
						{
							SetPartyObjState(i, GfPartyObjState_NotOk);
						}
						else if (not CheckReadyObj(BladeObjHandle, false) and not BladeObjAcc.IsDestroy() and not BladeObjAcc.IsRebuild())
						{
							SetPartyObjState(i, GfPartyObjState_NotOk);
						}
						else if (not DriverDataAcc.GetHp())
						{
							SetPartyObjState(i, GfPartyObjState_NotOk);
						}
						else
						{
							SetPartyObjState(i, GfPartyObjState_Ok);
						}
					}
				}
				else
				{
					SetPartyObjState(i, GfPartyObjState_Ok);
				}
			}
		}
		else
		{
			SetPartyObjState(i, GfPartyObjState_None);
		}
	}
}

void GfGameParty::SetPartyObjState(uint32 InPartyIndex, GfPartyObjState InState)
{
	GfGamePartyActiveMemberInfo& Member = Members[InPartyIndex];

	if (Member.ObjState != InState)
	{
		GfPartyObjState PrevState = Member.ObjState;

		Member.ObjState = InState;

		if (InState == GfPartyObjState_Ok)
		{
			GfEventManager::CallPartyMemberOk(true, InPartyIndex);
		}
		else if (PrevState == GfPartyObjState_Ok)
		{
			GfEventManager::CallPartyMemberOk(false, InPartyIndex);
		}
	}
}

void GfGameParty::SetPartyStateForObjDestroy(GfObjHandle InObjHandle)
{
	GfObjAcc ObjAcc(InObjHandle);
	uint32 PartyIndex = ObjAcc.GetPartyIndex();

	if (PartyIndex != NO_INDEX)
	{
		SetPartyObjState(PartyIndex, GfPartyObjState_None);
	}
}

bool GfGameParty::IsReadyAllObjDisplay(bool bInRequireLeader)
{
	if (GfReqSmallComManager::IsExistCommand(GfSmallComType_CreatePartyObj))
	{
		return false;
	}

	if (IsMemberEmpty())
	{
		return false;
	}

	uint32 ObjCount = 0;

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		if (GfObjHandle DriverObjHandle = GetHandleDriver(i))
		{
			ObjCount++;

			if (not CheckReadyObj(DriverObjHandle, false))
			{
				return false;
			}
		}

		if (GfObjHandle BladeObjHandle = GetHandleBlade(i))
		{
			ObjCount++;

			GfObjAcc BladeObjAcc(BladeObjHandle);

			if (not GfDataBlade::IsDummyBlade(BladeObjAcc.GetId()))
			{
				if (not BladeObjAcc.TestFlag(GfObjFlag_Stay) or not GfObjUtil::IsLoading(BladeObjHandle))
				{
					if (not CheckReadyObj(BladeObjHandle, false))
					{
						return false;
					}
				}
			}
		}
	}

	if (not ObjCount)
	{
		return false;
	}

	if (bInRequireLeader and not GfGameManager::GetPartyLeader())
	{
		return false;
	}

	return true;
}
