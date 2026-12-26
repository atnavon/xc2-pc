#include "GfGameArena.h"

#include "GfArenaBattle.h"
#include "GfArenaJingle.h"
#include "GfArenaParty.h"
#include "GfArenaReward.h"
#include "GfArenaUtil.h"
#include "GfBdat_BTL_ChBtl.h"
#include "GfDataEvent.h"
#include "GfDataFlags.h"
#include "GfDataManager.h"
#include "GfDataMap.h"
#include "GfDataSound.h"
#include "GfEventManager.h"
#include "GfGameCondition.h"
#include "GfGameManager.h"
#include "GfItemUtil.h"
#include "GfManager.h"
#include "GfMenuCallContext.h"
#include "GfMenuManager.h"
#include "GfMenuObjSalvage.h"
#include "GfPlayComBattleChallenge.h"
#include "GfPlayFactory.h"
#include "GfSaveData.h"
#include "GfSequentialPlay.h"
#include "GfSmallComAchievement.h"

#include "btl/BattleChallengeManager.h"

#include "fw/SoundManager.h"
#include "fw/SoundResource.h"

#include "ml/MicroThread.h"

void GfGameArena::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->UpdateInfo = InUpdateInfo;

	if (This->MicroGroup)
	{
		ml::MicroThread::UpdateGroup(This->MicroGroup);

		if (not This->MicroThread)
		{
			ml::MicroThread::ReleaseGroup(This->MicroGroup);

			This->MicroGroup = ml::MICROGROUP();
		}
	}

	This->Jingle->Update(InUpdateInfo);
}

void GfGameArena::UpdateMicroThreadEntry()
{
	while (true)
	{
		This->StateMachine.Update(This->UpdateInfo);

		Sleep();
	}
}

void GfGameArena::SetupGame()
{
	GfArenaData& ArenaData = GfDataManager::GetGameData().Arena;

	for (uint32 ChallengeId : This->ChallengeIds)
	{
		GfArenaChallengeData& ChallengeData = ArenaData.Challenges[ChallengeId];

		if (not ChallengeData.bSetup)
		{
			ChallengeData.bSetup = true;

			if (BTL_ChBtl_Hide(ChallengeId))
			{
				ChallengeData.State = GfArenaChallengeState_None;
			}
			else
			{
				ChallengeData.State = GfArenaChallengeState_Ready;
			}
		}
	}
}

void GfGameArena::Sleep(uint32 InTicks)
{
	ml::MicroThread::SleepTicks(InTicks);
}

void GfGameArena::Start(const GfArenaStartInfo& InStartInfo)
{
	if (IsEnableStartBattle())
	{
		This->Battle->Start(InStartInfo);
		This->MenuInfo = GetMenuInfo(InStartInfo.ChallengeId, InStartInfo.Difficulty);
	}

	if (This->StateMachine.GetState() == GfArenaStateType_Field)
	{
		if (GfArenaUtil::GetPlayEventId(InStartInfo.ChallengeId) and not GfArenaUtil::IsPlayEvent(InStartInfo.ChallengeId))
		{
			GfArenaUtil::SetPlayEvent(InStartInfo.ChallengeId);

			This->StateMachine.SetState(GfArenaStateType_Event);
		}
		else
		{
			This->StateMachine.SetState(GfArenaStateType_BattleStart);
		}
	}
}

void GfGameArena::NotifyBattleMap()
{
	This->Battle->NotifyMapJump();
}

void GfGameArena::NotifyPlayerDead()
{
	if (GfManager::IsExecModeTheater())
	{
		return;
	}

	if (This->StateMachine.GetState() == GfArenaStateType_Field and not GfSequentialPlay::IsPlay())
	{
		GfPlayFactory::CreateArenaBattleReturnMapJump(225);
	}
}

void GfGameArena::SetActive(bool bInEnable)
{
	GfDataFlags::Set(GfFlag1_ArenaActive, bInEnable);
}

void GfGameArena::LeaveStart()
{
	if (IsActive())
	{
		This->bLeaving = true;
	}
}

void GfGameArena::LeaveEnd()
{
	This->bLeaving = false;

	SetActive(false);

	if (not GfGameManager::IsLeaveGame())
	{
		This->StateMachine.SetState(GfArenaStateType_Wait);
	}
}

void GfGameArena::LoseStart()
{
	This->Battle->LoseStart();
}

void GfGameArena::Lose()
{
	This->Battle->Lose();
}

void GfGameArena::Win()
{
	This->Battle->Win();
}

