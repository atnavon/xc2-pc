#include "Enemy.h"

#include "Binary.h"
#include "IEnemy.h"
#include "Obj.h"
#include "ObjEnemy.h"
#include "Set.h"
#include "Squad.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "gf/GfBdat_CHR_EnArrange.h"
#include "gf/GfBdat_CHR_EnParam.h"
#include "gf/GfBdat_FLD_ENActMove.h"
#include "gf/GfBdat_FLD_maplist.h"
#include "gf/GfBdat_RSC_En.h"
#include "gf/GfComBehaviorEnemy.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameObjManager.h"
#include "gf/GfGameUtil.h"
#include "gf/GfManager.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjManager.h"
#include "gf/GfObjSetupEnemy.h"
#include "gf/GfObjUtil.h"
#include "gf/GfQuestUtil.h"

#include "mm/Vector.h"

gmk::Enemy::Enemy()
{
}

gmk::Enemy::~Enemy()
{
	Dispose();
	DisposePopInfo();
}

void gmk::Enemy::Create(const gmk::EnemyParams& InParams)
{
	Dispose();

	const bdat::Sheet* Sheet = InParams.Sheet;
	const uint32 BdatId = InParams.Id;

	Params = InParams;

	uint32 MapId = GfGameManager::GetMapId();
	float PopHeight;
	float DepopHeight;
	float PopRadius;
	float DepopRadius;

	if (uint16 DispHeight = Sheet->GetUInt16Check("ene_disp_h", BdatId))
	{
		PopHeight = DispHeight;
	}
	else
	{
		PopHeight = FLD_maplist_ene_disp_h(MapId);
	}

	DepopHeight = PopHeight + FLD_maplist_ene_release_h(MapId);

	if (uint16 DispRadius = Sheet->GetUInt16Check("ene_disp_r", BdatId))
	{
		PopRadius = DispRadius;
	}
	else
	{
		PopRadius = FLD_maplist_ene_disp_r(MapId);
	}

	DepopRadius = PopRadius + FLD_maplist_ene_release_r(MapId);

	RepopTime = FLD_maplist_e_repoptime(MapId) * 60.0f;
	bPriority = Sheet->GetFlagValue("flag", BdatId, "ene_priority") != 0;
	SummonBitmap = 0;

	static constexpr const char* SummonFlagNames[] =
	{
		"pop_smn",
		"pop_smn2",
		"pop_smn3",
		"pop_smn4",
	};

	for (uint32 i = 0; i < mm::CountOf(SummonFlagNames); ++i)
	{
		if (Sheet->GetFlagValue("flag", BdatId, SummonFlagNames[i]))
		{
			mm::Bit::Set(SummonBitmap, i);
		}
	}

	SquadId = Sheet->GetUInt16Check("squadId", BdatId);
	SquadScale = Sheet->GetUInt16Check("squadScale", BdatId);

	if (not SquadScale)
	{
		SquadScale = 100;
	}

	WavePopInfo.bParty = Sheet->GetUInt8Check("party_flag", BdatId) != 0;
	WavePopInfo.Priority = Sheet->GetUInt8Check("Wpop_Priority", BdatId);
	WavePopInfo.TimerCond = Sheet->GetUInt16Check("Wpop_TimerCond", BdatId);
	WavePopInfo.PopCountCond = Sheet->GetUInt8Check("Wpop_PopNumCond", BdatId);
	WavePopInfo.BattleLockIndex = Sheet->GetUInt16Check("battlelockname", BdatId) - 1;

	if (const char* Name = Sheet->GetStringCheck("name", BdatId))
	{
		if (mm::String::Equals(Name, "ma20a_b05_23") or mm::String::Equals(Name, "ma20a_b05_24"))
		{
			bMultiBindSp = true;
		}
	}

	uint16 PopConditionId = Sheet->GetUInt16Check("Condition", BdatId);
	uint16 PopScenarioMin = Sheet->GetUInt16Check("ScenarioFlagMin", BdatId);
	uint16 PopScenarioMax = Sheet->GetUInt16Check("ScenarioFlagMax", BdatId);
	uint16 PopQuestId = Sheet->GetUInt16Check("QuestFlag", BdatId);
	uint8 PopQuestMin = Sheet->GetUInt8Check("QuestFlagMin", BdatId);
	uint8 PopQuestMax = Sheet->GetUInt8Check("QuestFlagMax", BdatId);
	uint32 PopTimeMask = Sheet->GetUInt32Check("POP_TIME", BdatId);
	uint8 PopWeatherMask = Sheet->GetUInt8Check("popWeather", BdatId);
	bool bPopCloud = Sheet->GetFlagValue("flag", BdatId, "popCloud");
	uint16 InvincibleQuestId = Sheet->GetUInt16Check("muteki_QuestFlag", BdatId);
	uint8 InvincibleQuestMin = Sheet->GetUInt8Check("muteki_QuestFlagMin", BdatId);
	uint8 InvincibleQuestMax = Sheet->GetUInt8Check("muteki_QuestFlagMax", BdatId);
	uint16 InvincibleConditionId = Sheet->GetUInt16Check("muteki_Condition", BdatId);

	gmk::Util::InitGameCond(PopCondition, PopConditionId);
	gmk::Util::InitScenarioCond(PopScenario, PopScenarioMin, PopScenarioMax);
	gmk::Util::InitQuestCond(PopQuest, PopQuestId, PopQuestMin, PopQuestMax);
	gmk::Util::InitTimeCond(PopTime, PopTimeMask);
	gmk::Util::InitWeatherCond(PopWeather, PopWeatherMask);

	if (bPopCloud)
	{
		gmk::Util::InitCloudCond(PopCloud, GfCloudSeaType_High);
	}

	gmk::Util::InitQuestCond(InvincibleQuest, InvincibleQuestId, InvincibleQuestMin, InvincibleQuestMax);
	gmk::Util::InitGameCond(InvincibleCondition, InvincibleConditionId);
	gmk::Util::InitDistCond(PopDistance, PopRadius, PopHeight);
	gmk::Util::InitDistCond(DepopDistance, DepopRadius, DepopHeight);

	uint32 SquadMemberCount = 0;

	const char* BdatValueNames[gmk::ENEMY_TYPE_MAX] =
	{
		"ene1num", "ene2num", "ene3num", "ene4num",
	};

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		SquadMemberCount += Sheet->GetUInt8(BdatValueNames[i], BdatId);
	}

	CreateSquad(SquadId, SquadMemberCount, SquadScale / 100.0f);

	UpdateFunc = &gmk::Enemy::SeqUpdatePopDepop;
}