void GfGameArena::GiveUp()
{
	This->Battle->GiveUp();
}

void GfGameArena::Retry()
{
	This->Battle->Retry();
}

void GfGameArena::AddScore(uint32 InScore)
{
	This->Battle->AddScore(InScore);
}

void GfGameArena::AddEtherCube(uint32 InCount)
{
	This->Battle->AddEtherCube(InCount);
}

void GfGameArena::CreateMapSound()
{
	fw::SoundResourceParams Params;

	Params.Category = fw::SoundCategory_Field;

	This->SoundResource = fw::SoundResource::Request(fw::Mem_SoundPool, GfDataSound::GetFullPath("dlc_se_btl_chbtl"), Params);

	while (not This->SoundResource->IsLoaded())
	{
		Sleep();
	}

	This->SoundPack = fw::SoundManager::Get().FindPack("dlc_se_btl_chbtl");
}

void GfGameArena::DestroyMapSound()
{
	This->SoundPack = nullptr;

	mm::SafeRelease(This->SoundResource);
}

void GfGameArena::PlayJingle(uint32 InBgmId, float InVolume, float InDelay)
{
	This->Jingle->Play(InBgmId, InVolume, InDelay);
}

void GfGameArena::StopJingle()
{
	This->Jingle->Stop();
}

GfArenaMenuInfo& GfGameArena::GetMenuInfo()
{
	return This->MenuInfo;
}

GfArenaMenuInfo GfGameArena::GetMenuInfo(uint32 InChallengeId, GfGameDifficulty InDifficulty)
{
	GfArenaMenuInfo MenuInfo;

	MenuInfo.ChallengeId = InChallengeId;
	MenuInfo.LevelMax = BTL_ChBtl_MaxLevel(InChallengeId);
	MenuInfo.Type = (GfArenaChallengeType)BTL_ChBtl_Type(InChallengeId);
	MenuInfo.Difficulty = BTL_ChBtl_Difficult(InChallengeId);
	MenuInfo.JoinNumber = BTL_ChBtl_JoinNumber(InChallengeId);
	MenuInfo.TimeLimit = BTL_ChBtl_TimeLimit(InChallengeId);

	bool bHasItem = true;

	if (uint32 NeedItemId = BTL_ChBtl_NeedItem(InChallengeId))
	{
		bHasItem = GfItemUtil::GetBoxItemCount(NeedItemId) > 0;
	}

	if (bHasItem)
	{
		if (uint32 ConditionId = BTL_ChBtl_Condition(InChallengeId))
		{
			MenuInfo.bCondition = GfGameCondition::IsCondition(ConditionId);
		}
		else
		{
			MenuInfo.bCondition = true;
		}

		if (uint32 Condition2Id = BTL_ChBtl_Condition2(InChallengeId))
		{
			MenuInfo.bCondition2 = GfGameCondition::IsCondition(Condition2Id);
		}
		else
		{
			MenuInfo.bCondition2 = true;
		}
	}

	MenuInfo.bHide = BTL_ChBtl_Hide(InChallengeId);

	if (uint32 HideConditionId = BTL_ChBtl_HideCondition(InChallengeId))
	{
		MenuInfo.bHideCondition = GfGameCondition::IsCondition(HideConditionId);
	}

	MenuInfo.NeedDefeat = BTL_ChBtl_NeedDefeat(InChallengeId);

	for (uint32 i = 0; i < BTL_ChBtl_Driver_COUNT; ++i)
	{
		MenuInfo.DriverIds[i] = BTL_ChBtl_Driver(InChallengeId, i);
	}

	MenuInfo.State = GetArenaData().Challenges[InChallengeId].State;

	const GfArenaChallengeRecordData& RecordData = GfArenaUtil::GetArenaChallengeRecordData(InChallengeId, InDifficulty);

	MenuInfo.ClearTime = RecordData.ClearTime;
	MenuInfo.RecordClearTime = RecordData.ClearTime;
	MenuInfo.Score = RecordData.Score;
	MenuInfo.EtherCube = RecordData.EtherCube;

	GfArenaStartInfo StartInfo;

	StartInfo.ChallengeId = InChallengeId;
	StartInfo.Difficulty = InDifficulty;

	GfArenaUtil::SetupDriverLimit(MenuInfo.LimitInfo, StartInfo);
	GfArenaUtil::SetupBladeLimit(MenuInfo.LimitInfo, StartInfo);

	return MenuInfo;
}

uint32 GfGameArena::GetWeaponDamage(GfObjHandle InObjHandle)
{
	return This->Party->GetWeaponDamage(This->Battle->GetStartInfo(), InObjHandle);
}

bool GfGameArena::IsActive()
{
	return GfDataFlags::Get(GfFlag1_ArenaActive);
}

bool GfGameArena::IsLeave()
{
	return GfManager::IsDestroyNow() or This->bLeaving;
}

bool GfGameArena::IsBattleNow()
{
	return This->StateMachine.GetState() == GfArenaStateType_BattleExec;
}

bool GfGameArena::IsBattleExec()
{
	return This->Battle->IsBattleExec();
}

bool GfGameArena::IsStateDestroy()
{
	return This->StateMachine.GetState() == GfArenaStateType_Destroy;
}

bool GfGameArena::IsPlayEvent()
{
	return This->StateMachine.GetState() == GfArenaStateType_Event;
}

bool GfGameArena::IsEnableStartBattle()
{
	return This->StateMachine.GetState() == GfArenaStateType_Field;
}

bool GfGameArena::IsInvalidTutorial()
{
	return This->Battle->IsBattleAfter() or This->StateMachine.GetState() == GfArenaStateType_BattleReturn;
}

bool GfGameArena::IsBusy()
{
	return GfPlayComBattleChallenge::GetPtr() != nullptr;
}

GfArenaParty& GfGameArena::GetParty()
{
	return *This->Party;
}

GfArenaBattle& GfGameArena::GetBattle()
{
	return *This->Battle;
}

GfArenaData& GfGameArena::GetArenaData()
{
	return GfDataManager::GetGameData().Arena;
}

GfGameArena::GfGameArena()
	: StateMachine(GfMem_Program)
{
	Party = mm::New<GfArenaParty>(MM_TAG_ALLOC(GfMem_Initial));
	Battle = mm::New<GfArenaBattle>(MM_TAG_ALLOC(GfMem_Initial));
	Reward = mm::New<GfArenaReward>(MM_TAG_ALLOC(GfMem_Initial));
	Jingle = mm::New<GfArenaJingle>(MM_TAG_ALLOC(GfMem_Initial));

	StateMachine.BeginSetup(this, GfArenaStateType_COUNT);
	StateMachine.AddState<StateWait>(GfArenaStateType_Wait);
	StateMachine.AddState<StateSetup>(GfArenaStateType_Setup);
	StateMachine.AddState<StateLeave>(GfArenaStateType_Leave);
	StateMachine.AddState<StateField>(GfArenaStateType_Field);
	StateMachine.AddState<StateBattleStart>(GfArenaStateType_BattleStart);
	StateMachine.AddState<StateBattleExec>(GfArenaStateType_BattleExec);
	StateMachine.AddState<StateBattleResult>(GfArenaStateType_BattleResult);
	StateMachine.AddState<StateBattleReturn>(GfArenaStateType_BattleReturn);
	StateMachine.AddState<StateEvent>(GfArenaStateType_Event);
	StateMachine.AddState<StateDestroy>(GfArenaStateType_Destroy);
	StateMachine.EndSetup();
	StateMachine.SetState(GfArenaStateType_Wait);

	MicroGroup = ml::MicroThread::CreateGroup();
	MicroThread = ml::MicroThread::CreateThread(MicroGroup, ml::MicroThreadCallback(GfGameArena::UpdateMicroThreadEntry), "Game arena");

	GfArenaUtil::SetupBattleChallengeList(ChallengeIds);

	SetActive(false);
}

GfGameArena::~GfGameArena()
{
	DestroyMapSound();

	mm::SafeDelete(GfMem_Initial, Jingle);
	mm::SafeDelete(GfMem_Initial, Reward);
	mm::SafeDelete(GfMem_Initial, Battle);
	mm::SafeDelete(GfMem_Initial, Party);
}

void GfGameArena::StateWait::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	GfEventManager::AddListener(this);

	bStart = false;

	This->Party->RemoveFieldBlade();

	SetActive(false);
	DestroyMapSound();
}

void GfGameArena::StateWait::OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState)
{
	GfEventManager::RemoveListener(this);
}

void GfGameArena::StateWait::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (IsLeave())
	{
		SwitchState(GfArenaStateType_Destroy);

		return;
	}

	if (IsActive() and bStart)
	{
		SwitchState(GfArenaStateType_Setup);
	}
}

void GfGameArena::StateWait::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpFadeIn)
	{
		if (IsActive())
		{
			bStart = true;
		}
	}
	else if (InType == GfEventType_MapJumpStart)
	{
		if (not IsActive() and GfDataMap::GetMapId(InParams.MapJumpId) == GfMapId_LandOfChallenge)
		{
			SetActive(true);
		}
	}
}