void gmk::Enemy::Dispose()
{
	CondFlags.Clear();

	DisposeGameObjs(false, false);
	DisposeSquad();

	Params = gmk::EnemyParams();
}

void gmk::Enemy::Update(float InDeltaTime)
{
	if (not IsValid())
	{
		return;
	}

	UpdatePopDepopCond();

	UpdateFunc.TryInvoke(this, InDeltaTime);
}

void gmk::Enemy::SeqUpdatePopDepop(float InDeltaTime)
{
	if (not gmk::Util::IsInterestPosExist())
	{
		return;
	}

	if (CanPopGameObj())
	{
		if (not PopInfo.bValid or bForcePopRequest)
		{
			CreateGameObjs();

			Params.Interface->IEnemy_OnCreateGameObjs(GetPopCountMax());
		}

		if (CondFlags.Test(gmk::EnemyCondFlag_PopDist))
		{
			UpdatePopInfo();
		}
	}

	if (PopInfo.bValid)
	{
		UpdatePopWaiting(InDeltaTime);
	}

	if (CanDepopGameObj())
	{
		DisposeGameObjs(true, true);
	}
}

void gmk::Enemy::SeqUpdateRepop(float InDeltaTime)
{
	if (bClearRepopCounter)
	{
		bClearRepopCounter = false;
		RepopRemaining = 0.0f;
	}

	bool bPop = false;

	if (bForcePopRequest)
	{
		bPop = true;
	}
	else
	{
		RepopRemaining -= InDeltaTime;

		if (RepopRemaining <= 0.0f)
		{
			bPop = true;
		}
	}

	if (bPop)
	{
		RemoveDefeatedNamedEnemyInfo();

		UpdateFunc = &gmk::Enemy::SeqUpdatePopDepop;
	}
}

void gmk::Enemy::SeqWaitFadeOut(float InDeltaTime)
{
	if (not GetGameObjCount())
	{
		UpdateFunc = &gmk::Enemy::SeqUpdatePopDepop;
	}
}

void gmk::Enemy::CreateGameObjs()
{
	DisposeGameObjs(false, false);
	CreatePopInfo(Params.Sheet, Params.Id, ForcePopParams.GenusId);

	if (bForcePopRequest)
	{
		bForcePopRequest = false;
		bForcePop = true;
		bForcePopAll = ForcePopParams.bPopAll;
	}
	else
	{
		RemoveDefeatedNamedEnemyInfo();
	}
}

void gmk::Enemy::DisposeGameObjs(bool bInFadeOut, bool bInCheckEnable)
{
	if (not IsGameObjExist())
	{
		return;
	}

	uint32 GameObjCount = GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		if (GfObjHandle GameObjHandle = GetGameObjHandle(i))
		{
			if (not bInCheckEnable or GfGameUtil::IsEnableDeleteObj(GameObjHandle))
			{
				if (bInFadeOut)
				{
					gmk::Util::DisposeGameObj(GameObjHandle, 1.0f);
				}
				else
				{
					gmk::Util::DestroyGameObj(GameObjHandle);
				}
			}
		}
	}

	if (bInFadeOut and not bForcePop)
	{
		UpdateFunc = &gmk::Enemy::SeqWaitFadeOut;
	}
	else
	{
		DisposePopInfo();
	}

	if (bTrigger)
	{
		bTriggerPopCondMatched = false;
	}
}

void gmk::Enemy::RemoveGameObj(GfObjHandle InGameObjHandle)
{
	RemoveGameObj(InGameObjHandle, false);

	if (not GetGameObjCount())
	{
		bTriggerPopCondMatched = false;
	}
}

void gmk::Enemy::RemoveGameObj(GfObjHandle InGameObjHandle, bool bInDead)
{
	if (not InGameObjHandle)
	{
		return;
	}

	if (not PopInfo.bValid)
	{
		return;
	}

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (IsValid(TypeInfo))
		{
			if (TypeInfo.WaitingGameObjHandles->Remove(InGameObjHandle) or TypeInfo.GameObjHandles->Remove(InGameObjHandle))
			{
				if (bInDead)
				{
					TypeInfo.DeadCount++;
				}

				break;
			}
		}
	}

	if (not GetGameObjCount())
	{
		bool bDispose = bInDead;

		for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
		{
			gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

			if (IsValid(TypeInfo))
			{
				if (TypeInfo.Chance != 100)
				{
					bDispose = true;

					break;
				}
			}
		}

		if (bDispose)
		{
			DisposePopInfo();
		}
		else
		{
			for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
			{
				gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

				TypeInfo.DeadCount = 0;
				TypeInfo.QuestCount = 0;
			}
		}

		if (not bInDead)
		{
			RemoveDefeatedNamedEnemyInfo();
		}
	}
}

void gmk::Enemy::CreateSquad(uint32 InSquadId, uint32 InMemberCount, float InScale)
{
	DisposeSquad();

	if (InSquadId)
	{
		gmk::SquadParams SquadParams;

		SquadParams.SetId = Params.Obj->GetSet()->GetId();
		SquadParams.LeaderObjIndex = InSquadId - 1;
		SquadParams.MemberCount = InMemberCount;

		Squad = mm::New<gmk::Squad>(MM_TAG_ALLOC(GfMem_Program));
		Squad->Create(SquadParams);
		Squad->SetScale(InScale);
	}
}

void gmk::Enemy::DisposeSquad()
{
	mm::SafeRelease(Squad);
}

void gmk::Enemy::OnEnemyDead(GfObjHandle InGameObjHandle)
{
	gmk::Util::UnbindGameObj(InGameObjHandle);

	RemoveGameObj(InGameObjHandle, true);

	if (not GetGameObjCount())
	{
		bTriggerPopCondMatched = false;

		if (SummonBitmap == 0)
		{
			RepopRemaining = RepopTime;
			UpdateFunc = &gmk::Enemy::SeqUpdateRepop;
		}
	}
}

bool gmk::Enemy::HasArrangeId(uint32 InArrangeId, bool bInGuaranteeOnly)
{
	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		if (HasArrangeId(PopInfo.Types[i], InArrangeId, bInGuaranteeOnly))
		{
			return true;
		}
	}

	return false;
}

bool gmk::Enemy::HasArrangeId(const gmk::EnemyPopTypeInfo& InTypeInfo, uint32 InArrangeId, bool bInGuaranteeOnly)
{
	if (IsValid(InTypeInfo))
	{
		if (InTypeInfo.ArrangeId == InArrangeId)
		{
			if (not bInGuaranteeOnly or InTypeInfo.Chance >= 100)
			{
				return true;
			}
		}
	}

	return false;
}

bool gmk::Enemy::HasGenusId(uint32 InGenusId, bool bInGuaranteeOnly)
{
	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		if (HasGenusId(PopInfo.Types[i], InGenusId, bInGuaranteeOnly))
		{
			return true;
		}
	}

	return false;
}

bool gmk::Enemy::HasGenusId(const gmk::EnemyPopTypeInfo& InTypeInfo, uint32 InGenusId, bool bInGuaranteeOnly)
{
	if (IsValid(InTypeInfo))
	{
		if (InTypeInfo.GenusId == InGenusId)
		{
			if (not bInGuaranteeOnly or InTypeInfo.Chance >= 100)
			{
				return true;
			}
		}
	}

	return false;
}

void gmk::Enemy::SetTriggerPopCondMatched(bool bInMatched)
{
	bTrigger = true;
	bTriggerPopCondMatched = bInMatched;
}

bool gmk::Enemy::ClearRepopCounter()
{
	if (UpdateFunc != &gmk::Enemy::SeqUpdateRepop)
	{
		return false;
	}

	bClearRepopCounter = true;

	return true;
}

void gmk::Enemy::SetWaveBound()
{
	bWaveBound = true;
}

void gmk::Enemy::SetWaveJustPop()
{
	bWaveJustPop = true;
}