void GfGameArena::StateSetup::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	CreateMapSound();
}

void GfGameArena::StateSetup::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	SwitchState(GfArenaStateType_Field);
}

void GfGameArena::StateLeave::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	This->Party->RemoveFieldBlade();

	DestroyMapSound();
}

void GfGameArena::StateLeave::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	SwitchState(GfArenaStateType_Destroy);
}

void GfGameArena::StateField::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	GfEventManager::AddListener(this);

	This->Party->AddFieldBlade();

	GfArenaUtil::ApplyChallengeStatus(This->ChallengeIds);
}

void GfGameArena::StateField::OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState)
{
	GfEventManager::RemoveListener(this);
}

void GfGameArena::StateField::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (IsLeave())
	{
		if (GfGameManager::IsMapJump())
		{
			SwitchState(GfArenaStateType_Wait);

			return;
		}

		if (GfPlayFactory::CreateArenaLeaveMapJump())
		{
			SwitchState(GfArenaStateType_Leave);
		}
	}
}

void GfGameArena::StateField::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpStart)
	{
		if (IsActive() and GfDataMap::GetMapId(InParams.MapJumpId) != GfMapId_LandOfChallenge)
		{
			LeaveEnd();
		}
	}
}

void GfGameArena::StateBattleStart::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (This->Party->SetupParty(This->Battle->GetStartInfo()))
	{
		GfMenuManager::OpenBattleChallengeUI();

		This->Battle->MapJumpStart();

		SwitchState(GfArenaStateType_BattleExec);
	}
	else
	{
		SwitchState(GfArenaStateType_Field);
	}
}

void GfGameArena::StateBattleExec::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	btl::BattleChallengeManager::Start();
}

void GfGameArena::StateBattleExec::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	This->Battle->ExecBattleSequence();

	SwitchState(GfArenaStateType_BattleReturn);
}

void GfGameArena::StateBattleResult::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	This->Reward->SetupTreasureBox();

	UpdateFunc = &StateBattleResult::SeqStart;

	CallContext <<= GfMenuCallContext::Create(MM_TAG_CALL());
}

void GfGameArena::StateBattleResult::OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState)
{
	mm::SafeRelease(CallContext);
}

void GfGameArena::StateBattleResult::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	UpdateFunc.TryInvoke(this, InArena, InUpdateInfo);
}

void GfGameArena::StateBattleResult::SeqStart(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (This->Battle->IsWin() or This->Reward->GetTreasureBoxCount(*This->Battle) != 0)
	{
		UpdateFunc = &StateBattleResult::SeqCamera;
	}
	else
	{
		UpdateFunc = &StateBattleResult::SeqFadeWait;
	}
}

void GfGameArena::StateBattleResult::SeqCamera(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	mm::Mat44 CameraMatrix;

	if (This->Reward->GetCameraMatrix(CameraMatrix))
	{
		mm::Vec3 OriginForward = mm::Mat44::GetForward(CameraMatrix);

		This->Reward->CreateCamera(mm::Mat44::GetTranslation(CameraMatrix), mm::Math::ATan2(OriginForward.X, OriginForward.Z));
		This->Reward->PlayCamera();

		Timer = 0.5f;
		UpdateFunc = &StateBattleResult::SeqCameraWait;
	}
	else
	{
		UpdateFunc = &StateBattleResult::SeqFadeWait;
	}
}

void GfGameArena::StateBattleResult::SeqCameraWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	Timer -= InUpdateInfo.ElapsedRealTime;

	if (Timer < 0.0f)
	{
		UpdateFunc = &StateBattleResult::SeqFadeWait;
	}
}

void GfGameArena::StateBattleResult::SeqFadeWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (GfGameManager::IsFading())
	{
		return;
	}

	if (not This->Battle->IsWin() and This->Reward->GetTreasureBoxCount(*This->Battle) == 0)
	{
		This->Reward->PlayReturnVoice(false);

		UpdateFunc = &StateBattleResult::SeqFinish;
	}
	else
	{
		This->Reward->PlayReturnVoice(This->Battle->IsWin());

		UpdateFunc = &StateBattleResult::SeqResult;
	}
}

void GfGameArena::StateBattleResult::SeqResult(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	CallContext->Reset();

	GfMenuObjSalvage::OpenRecord(CallContext);

	UpdateFunc = &StateBattleResult::SeqResultWait;
}