bool gmk::Enemy::RequestForcePop(const gmk::EnemyForcePopParams& InParams)
{
	if (GetGameObjCount() != 0)
	{
		return false;
	}

	if (SummonBitmap != 0 and CondFlags.Test(gmk::EnemyCondFlag_DepopDist))
	{
		return false;
	}

	bForcePopRequest = true;
	ForcePopParams = InParams;

	return true;
}

bool gmk::Enemy::IsForcePopRequested() const
{
	return bForcePopRequest;
}

void gmk::Enemy::RemoveDefeatedNamedEnemyInfo()
{
	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (IsValid(TypeInfo) and IsDefeatedNamed(TypeInfo))
		{
			DisposePopInfo(TypeInfo);
		}
	}
}

void gmk::Enemy::SetDisp(bool bInDisp)
{
	bDisp = bInDisp;

	ApplyDisp();
}

void gmk::Enemy::ApplyDisp()
{
	uint32 GameObjCount = GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		ApplyDisp(GetGameObjHandle(i));
	}
}

void gmk::Enemy::ApplyDisp(GfObjHandle InGameObjHandle)
{
	if (gmk::Util::GetBoundGameObj(InGameObjHandle))
	{
		gmk::Util::SetGameObjDisp(InGameObjHandle, bDisp);
	}
}

void gmk::Enemy::CreatePopInfo(const bdat::Sheet* InSheet, uint32 InBdatId, uint8 InGenusId)
{
	DisposePopInfo();

	PopInfo.bPriority = InSheet->GetFlagValue("flag", InBdatId, "ene_priority") != 0;
	PopInfo.PopAction = (GfEnemyPopAction)InSheet->GetUInt8Check("pop_act_type", InBdatId);

	const char* BdatValueNames[][gmk::ENEMY_TYPE_MAX] =
	{
		{ "ene1ID", "ene2ID", "ene3ID", "ene4ID" },
		{ "ene1Lv", "ene2Lv", "ene3Lv", "ene4Lv" },
		{ "ene1Per", "ene2Per", "ene3Per", "ene4Per" },
		{ "ene1num", "ene2num", "ene3num", "ene4num" },
		{ "ene1move", "ene2move", "ene3move", "ene4move" },
	};

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		TypeInfo = gmk::EnemyPopTypeInfo();
		TypeInfo.ArrangeId = InSheet->GetUInt16Check(BdatValueNames[0][i], InBdatId);

		if (TypeInfo.ArrangeId)
		{
			uint32 ParamId = CHR_EnArrange_ParamID(TypeInfo.ArrangeId);
			uint32 ResourceId = CHR_EnParam_ResourceID(ParamId);
			uint32 GenusId = RSC_En_TypeGenus(ResourceId);

			if (not InGenusId or InGenusId == GenusId)
			{
				TypeInfo.GenusId = GenusId;
				TypeInfo.LevelRev = InSheet->GetInt8Check(BdatValueNames[1][i], InBdatId);
				TypeInfo.Chance = InSheet->GetUInt8Check(BdatValueNames[2][i], InBdatId);
				TypeInfo.PopCountMax = 0;

				uint32 Count = InSheet->GetUInt8Check(BdatValueNames[3][i], InBdatId);

				for (uint32 j = 0; j < Count; ++j)
				{
					if (TypeInfo.Chance > mm::ThreadRand::IntExc(100))
					{
						TypeInfo.PopCountMax++;
					}
				}

				if (TypeInfo.PopCountMax > 0)
				{
					TypeInfo.WaitingGameObjHandles = mm::New<mm::Vector<GfObjHandle>>(MM_TAG_ALLOC(GfMem_Program));
					TypeInfo.WaitingGameObjHandles->Initialize(GfMem_Program, TypeInfo.PopCountMax);
					TypeInfo.GameObjHandles = mm::New<mm::Vector<GfObjHandle>>(MM_TAG_ALLOC(GfMem_Program));
					TypeInfo.GameObjHandles->Initialize(GfMem_Program, TypeInfo.PopCountMax);
					TypeInfo.ActMoveId = InSheet->GetUInt8Check(BdatValueNames[4][i], InBdatId);

					if (not TypeInfo.ActMoveId)
					{
						TypeInfo.ActMoveId = RSC_En_FldMoveType(ResourceId);
					}

					if (not TypeInfo.ActMoveId)
					{
						TypeInfo.ActMoveId = FLD_ENActMove->GetFirstRowId();
					}

					TypeInfo.ActType = (GfEnemyActType)RSC_En_ActType(ResourceId);
					TypeInfo.bNavi = TypeInfo.ActType != GfEnemyActType_Fly;
					TypeInfo.ChestHeight = RSC_En_ChestHeight(ResourceId) / 100.0f;
				}
			}
		}
	}

	PopInfo.bValid = true;
}