void GfGameArena::StateBattleResult::SeqResultWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (CallContext->IsTerm())
	{
		UpdateFunc = &StateBattleResult::SeqTreasureBox;
	}
}

void GfGameArena::StateBattleResult::SeqTreasureBox(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (This->Reward->GetTreasureBoxCount(*This->Battle) != 0)
	{
		This->Reward->CreateTreasureBox(*This->Battle);
	}
	else
	{
		This->Reward->CreateMoney(*This->Battle);
	}

	Timer = 0.5f;
	UpdateFunc = &StateBattleResult::SeqTreasureBoxWait;
}

void GfGameArena::StateBattleResult::SeqTreasureBoxWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	Timer -= InUpdateInfo.ElapsedGameTime;

	if (Timer < 0.0f)
	{
		UpdateFunc = &StateBattleResult::SeqUI;
	}
}

void GfGameArena::StateBattleResult::SeqUI(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	CallContext->Reset();

	GfMenuObjSalvage::OpenResult(CallContext, 0, true);

	This->Reward->PlayVoice(*This->Battle);

	UpdateFunc = &StateBattleResult::SeqUIWait;
}

void GfGameArena::StateBattleResult::SeqUIWait(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (CallContext->IsTerm())
	{
		This->Reward->DestroyCamera();

		Timer = 0.0f;
		UpdateFunc = &StateBattleResult::SeqReturnCamera;
	}
}

void GfGameArena::StateBattleResult::SeqReturnCamera(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	Timer += InUpdateInfo.ElapsedGameTime;

	if (Timer > 1.0f)
	{
		This->Reward->DropClearReward(*This->Battle);

		UpdateFunc = &StateBattleResult::SeqFinish;
	}
}

void GfGameArena::StateBattleResult::SeqFinish(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	This->Reward->DestroyCamera();

	UpdateFunc = nullptr;

	SwitchState(GfArenaStateType_Field);
}

void GfGameArena::StateBattleReturn::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	GfEventManager::AddListener(this);
}

void GfGameArena::StateBattleReturn::OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState)
{
	GfEventManager::RemoveListener(this);

	btl::BattleChallengeManager::End();
}

void GfGameArena::StateBattleReturn::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	GfSmallComAchievement::CreateEtherCube(GetMenuInfo().EtherCube);

	This->Battle->MapJumpReturn();

	GfMenuManager::CloseBattleChallengeUI();

	if (This->Battle->IsGiveUp())
	{
		SwitchState(GfArenaStateType_Field);
	}
	else
	{
		SwitchState(GfArenaStateType_BattleResult);
	}
}

void GfGameArena::StateBattleReturn::IGfEvent_MapJump(GfEventType InType, const GfMapJumpEventParams& InParams)
{
	if (InType == GfEventType_MapJumpBeforeCreate)
	{
		GetBattle().MapJumpReturnCleanup();
	}
}

void GfGameArena::StateEvent::OnEnter(GfGameArena* InArena, GfArenaStateBase* InPrevState)
{
	bDone = false;

	GfEventManager::AddListener(this);

	uint32 EventId = GfArenaUtil::GetPlayEventId(This->Battle->GetStartInfo().ChallengeId);

	mm::Vec3 ZonePosition;

	if (uint32 MapId = GfDataEvent::GetEventZone(ZonePosition, EventId))
	{
		GfMapJumpParams MapJumpParams;

		MapJumpParams.MapId = MapId;
		MapJumpParams.PartyPositionInfo.Members[0].Position = ZonePosition;
		MapJumpParams.PartyPositionInfo.Members[0].bValid = true;
		MapJumpParams.bNoOutroFade = true;

		GfPlayFactory::CreateMapJump(MapJumpParams);
	}

	GfPlayFactory::CreateOneEvent(EventId);
}

void GfGameArena::StateEvent::OnLeave(GfGameArena* InArena, GfArenaStateBase* InNextState)
{
	GfEventManager::RemoveListener(this);
}

void GfGameArena::StateEvent::OnUpdate(GfGameArena* InArena, const fw::UpdateInfo& InUpdateInfo)
{
	if (bDone)
	{
		SwitchState(GfArenaStateType_BattleStart);
	}
}

void GfGameArena::StateEvent::IGfEvent_PlayEvent(GfEventType InType, uint32 InEventId)
{
	switch (InType)
	{
		case GfEventType_EventSequenceStart:
		case GfEventType_EventStartFrame:
			bDone = false;
			break;
		case GfEventType_EventSequenceEnd:
			bDone = true;
			break;
	}
}