void gmk::Enemy::DisposePopInfo()
{
	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		DisposePopInfo(PopInfo.Types[i]);
	}

	PopInfo.bValid = false;
}

void gmk::Enemy::DisposePopInfo(gmk::EnemyPopTypeInfo& InTypeInfo)
{
	mm::SafeDelete(GfMem_Program, InTypeInfo.WaitingGameObjHandles);
	mm::SafeDelete(GfMem_Program, InTypeInfo.GameObjHandles);

	InTypeInfo.WaitElapsed = 0.0f;
}

void gmk::Enemy::UpdatePopInfo()
{
	if (not Params.Obj->CanCreateGameObj())
	{
		return;
	}

	bool bCanPopSquadMember = false;

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (not IsValid(TypeInfo))
		{
			continue;
		}

		if (SquadId)
		{
			if (i == 0)
			{
				if (GetGameObjCount(TypeInfo))
				{
					bCanPopSquadMember = gmk::Util::CanPopSquadMember(GetGameObjHandle(TypeInfo, 0));
				}
			}
			else
			{
				if (not bCanPopSquadMember)
				{
					return;
				}
			}

			bool bAnyHoming = false;
			uint32 GameObjCount = GetGameObjCount();

			for (uint32 j = 0; j < GameObjCount; ++j)
			{
				if (gmk::Util::IsEnemyHoming(GetGameObjHandle(j)))
				{
					bAnyHoming = true;

					break;
				}
			}

			if (bAnyHoming)
			{
				continue;
			}
		}

		uint32 Count = GetGameObjCount(TypeInfo) + TypeInfo.QuestCount + TypeInfo.DeadCount;

		if (Count >= TypeInfo.PopCountMax)
		{
			continue;
		}

		bool bQuestFull = false;

		while (true)
		{
			uint32 RemainCount = GfQuestUtil::GetEnemyPopRemainCount(TypeInfo.ArrangeId);

			if (RemainCount == NO_INDEX or RemainCount > GfGameUtil::GetObjCountByEnemyArrangeId(TypeInfo.ArrangeId))
			{
				break;
			}

			TypeInfo.QuestCount++;
			Count++;

			if (Count >= TypeInfo.PopCountMax)
			{
				bQuestFull = true;

				break;
			}
		}

		if (bQuestFull)
		{
			continue;
		}

		if (GfObjHandle GameObjHandle = GfObjFactory::CreateGmkEnemy(TypeInfo.ArrangeId, TypeInfo.LevelRev, PopInfo.bPriority ? 0 : 1, mm::Vec3::Zero, mm::Vec3::Zero, true))
		{
			GfGameUtil::SetGameObjWait(GameObjHandle, true);

			ApplyDisp(GameObjHandle);

			GfObjSetupEnemy* GameObjSetup = GfObjUtil::GetSetupEnemy(GameObjHandle);

			GameObjSetup->SetPopAction(PopInfo.PopAction);

			GameObjSetup->ActMoveId = TypeInfo.ActMoveId;
			GameObjSetup->BattleDelay = ForcePopParams.BattleDelay;
			GameObjSetup->bSnapToGround = TypeInfo.bNavi and Params.Interface->IEnemy_IsYSnap();
			GameObjSetup->bSummon = SummonBitmap != 0;

			if (TypeInfo.ActType == GfEnemyActType_Float)
			{
				GameObjSetup->Position.Y -= TypeInfo.ChestHeight * GameObjSetup->Scale.X;
			}

			TypeInfo.WaitingGameObjHandles->Add(GameObjHandle);

			gmk::Util::BindGameObj(GameObjHandle, Params.Obj);

			if (bMultiBindSp)
			{
				GfObjManager::SetMultiBind(GameObjHandle, 65001, 2, false);
			}

			break;
		}
	}
}

void gmk::Enemy::UpdatePopWaiting(float InDeltaTime)
{
	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (IsValid(TypeInfo))
		{
			for (GfObjHandle GameObjHandle : *TypeInfo.GameObjHandles)
			{
				GfObjAcc GameObjAcc(GameObjHandle);

				if (not GameObjAcc.IsValidModel() or not GfGameObjManager::IsValidGameObj(GameObjHandle, true) or GfGameUtil::IsGameObjWait(GameObjHandle))
				{
					return;
				}
			}
		}
	}

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (IsValid(TypeInfo))
		{
			if (not TypeInfo.WaitingGameObjHandles->IsEmpty())
			{
				TypeInfo.WaitElapsed += InDeltaTime;

				bool bTimeout = TypeInfo.WaitElapsed > 5.0f;

				GfObjHandle GameObjHandle = TypeInfo.WaitingGameObjHandles->Rand();
				GfObjAcc GameObjAcc(GameObjHandle);

				if (GfObj* GameObj = GameObjAcc.GetObj())
				{
					if (GfComBehaviorEnemy* BehaviorComponent = GameObj->GetBehaviorEnemyComponent())
					{
						mm::Vec3 Position = mm::Vec3::Zero;
						mm::Vec3 Rotation = mm::Vec3::Zero;
						bool bValidPosRot = FindPopPosRot(Position, Rotation, GameObjHandle, TypeInfo);

						if (not bValidPosRot and bTimeout)
						{
							FixPopPosRotTimeout(Position, Rotation, GameObjHandle);

							bValidPosRot = true;
						}

						if (bValidPosRot)
						{
							bool bValidWaterHeight = gmk::Util::CheckPopWaterHeight(TypeInfo.ActType, Position, TypeInfo.ChestHeight);

							if (not bValidWaterHeight and bTimeout)
							{
								FixPopPosRotTimeout(Position, Rotation, GameObjHandle);

								bValidWaterHeight = true;
							}

							if (bValidWaterHeight)
							{
								if (BehaviorComponent->UpdatePopPosRot(Position, Rotation, bTimeout, TypeInfo.ActType != GfEnemyActType_Fly) and Params.Interface->IEnemy_OnPopGameObj(GameObjHandle))
								{
									TypeInfo.WaitingGameObjHandles->Remove(GameObjHandle);
									TypeInfo.GameObjHandles->Add(GameObjHandle);

									BehaviorComponent->OnPopped();

									GfGameUtil::SetGameObjWait(GameObjHandle, false);

									if (bWaveBound)
									{
										if (not gmk::Util::IsValidGameCond(InvincibleCondition) and not gmk::Util::IsValidQuestCond(InvincibleQuest))
										{
											if (TypeInfo.ActType != GfEnemyActType_Walk)
											{
												BehaviorComponent->ChangeBattleAfterIdle();
											}
											else if (BehaviorComponent->GetDrawDuration() > 0.0f)
											{
												BehaviorComponent->ChangeBattle();
											}
											else
											{
												BehaviorComponent->SetState(GfEnemyState_Battle);
											}

											BehaviorComponent->SetBattleLockFree();
										}
									}
								}
							}

							return;
						}
					}
				}
			}
		}
	}
}

void gmk::Enemy::UpdatePopDepopCond()
{
	if (bWaveBound and bTrigger)
	{
		CondFlags.Set(gmk::EnemyCondFlag_PopCommon, IsPopCondMatchedExceptDist());
		CondFlags.Set(gmk::EnemyCondFlag_PopDist, bTriggerPopCondMatched);
		CondFlags.Set(gmk::EnemyCondFlag_DepopDist, false);
	}
	else
	{
		CondFlags.Set(gmk::EnemyCondFlag_PopCommon, bForcePopRequest or bForcePopAll or IsPopCondMatchedExceptDist());

		if (bTrigger)
		{
			CondFlags.Set(gmk::EnemyCondFlag_PopDist, bTriggerPopCondMatched);
		}
		else
		{
			CondFlags.Set(gmk::EnemyCondFlag_PopDist, IsPopDistCondMatched());
		}

		CondFlags.Set(gmk::EnemyCondFlag_DepopDist, IsDepopDistCondMatched());
	}
}

bool gmk::Enemy::IsPopDistCondMatched() const
{
	mm::Vec3 CheckPos;

	if (not Params.Interface->IEnemy_GetCheckPos(CheckPos))
	{
		return false;
	}

	return gmk::Util::CheckDistCond(PopDistance, CheckPos);
}

bool gmk::Enemy::IsDepopDistCondMatched() const
{
	mm::Vec3 CheckPos;

	if (not Params.Interface->IEnemy_GetCheckPos(CheckPos))
	{
		return false;
	}

	return not gmk::Util::CheckDistCond(DepopDistance, CheckPos);
}

bool gmk::Enemy::IsPopCondMatchedExceptDist() const
{
	if (SummonBitmap != 0)
	{
		return false;
	}

	if (IsInvincibleCondMatched())
	{
		return true;
	}

	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(PopQuest) and not gmk::Util::CheckQuestCond(PopQuest))
	{
		return false;
	}

	if (gmk::Util::IsValidGameCond(PopCondition) and not gmk::Util::CheckGameCond(PopCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidTimeCond(PopTime) and not gmk::Util::CheckTimeCond(PopTime))
	{
		return false;
	}

	if (gmk::Util::IsValidWeatherCond(PopWeather) and not gmk::Util::CheckWeatherCond(PopWeather))
	{
		return false;
	}

	if (gmk::Util::IsValidCloudCond(PopCloud) and not gmk::Util::CheckCloudCond(PopCloud))
	{
		return false;
	}

	if (GfManager::IsExecModeTheater())
	{
		return false;
	}

	return true;
}

bool gmk::Enemy::IsPopCondMatchedOfSummon() const
{
	if (gmk::Util::IsValidScenarioCond(PopScenario) and not gmk::Util::CheckScenarioCond(PopScenario))
	{
		return false;
	}

	return true;
}

bool gmk::Enemy::IsInvincibleCondMatched() const
{
	if (gmk::Util::IsValidGameCond(InvincibleCondition) and not gmk::Util::CheckGameCond(InvincibleCondition))
	{
		return false;
	}

	if (gmk::Util::IsValidQuestCond(InvincibleQuest))
	{
		return gmk::Util::CheckQuestCond(InvincibleQuest);
	}
	else
	{
		return gmk::Util::IsValidGameCond(InvincibleCondition);
	}
}

bool gmk::Enemy::FindPopPosRot(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle, const gmk::EnemyPopTypeInfo& InTypeInfo)
{
	if (FLD_ENActMove_actMove_Atr(InTypeInfo.ActMoveId) & GfEnemyMoveFlag_Circle)
	{
		if (gmk::ObjEnemy* EnemyObj = gmk::Util::GetBoundGameObj(InGameObjHandle)->TryAs<gmk::ObjEnemy>())
		{
			float Yaw = mm::ThreadRand::Float(MM_PI2);

			OutPosition = EnemyObj->GetPosition() + mm::Quat::Rotate(mm::Quat::Yaw(Yaw), mm::Vec3::UnitX * EnemyObj->GetBinData().WalkDistance);
			OutRotation = mm::Vec3(0.0f, Yaw, 0.0f);

			return true;
		}
	}
	else
	{
		return Params.Interface->IEnemy_FindPopPosRot(OutPosition, OutRotation, InGameObjHandle, InTypeInfo);
	}

	return false;
}

void gmk::Enemy::FixPopPosRotTimeout(mm::Vec3& OutPosition, mm::Vec3& OutRotation, GfObjHandle InGameObjHandle)
{
	if (bWaveJustPop)
	{
		if (gmk::ObjEnemy* EnemyObj = gmk::Util::GetBoundGameObj(InGameObjHandle)->TryAs<gmk::ObjEnemy>())
		{
			GfObjAcc GameObjAcc(InGameObjHandle);

			if (GfObj* GameObj = GameObjAcc.GetObj())
			{
				if (GfComBehaviorEnemy* BehaviorComponent = GameObj->GetBehaviorEnemyComponent())
				{
					if (BehaviorComponent->IsSquadMember())
					{
						if (not EnemyObj->GetSquad()->GetPosRot(OutPosition, OutRotation.Y, EnemyObj->GetMatrix(false), BehaviorComponent->GetSquadIndex()))
						{
							OutPosition = EnemyObj->GetPosition();
							OutRotation = EnemyObj->GetRotation();
						}
					}
					else if (EnemyObj->GetShapeType() == gmk::ShapeType_Point)
					{
						OutPosition = EnemyObj->GetPosition();
						OutRotation = EnemyObj->GetRotation();
					}
					else
					{
						OutPosition = EnemyObj->GetPositionInShape(false);
						OutRotation.Y = mm::ThreadRand::Float(-MM_PI, MM_PI);
					}

					OutRotation.X = 0.0f;
					OutRotation.Z = 0.0f;
				}
			}
		}
	}
}

bool gmk::Enemy::CanPopGameObj() const
{
	return CondFlags.Test(gmk::EnemyCondFlag_PopCommon);
}

bool gmk::Enemy::CanDepopGameObj() const
{
	if (not IsGameObjExist())
	{
		return false;
	}

	if (SummonBitmap != 0)
	{
		if (not IsPopCondMatchedOfSummon())
		{
			return true;
		}
	}
	else if (not bForcePop)
	{
		if (not CondFlags.Test(gmk::EnemyCondFlag_PopCommon))
		{
			return true;
		}
	}

	if (CondFlags.Test(gmk::EnemyCondFlag_DepopDist))
	{
		return true;
	}

	return false;
}

bool gmk::Enemy::IsPopFinished() const
{
	if (mm::Math::IsWithin(GfObjManager::GetObjCapacity(GfObjType_Enemy), 1, GfObjManager::GetObjCount(GfObjType_Enemy)))
	{
		return true;
	}

	if (not CondFlags.Test(gmk::EnemyCondFlag_PopCommon) or not CondFlags.Test(gmk::EnemyCondFlag_PopDist))
	{
		return true;
	}

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		const gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (not IsPopFinished(TypeInfo))
		{
			return false;
		}
	}

	return true;
}

bool gmk::Enemy::IsPopFinished(const gmk::EnemyPopTypeInfo& InTypeInfo) const
{
	if (InTypeInfo.ArrangeId and IsDefeatedNamed(InTypeInfo))
	{
		return true;
	}

	uint32 Count = GetGameObjCount(InTypeInfo) + InTypeInfo.QuestCount + InTypeInfo.DeadCount;

	if (Count == InTypeInfo.PopCountMax)
	{
		return true;
	}

	return false;
}

bool gmk::Enemy::IsDefeatedNamed(const gmk::EnemyPopTypeInfo& InTypeInfo) const
{
	if (GfDataEnemy::IsNamed(InTypeInfo.ArrangeId))
	{
		return GfDataEnemy::GetDefeatCount(InTypeInfo.ArrangeId) > 0;
	}

	return false;
}

bool gmk::Enemy::IsValid() const
{
	if (not Params.Obj)
	{
		return false;
	}

	if (not Params.Sheet)
	{
		return false;
	}

	if (not Params.Id)
	{
		return false;
	}

	return true;
}

bool gmk::Enemy::IsValid(const gmk::EnemyPopTypeInfo& InTypeInfo) const
{
	return InTypeInfo.WaitingGameObjHandles and InTypeInfo.GameObjHandles;
}

bool gmk::Enemy::IsValidView() const
{
	if (not IsPopFinished())
	{
		return false;
	}

	uint32 GameObjCount = GetGameObjCount();

	for (uint32 i = 0; i < GameObjCount; ++i)
	{
		if (GfObjHandle GameObjHandle = GetGameObjHandle(i))
		{
			if (not GfObjUtil::IsSearchEmptyResource(GameObjHandle))
			{
				if (not gmk::Util::IsValidView(GameObjHandle))
				{
					return false;
				}
			}
		}
	}

	return true;
}

bool gmk::Enemy::IsPopInfoValid() const
{
	return PopInfo.bValid;
}

bool gmk::Enemy::IsPopWaveRequest() const
{
	return CondFlags.Test(gmk::EnemyCondFlag_PopDist);
}

bool gmk::Enemy::IsRepop() const
{
	if (RepopRemaining > 0.0f)
	{
		return false;
	}

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		const gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (TypeInfo.QuestCount == TypeInfo.PopCountMax)
		{
			return false;
		}
	}

	return true;
}

bool gmk::Enemy::IsGameObjExist() const
{
	if (not IsValid())
	{
		return false;
	}

	return GetGameObjCount() != 0;
}

uint32 gmk::Enemy::GetPopCountMax() const
{
	uint32 PopCount = 0;

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		PopCount += PopInfo.Types[i].PopCountMax;
	}

	return PopCount;
}

uint32 gmk::Enemy::GetGameObjCount() const
{
	uint32 Count = 0;

	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		Count += GetGameObjCount(PopInfo.Types[i]);
	}

	return Count;
}

uint32 gmk::Enemy::GetGameObjCount(const gmk::EnemyPopTypeInfo& InTypeInfo) const
{
	if (not IsValid(InTypeInfo))
	{
		return 0;
	}

	return InTypeInfo.WaitingGameObjHandles->GetSize() + InTypeInfo.GameObjHandles->GetSize();
}

GfObjHandle gmk::Enemy::GetGameObjHandle(uint32 InIndex) const
{
	for (uint32 i = 0; i < gmk::ENEMY_TYPE_MAX; ++i)
	{
		const gmk::EnemyPopTypeInfo& TypeInfo = PopInfo.Types[i];

		if (IsValid(TypeInfo))
		{
			if (InIndex < TypeInfo.GameObjHandles->GetSize())
			{
				return (*TypeInfo.GameObjHandles)[InIndex];
			}
			else
			{
				InIndex -= TypeInfo.GameObjHandles->GetSize();
			}

			if (InIndex < TypeInfo.WaitingGameObjHandles->GetSize())
			{
				return (*TypeInfo.WaitingGameObjHandles)[InIndex];
			}
			else
			{
				InIndex -= TypeInfo.WaitingGameObjHandles->GetSize();
			}
		}
	}

	return GfObjHandle();
}

GfObjHandle gmk::Enemy::GetGameObjHandle(const gmk::EnemyPopTypeInfo& InTypeInfo, uint32 InIndex) const
{
	if (not IsValid(InTypeInfo))
	{
		return GfObjHandle();
	}

	if (InIndex < InTypeInfo.GameObjHandles->GetSize())
	{
		return (*InTypeInfo.GameObjHandles)[InIndex];
	}

	InIndex -= InTypeInfo.GameObjHandles->GetSize();

	if (InIndex < InTypeInfo.WaitingGameObjHandles->GetSize())
	{
		return (*InTypeInfo.WaitingGameObjHandles)[InIndex];
	}

	return GfObjHandle();
}

gmk::Squad* gmk::Enemy::GetSquad() const
{
	return Squad;
}

const gmk::EnemyWavePopInfo& gmk::Enemy::GetWavePopInfo() const
{
	return WavePopInfo;
}

const gmk::DistHeightCond& gmk::Enemy::GetDepopDistance() const
{
	return DepopDistance;
}

uint8 gmk::Enemy::GetSummonBitmap() const
{
	return SummonBitmap;
}
