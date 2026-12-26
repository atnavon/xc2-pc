#include "GfGameSalvage.h"

#include "GfBdat_CHR_EnArrange.h"
#include "GfBdat_FLD_FieldSkillRandom.h"
#include "GfBdat_FLD_SalvageConfig.h"
#include "GfBdat_FLD_SalvageItemSet.h"
#include "GfComAsm.h"
#include "GfComBehaviorSalvage.h"
#include "GfComModel.h"
#include "GfDataFlags.h"
#include "GfDataObjAcc.h"
#include "GfDataSalvage.h"
#include "GfDataUtil.h"
#include "GfEventManager.h"
#include "GfEventModelSalvage.h"
#include "GfFieldSound.h"
#include "GfFieldTime.h"
#include "GfGameEvent.h"
#include "GfGameManager.h"
#include "GfGameParty.h"
#include "GfGameSpeed.h"
#include "GfGameState.h"
#include "GfGameUtil.h"
#include "GfGameVoice.h"
#include "GfGimmickCamera.h"
#include "GfItemUtil.h"
#include "GfManager.h"
#include "GfMenuCallContext.h"
#include "GfMenuFieldSkill.h"
#include "GfMenuObjButtonChallenge.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjCylinderSelect.h"
#include "GfMenuObjSalvage.h"
#include "GfObj.h"
#include "GfObjAcc.h"
#include "GfObjCommon.h"
#include "GfObjManager.h"
#include "GfObjSetup.h"
#include "GfObjUtil.h"
#include "GfPlayerCamera.h"
#include "GfSmallComAchievement.h"
#include "GfSmallComFade.h"
#include "GfSmallComQuestGimmick.h"
#include "GfVoiceUtil.h"

#include "bdat/Sheet.h"

#include "fw/ModelObj.h"
#include "fw/PadManager.h"
#include "fw/SoundCommon.h"
#include "fw/SoundManager.h"

#include "gmk/Common.h"
#include "gmk/Form.h"
#include "gmk/Manager.h"
#include "gmk/ObjFormPc.h"
#include "gmk/ObjSalvage.h"
#include "gmk/ObjSalvageLocator.h"
#include "gmk/Util.h"

#include "ml/SceneAccModel.h"

static constexpr const char* CameraNames[] =
{
	nullptr,
	"salvage_dive_start",
	"salvage_dive_success",
	"salvage_dive_great_success",
	"salvage_dive_failure",
	"salvage_climb00",
	"salvage_climb01",
	"salvage_climb02",
	"salvage_climb03",
	"salvage_climb04",
	"salvage_climb05",
};

static constexpr const char* AnimationNames[] =
{
	"S_idle",
	"C_salvage",
	"C_success",
	"C_greatsuccess",
	"C_failure",
	"C_result_00",
	"C_result_01",
	"C_result_02",
	"C_result_03",
	"C_result_04",
	"C_result_05",
};

void GfGameSalvage::Update(const fw::UpdateInfo& InUpdateInfo)
{
	This->StateMachine.Update(InUpdateInfo);
}

void GfGameSalvage::StartSalvage(GfObjHandle InObjHandle)
{
	This->SalvageObjHandle = InObjHandle;

	if (GfGameState::GetState() == GfGameStateType_Salvage and not GfGameManager::IsBattle() and IsStateWait())
	{
		This->StateMachine.SetState(GfSalvageStateType_TreasureBoxCheck);
	}
}

void GfGameSalvage::CancelSalvage()
{
}

bool GfGameSalvage::IsStateWait()
{
	return This->StateMachine.GetState() == GfSalvageStateType_Wait;
}

GfGameSalvage::GfGameSalvage()
	: StateMachine(GfMem_Program)
{
	StateMachine.BeginSetup(this, GfSalvageStateType_COUNT);
	StateMachine.AddState<StateWait>(GfSalvageStateType_Wait);
	StateMachine.AddState<StateTreasureBoxCheck>(GfSalvageStateType_TreasureBoxCheck);
	StateMachine.AddState<StateErrorMessage>(GfSalvageStateType_ErrorMessage);
	StateMachine.AddState<StateItemSelect>(GfSalvageStateType_ItemSelect);
	StateMachine.AddState<StateSetupFadeOut>(GfSalvageStateType_SetupFadeOut);
	StateMachine.AddState<StateLoad>(GfSalvageStateType_Load);
	StateMachine.AddState<StateSetupFadeIn>(GfSalvageStateType_SetupFadeIn);
	StateMachine.AddState<StateSkillCheck>(GfSalvageStateType_SkillCheck);
	StateMachine.AddState<StateVoiceStart>(GfSalvageStateType_VoiceStart);
	StateMachine.AddState<StateDiveStart>(GfSalvageStateType_DiveStart);
	StateMachine.AddState<StateDiveWait>(GfSalvageStateType_DiveWait);
	StateMachine.AddState<StateDiveEnd>(GfSalvageStateType_DiveEnd);
	StateMachine.AddState<StateDiveFadeOut>(GfSalvageStateType_DiveFadeOut);
	StateMachine.AddState<StateDiveFadeWait>(GfSalvageStateType_DiveFadeWait);
	StateMachine.AddState<StateDiveFadeIn>(GfSalvageStateType_DiveFadeIn);
	StateMachine.AddState<StateDiveClimbStart>(GfSalvageStateType_ClimbStart);
	StateMachine.AddState<StateResult>(GfSalvageStateType_Result);
	StateMachine.AddState<StateResultUI>(GfSalvageStateType_ResultUI);
	StateMachine.AddState<StatePartyFormationDelay>(GfSalvageStateType_PartyFormationDelay);
	StateMachine.AddState<StateCamWait>(GfSalvageStateType_CamWait);
	StateMachine.AddState<StateFinish>(GfSalvageStateType_Finish);
	StateMachine.EndSetup();
	StateMachine.SetState(GfSalvageStateType_Wait);

	GfObjManager::AddListener(this, GfObjEventType_CreateEnd);
}

GfGameSalvage::~GfGameSalvage()
{
	GfObjManager::RemoveListener(this);

	StateMachine.Cleanup();
}

void GfGameSalvage::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (InType == GfObjEventType_CreateEnd)
	{
		if (GfObjSetup* ObjSetup = GfObjUtil::GetSetup(InObjHandle))
		{
			if (GfObjUseIsSalvage(ObjSetup->Use))
			{
				if (GfComModel* ModelComponent = GfObjUtil::GetObj(InObjHandle)->GetModelComponent())
				{
					GfObjAcc GameObjAcc(InObjHandle);

					GameObjAcc.SetGpuClip(false);

					if (fw::ModelObj* ModelObj = ModelComponent->GetModelObj())
					{
						ml::SceneAccModel ModelAcc(ModelObj->GetSceneObj());

						ModelAcc.SetForceMidResTextures(true);
					}
				}
			}
		}
	}
}

void GfGameSalvage::CreateModel()
{
	if (not DriverModel)
	{
		DriverModel = GfGameEvent::CreateSalvage();
	}
}

void GfGameSalvage::DestroyModel()
{
	mm::SafeRelease(DriverModel);
}

void GfGameSalvage::SetModelTransform(const mm::Vec3& InPosition, float InRotation)
{
	if (DriverModel)
	{
		DriverModel->SetTransform(InPosition, InRotation);
	}
}

void GfGameSalvage::CreateCameraDiveStart(const mm::Vec3& InPosition, float InRotation)
{
	CameraDiveStart <<= GfGimmickCamera::Create(CameraNames[GfSalvageAnimationType_DiveStart], InPosition, InRotation);

	CameraDiveStart->SetAutoPlay(false);
	CameraDiveStart->Push(0);
}

void GfGameSalvage::CreateCameraDive(GfSalvageAnimationType InType, const mm::Vec3& InPosition, float InRotation)
{
	CameraDive <<= GfGimmickCamera::Create(CameraNames[InType], InPosition, InRotation);

	CameraDive->SetAutoPlay(false);
	CameraDive->Push(0);
}

void GfGameSalvage::CreateCameraClimb(GfSalvageAnimationType InType, const mm::Vec3& InPosition, float InRotation)
{
	CameraClimb <<= GfGimmickCamera::Create(CameraNames[InType], InPosition, InRotation);

	CameraClimb->SetAutoPlay(false);
	CameraClimb->Push(0);
}

void GfGameSalvage::CreateCameraCut(const mm::Vec3& InPosition, float InRotation)
{
	CameraCut <<= GfGimmickCamera::Create("salvage_cut01", InPosition, InRotation);

	CameraCut->SetAutoPlay(false);
}

void GfGameSalvage::DestroyCameraDiveStart()
{
	if (CameraDiveStart and CameraDiveStart->IsEnabled())
	{
		CameraDiveStart->Pop(0);
	}

	mm::SafeRelease(CameraDiveStart);
}

void GfGameSalvage::DestroyCameraDive()
{
	if (CameraDive and CameraDive->IsEnabled())
	{
		CameraDive->Pop(0);
	}

	mm::SafeRelease(CameraDive);
}

void GfGameSalvage::DestroyCameraClimb()
{
	if (CameraClimb and CameraClimb->IsEnabled())
	{
		CameraClimb->Pop(0);
	}

	mm::SafeRelease(CameraClimb);
}

void GfGameSalvage::DestroyCameraCut()
{
	if (CameraCut and CameraCut->IsEnabled())
	{
		CameraCut->Pop(0, 1.0f);
	}

	mm::SafeRelease(CameraCut);
}

void GfGameSalvage::PlayCameraDiveStart()
{
	if (CameraDiveStart and CameraDiveStart->IsEnabled())
	{
		CameraDiveStart->Play();
	}
}

void GfGameSalvage::PlayCameraDive()
{
	if (CameraDive and CameraDive->IsEnabled())
	{
		CameraDive->Play();
	}
}

void GfGameSalvage::PlayCameraClimb()
{
	if (CameraClimb and CameraClimb->IsEnabled())
	{
		CameraClimb->Play();
	}
}

void GfGameSalvage::PlayCameraCut()
{
	if (CameraCut and not CameraCut->IsEnabled())
	{
		CameraCut->Push(0);
		CameraCut->Play();
	}
}

void GfGameSalvage::PlayAnimation(GfSalvageAnimationType InType)
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		const char* AnimationName = AnimationNames[InType];

		if (AnimationName[0] == 'S')
		{
			AsmComponent->SetState(AnimationName);
		}
		else
		{
			AsmComponent->ExecCommand(AnimationName);
		}
	}
}

void GfGameSalvage::PlayClimbReady()
{
	if (GetDriverObjHandle())
	{
		PlayAnimation(ClimbAnimationType);

		GfGameSpeed::SetSalvageCharacterSpeed(0.01f);
	}
}

void GfGameSalvage::PlayClimb()
{
	if (GfObjHandle DriverObjHandle = GetDriverObjHandle())
	{
		GfGameSpeed::SetSalvageCharacterSpeed(1.0f);
		GfVoiceUtil::PlaySalvageVoice(DriverObjHandle, 12 + ClimbVoiceIndex);

		PlaySe(GfGameSalvageSeId_Climb0 + (ClimbAnimationType - GfSalvageAnimationType_Climb0));
	}
}

void GfGameSalvage::PlayVoice(GfSalvageVoiceType InType)
{
	if (GfObjHandle DriverObjHandle = GetDriverObjHandle())
	{
		uint32 VoiceIndex = 0;

		switch (InType)
		{
			case GfSalvageVoiceType_Start:
				VoiceIndex = mm::ThreadRand::Int(0, 1);
				break;
			case GfSalvageVoiceType_StartSkill:
				VoiceIndex = mm::ThreadRand::Int(2, 3);
				break;
			case GfSalvageVoiceType_ButtonChallengeSuccess1:
				VoiceIndex = mm::ThreadRand::Int(4, 5);
				break;
			case GfSalvageVoiceType_ButtonChallengeSuccess2:
				VoiceIndex = mm::ThreadRand::Int(6, 7);
				break;
			case GfSalvageVoiceType_DiveSuccess:
				VoiceIndex = 8;
				break;
			case GfSalvageVoiceType_DiveGreatSuccess:
				VoiceIndex = 9;
				break;
			case GfSalvageVoiceType_DiveFailure:
				VoiceIndex = mm::ThreadRand::Int(10, 11);
				break;
		}

		VoiceHandle = GfVoiceUtil::PlaySalvageVoice(DriverObjHandle, VoiceIndex);
	}
}

void GfGameSalvage::PlaySe(GfGameSalvageSeId InId)
{
	fw::SoundManager::Get().PlaySe(InId, GfFieldSound::GetCommonPack(), 1.0f, fw::SoundCategory_None);
}

void GfGameSalvage::PlayDiveVibration()
{
	if (DiveVibration != fw::PadVibration_INVALID)
	{
		fw::PadManager::PlayVibration(DiveVibration);
	}
}

void GfGameSalvage::PlayWire(float InShootDuration, float InWaitDuration, float InPullDuration)
{
	if (DriverModel)
	{
		GfGameUtil::StartWireWithPull(DriverModel->GetObjHandle(), SalvageObjHandle, InShootDuration, InWaitDuration, InPullDuration);
	}
}

void GfGameSalvage::CalcClimb()
{
	static constexpr uint32 ClimbTypeTable[][3] =
	{
		{ 1, 5, 9 },
		{ 2, 6, 9 },
		{ 3, 7, 9 },
		{ 4, 8, 9 },
	};

	static constexpr int32 ClimbAnimIndexTable[][3] =
	{
		{ 0,  1,  2 },
		{ 0,  1,  2 },
		{ 2,  3,  4 },
		{ 3,  4, -1 },
		{ 0,  1,  2 },
		{ 0,  1,  2 },
		{ 2,  3,  4 },
		{ 3,  4, -1 },
		{ 5, -1, -1 },
	};

	static constexpr int32 ClimbVoiceIndexTable[][5] =
	{
		{  0,  1, 10, -1, -1 },
		{  3,  4, 10, -1, -1 },
		{  2,  3,  9, 10, -1 },
		{  4,  5,  9, -1, -1 },
		{  0,  1,  6, 10, -1 },
		{  3,  4,  6, 10, -1 },
		{  2,  3,  6,  9, 10 },
		{  4,  5,  6,  9, -1 },
		{  7,  8, -1, -1, -1 },
	};

	static constexpr int32 DiveVibrationTable[][4] =
	{
		{   4, -1, -1, -1 },
		{   4,  5, -1, -1 },
		{   4, 18, -1, -1 },
		{   4, 19, -1, -1 },
		{  20,  4, -1, -1 },
		{  20,  5, -1, -1 },
		{  20, 18, -1, -1 },
		{  20, 19, -1, -1 },
		{   6, 18, 19,  5 },
	};

	uint32 TreasureBoxRank = GetResultTreasureBoxRank();
	uint32 EnemyRank = GetResultEnemyRank();
	uint32 ClimbIndex = ClimbTypeTable[TreasureBoxRank][EnemyRank] - 1;
	uint32 ClimbAnimationCount = 0;

	for (uint32 i = 0; i < mm::CountOf(ClimbAnimIndexTable[ClimbIndex]); ++i)
	{
		if (ClimbAnimIndexTable[ClimbIndex][i] != -1)
		{
			ClimbAnimationCount++;
		}
		else
		{
			break;
		}
	}

	ClimbAnimationType = GfSalvageAnimationType_Climb0 + ClimbAnimIndexTable[ClimbIndex][mm::ThreadRand::IntExc(ClimbAnimationCount)];

	uint32 ClimbVoiceCount = 0;

	for (uint32 i = 0; i < mm::CountOf(ClimbVoiceIndexTable[ClimbIndex]); ++i)
	{
		if (ClimbVoiceIndexTable[ClimbIndex][i] != -1)
		{
			ClimbVoiceCount++;
		}
		else
		{
			break;
		}
	}

	ClimbVoiceIndex = ClimbVoiceIndexTable[ClimbIndex][mm::ThreadRand::IntExc(ClimbVoiceCount)];

	uint32 DiveVibrationCount = 0;

	for (uint32 i = 0; i < mm::CountOf(DiveVibrationTable[ClimbIndex]); ++i)
	{
		if (DiveVibrationTable[ClimbIndex][i] != -1)
		{
			DiveVibrationCount++;
		}
		else
		{
			break;
		}
	}

	DiveVibration = (fw::PadVibration)DiveVibrationTable[ClimbIndex][mm::ThreadRand::IntExc(DiveVibrationCount)];
}

void GfGameSalvage::ExecRaffle(const gmk::SalvageRaffleParams& InParams)
{
	mm::Vec3 SalvagePosition = GetGmkObj()->GetPosition();

	GetGmkObj()->CreateRaffle(InParams);

	gmk::Manager::Get().TraverseObj<gmk::ObjSalvage>([SalvagePosition](gmk::ObjSalvage* IterSalvageObj)
	{
		if (mm::Vec3::DistanceSqr(IterSalvageObj->GetPosition(), SalvagePosition) <= 1.0f)
		{
			IterSalvageObj->DisposeTreasures(true);
		}

		return false;
	});
}

void GfGameSalvage::ExecPop()
{
	GetGmkObj()->PopByRaffleResult();
}

void GfGameSalvage::AddSalvagerPoints(uint32 InCount)
{
	if (InCount)
	{
		GfDataFlags::Add(GfFlag8_Salvager_Point, InCount);
	}
}

void GfGameSalvage::ApplyPartyFormation()
{
	if (gmk::ObjFormPc* GmkFormPcObj = GetGmkObj()->GetFormPc(0))
	{
		gmk::Form GmkForm;

		if (GmkForm.Create(GmkFormPcObj, gmk::Type_FormNpc))
		{
			GmkForm.Apply(4.0f);
		}

		GmkForm.Dispose();
	}
}

void GfGameSalvage::SetPartyDisp(bool bInDisp)
{
	uint32 HierarchyMax = GfGameParty::GetHierarchyMax();

	for (uint32 i = 0; i < HierarchyMax; ++i)
	{
		GfObjAcc ObjAcc(GfGameParty::GetHandleByHierarchy(i + 1));

		ObjAcc.SetAlphaEvent(bInDisp ? 1.0f : 0.0f);
	}
}

void GfGameSalvage::SetPartyNpcMove(bool bInEnable)
{
	GfObjHandle ControlMoverObjHandle = GfGameManager::GetControlMover();

	for (uint32 i = 0; i < GF_PARTY_ACTIVE_MAX; ++i)
	{
		GfObjAcc DriverObjAcc(GfGameParty::GetHandleDriver(i));
		GfObjAcc BladeObjAcc(GfGameParty::GetHandleBlade(i));

		if (i != 0 or DriverObjAcc.GetId() != GfDriverId_Nia or BladeObjAcc.GetBladeId() != GfBladeId_Byakko)
		{
			if (DriverObjAcc.GetHandle() != ControlMoverObjHandle)
			{
				GfGameUtil::ChangeStopLayer(DriverObjAcc.GetHandle(), not bInEnable);
				GfGameUtil::ChangeStopLayer(BladeObjAcc.GetHandle(), not bInEnable);
			}
		}
	}

	GfGameSpeed::SetLayerSpeed(GfObjLayer_Stop1, bInEnable ? 1.0f : 0.0f);
}

bool GfGameSalvage::GetEventOriginPosRot(mm::Vec3& OutPos, float& OutRot) const
{
	if (gmk::ObjSalvageLocator* Locator = GetGmkObj()->GetOriginLocator())
	{
		mm::Mat44 Matrix = Locator->GetMatrix(true);

		OutPos = mm::Mat44::GetTranslation(Matrix);
		OutRot = mm::Math::ATan2(Matrix.F.X, Matrix.F.Z);

		return true;
	}

	return false;
}

bool GfGameSalvage::GetEventTreasureBoxPosRot(mm::Vec3& OutPos, float& OutRot) const
{
	if (gmk::ObjSalvageLocator* Locator = GetGmkObj()->GetTreasureLocator(0))
	{
		mm::Mat44 Matrix = Locator->GetMatrix(true);

		OutPos = mm::Mat44::GetTranslation(Matrix);
		OutRot = mm::Math::ATan2(Matrix.F.X, Matrix.F.Z);

		return true;
	}

	return false;
}

uint32 GfGameSalvage::GetButtonChallengeId(uint32 InIndex) const
{
	static constexpr const char* PropertyNames[] =
	{
		"BtnChallenge0",
		"BtnChallenge1",
		"BtnChallenge2",
	};

	return gmk::Util::GetBoundGameObj(SalvageObjHandle)->GetSheet()->GetUInt16Check(PropertyNames[InIndex], gmk::Util::GetBoundGameObj(SalvageObjHandle)->GetId());
}

uint32 GfGameSalvage::GetResultTreasureBoxCount() const
{
	const gmk::SalvageRaffleResult& RaffleResult = GetGmkObj()->GetRaffleResult();

	return mm::Bit::Popcnt(RaffleResult.TreasureBitmap);
}

uint32 GfGameSalvage::GetResultTreasureBoxRank() const
{
	const gmk::SalvageRaffleResult& RaffleResult = GetGmkObj()->GetRaffleResult();
	uint32 BestResourceId = 0;

	for (uint32 i = 0; i < mm::CountOf(RaffleResult.TreasureInfos); ++i)
	{
		if (uint32 ItemSetId = RaffleResult.TreasureInfos[i].ItemSetId)
		{
			BestResourceId = mm::Math::Max(BestResourceId, FLD_SalvageItemSet_RSC_ID(ItemSetId));
		}
	}

	switch (BestResourceId)
	{
		case 4:
			return 1;
		case 5:
			return 2;
		case 6:
			return 3;
	}

	return 0;
}

uint32 GfGameSalvage::GetResultEnemyRank() const
{
	const gmk::SalvageRaffleResult& RaffleResult = GetGmkObj()->GetRaffleResult();

	if (GfObjHandle LeaderObjHandle = GfGameManager::GetPartyLeader())
	{
		GfDataObjAcc LeaderDataAcc(LeaderObjHandle);
		uint32 LeaderLevel = LeaderDataAcc.GetLevel();

		for (uint32 i = 0; i < mm::CountOf(RaffleResult.EnemyInfos); ++i)
		{
			if (uint32 ArrangeId = RaffleResult.EnemyInfos[i].ArrangeId)
			{
				uint32 EnemyLevel = CHR_EnArrange_Lv(ArrangeId) + RaffleResult.EnemyInfos[i].Level;

				if (EnemyLevel >= LeaderLevel + 5)
				{
					return 2;
				}
			}
		}
	}

	if (RaffleResult.EnemyBitmap != 0)
	{
		return 1;
	}

	return 0;
}

GfObjHandle GfGameSalvage::GetDriverObjHandle() const
{
	if (DriverModel)
	{
		return DriverModel->GetObjHandle();
	}

	return GfObjHandle();
}

gmk::ObjSalvage* GfGameSalvage::GetGmkObj() const
{
	return gmk::Util::GetBoundGameObj(SalvageObjHandle)->As<gmk::ObjSalvage>();
}

GfComAsm* GfGameSalvage::GetAsmComponent() const
{
	if (GfObj* Obj = GfObjUtil::GetObj(GetDriverObjHandle()))
	{
		return Obj->GetAsmComponent();
	}

	return nullptr;
}

GfComBehaviorSalvage* GfGameSalvage::GetBehaviorComponent() const
{
	if (GfObj* Obj = GfObjUtil::GetObj(GetDriverObjHandle()))
	{
		return Obj->GetBehaviorSalvageComponent();
	}

	return nullptr;
}

bool GfGameSalvage::IsValidModel() const
{
	return DriverModel and DriverModel->IsValid();
}

bool GfGameSalvage::IsTreasureBoxExist() const
{
	mm::Vec3 SalvagePosition = GetGmkObj()->GetPosition();

	return gmk::Manager::Get().TraverseObj<gmk::ObjSalvage>([SalvagePosition](gmk::ObjSalvage* IterSalvageObj)
	{
		if (mm::Vec3::DistanceSqr(IterSalvageObj->GetPosition(), SalvagePosition) <= 1.0f)
		{
			if (IterSalvageObj->IsTreasureExist())
			{
				return true;
			}
		}

		return false;
	});
}

bool GfGameSalvage::IsCameraDive() const
{
	if (CameraDive and CameraDive->IsEnabled())
	{
		return CameraDive->IsLoaded();
	}

	return true;
}

bool GfGameSalvage::IsCameraClimbEnd() const
{
	if (CameraClimb and CameraClimb->IsEnabled())
	{
		return CameraClimb->IsPlayEnd();
	}

	return true;
}

bool GfGameSalvage::IsCameraCutEnd() const
{
	if (CameraCut and CameraCut->IsEnabled())
	{
		return CameraCut->IsPlayEnd();
	}

	return true;
}

bool GfGameSalvage::IsAnimationEnd() const
{
	if (GfComAsm* AsmComponent = GetAsmComponent())
	{
		return AsmComponent->IsEnd();
	}

	return true;
}

bool GfGameSalvage::IsVoiceEnd() const
{
	return not VoiceHandle or GfGameVoice::GetResult(VoiceHandle) != GfGameVoiceResult_Play;
}

bool GfGameSalvage::IsChaseKikuInSuperbia() const
{
	return GfGameManager::GetMapId() == GfMapId_Superbia and mm::Math::IsWithin(GfDataUtil::GetScenario(), GF_SCENARIO(4, 29), GF_SCENARIO(4, 41));
}

void GfGameSalvage::StateTreasureBoxCheck::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (InContext->IsTreasureBoxExist())
	{
		SwitchState(GfSalvageStateType_ErrorMessage);
	}
	else
	{
		SwitchState(GfSalvageStateType_ItemSelect);
	}
}

void GfGameSalvage::StateErrorMessage::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	CallContext = GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObjCommonText::Open(CallContext, GfMenuCommonWindowId_CannotSalvageTreasureOpen, false);
}

void GfGameSalvage::StateErrorMessage::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	mm::SafeRelease(CallContext);
}

void GfGameSalvage::StateErrorMessage::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (CallContext->IsTerm())
	{
		SwitchState(GfSalvageStateType_Wait);
	}
}

void GfGameSalvage::StateItemSelect::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	CallContext = GfMenuCallContext::Create(MM_TAG_CALL());

	GfMenuObjCylinderSelect::Open(CallContext, InContext->GetGmkObj()->GetSheet()->GetUInt16Check("SpecialItem", InContext->GetGmkObj()->GetId()));

	gmk::Util::SetDisp(gmk::Type_Salvage, false);
	GfEventManager::CallSalvageStateChange(GfSalvageStateType_ItemSelect);
}

void GfGameSalvage::StateItemSelect::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	mm::SafeRelease(CallContext);
}

void GfGameSalvage::StateItemSelect::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (CallContext->IsTerm())
	{
		GfMenuCallContextResult CallResult;

		if (CallContext->PopResult(CallResult))
		{
			if (CallResult.Value2)
			{
				SwitchState(GfSalvageStateType_Finish);
			}
			else
			{
				InContext->SalvageItemId = CallResult.Value1;

				GfItemUtil::DecItemBox(CallResult.Value1, 1);

				SwitchState(GetType() + 1);
			}
		}
	}
}

void GfGameSalvage::StateSetupFadeOut::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();

	GfSmallComFade::Create(0, 10, mm::Col4::Black);
	GfEventManager::CallSalvageStateChange(GfSalvageStateType_SetupFadeOut);
}

void GfGameSalvage::StateSetupFadeOut::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	InContext->ApplyPartyFormation();
	InContext->SetPartyDisp(false);
}

void GfGameSalvage::StateSetupFadeOut::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (mm::Time::GetElapsedSec(StartClock) >= 0.4f)
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateLoad::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	InContext->CreateModel();
}

void GfGameSalvage::StateLoad::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	mm::Vec3 OriginPos;
	float OriginRot;

	if (InContext->GetEventOriginPosRot(OriginPos, OriginRot) and InContext->IsValidModel())
	{
		InContext->SetModelTransform(OriginPos, OriginRot);
		InContext->CreateCameraDiveStart(OriginPos, OriginRot);
	}

	GfGameParty::RefreshPartyMemberPosition();
}

void GfGameSalvage::StateLoad::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (InContext->IsValidModel())
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateSetupFadeIn::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();

	InContext->SetPartyNpcMove(false);

	GfSmallComFade::Create(0, 10, mm::Col4::Transparent);
	GfEventManager::CallSalvageStateChange(GfSalvageStateType_SetupFadeIn);
}

void GfGameSalvage::StateSetupFadeIn::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (mm::Time::GetElapsedSec(StartClock) >= 0.9f)
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateSkillCheck::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	InContext->ButtonChallengeScore = 0;
	InContext->SkillLevel = 0;

	uint8 LevelChances[FLD_FieldSkillRandom_LevelChance_COUNT];

	for (uint32 i = 0; i < FLD_FieldSkillRandom_LevelChance_COUNT; ++i)
	{
		LevelChances[i] = FLD_FieldSkillRandom_LevelChance(GfFieldSkillRandomId_Salvage, i);
	}

	GfBladeIdList BladeIds;

	if (GfDataSalvage::GetSalvageSkillBlades(BladeIds))
	{
		GfMenuFieldSkillParams FieldSkillParams;

		for (uint32 BladeId : BladeIds)
		{
			uint8 Level = GfDataSalvage::GetSalvageSkillLevel(BladeId);
			uint8 LevelChance = LevelChances[mm::Math::Min(Level, FLD_FieldSkillRandom_LevelChance_COUNT) - 1];

			if (LevelChance > mm::ThreadRand::IntExc(100))
			{
				InContext->SkillLevel += Level;

				if (not FieldSkillParams.BladeSkills.IsFull())
				{
					GfMenuFieldSkillBladeSkillInfo& BladeSkillInfo = FieldSkillParams.BladeSkills.Add();

					BladeSkillInfo.BladeId = BladeId;
					BladeSkillInfo.FieldSkillId = GfFieldSkillId_Salvage;
					BladeSkillInfo.FieldSkillLevel = Level;
				}
			}
		}

		if (not FieldSkillParams.BladeSkills.IsEmpty())
		{
			GfMenuFieldSkill::Start(FieldSkillParams);
		}
	}
}

void GfGameSalvage::StateSkillCheck::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (not GfMenuFieldSkill::IsRunning())
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateVoiceStart::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	if (InContext->SkillLevel)
	{
		InContext->PlayVoice(GfSalvageVoiceType_StartSkill);
	}
	else
	{
		InContext->PlayVoice(GfSalvageVoiceType_Start);
	}
}

void GfGameSalvage::StateVoiceStart::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (InContext->IsVoiceEnd())
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveStart::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	InContext->PlayAnimation(GfSalvageAnimationType_DiveStart);
	InContext->PlayCameraDiveStart();

	ButtonChallengeStep = 0;
	ButtonChallengeId = 0;
	ButtonChallengePerfectCount = 0;

	for (uint32 i = 0; i < BUTTON_CHALLENGE_COUNT; ++i)
	{
		ButtonChallengeCallContexts[i] = nullptr;
		ButtonChallengeIds[i] = InContext->GetButtonChallengeId(i);
	}

	if (GfComBehaviorSalvage* BehaviorComponent = InContext->GetBehaviorComponent())
	{
		BehaviorComponent->SetActionCallback(GfSalvageActionCallback(this, &StateDiveStart::OnActionCallback));
	}
}

void GfGameSalvage::StateDiveStart::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	if (GfComBehaviorSalvage* BehaviorComponent = InContext->GetBehaviorComponent())
	{
		BehaviorComponent->SetActionCallback(nullptr);
	}

	for (uint32 i = 0; i < BUTTON_CHALLENGE_COUNT; ++i)
	{
		mm::SafeRelease(ButtonChallengeCallContexts[i]);
	}
}

void GfGameSalvage::StateDiveStart::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (ButtonChallengeStep)
	{
		if (GfMenuCallContext* CallContext = ButtonChallengeCallContexts[ButtonChallengeStep - 1])
		{
			GfMenuCallContextResult CallResult;

			if (CallContext->PopResult(CallResult) and CallResult.Value1 == GfButtonChallengeCallResultType_Points)
			{
				if (CallResult.Value2 >= 100)
				{
					ButtonChallengePerfectCount++;

					InContext->ButtonChallengeScore += FLD_SalvageConfig_Value(GfGameSalvageConfigId_ScoreExcellent);
				}
				else if (CallResult.Value2 >= 50)
				{
					InContext->ButtonChallengeScore += FLD_SalvageConfig_Value(GfGameSalvageConfigId_ScoreGood);
				}
				else
				{
					if (ButtonChallengeStep >= BUTTON_CHALLENGE_COUNT)
					{
						InContext->ButtonChallengeScore = 0;
					}
				}

				if (CallResult.Value2 >= 1)
				{
					switch (ButtonChallengeStep)
					{
						case 1:
							fw::PadManager::PlayVibration(fw::PadVibration_DAMPED_1);
							break;
						case 2:
							fw::PadManager::PlayVibration(fw::PadVibration_SIMPLE_1);
							break;
						case 3:
							fw::PadManager::PlayVibration(fw::PadVibration_AUDIO_BAM_1);
							break;
					}

					if (CallResult.Value2 >= 50)
					{
						switch (ButtonChallengeStep)
						{
							case 1:
								InContext->PlayVoice(GfSalvageVoiceType_ButtonChallengeSuccess1);
								break;
							case 2:
								InContext->PlayVoice(GfSalvageVoiceType_ButtonChallengeSuccess2);
								break;
						}
					}
				}

				GfGameSpeed::SetSalvageSpeed(1.0f);
			}
		}
	}

	if (InContext->IsAnimationEnd())
	{
		GfSalvageAnimationType AnimationType;
		GfSalvageVoiceType VoiceType;
		GfGameSalvageSeId SeId;
		fw::PadVibration Vibration;

		if (ButtonChallengePerfectCount == BUTTON_CHALLENGE_COUNT)
		{
			AnimationType = GfSalvageAnimationType_DiveGreatSuccess;
			VoiceType = GfSalvageVoiceType_DiveGreatSuccess;
			SeId = GfGameSalvageSeId_DiveGreatSuccess;
			Vibration = fw::PadVibration_AUDIO_BOOM_2;
		}
		else if (InContext->ButtonChallengeScore > 0)
		{
			AnimationType = GfSalvageAnimationType_DiveSuccess;
			VoiceType = GfSalvageVoiceType_DiveSuccess;
			SeId = GfGameSalvageSeId_DiveSuccess;
			Vibration = fw::PadVibration_AUDIO_BOOM_2;
		}
		else
		{
			AnimationType = GfSalvageAnimationType_DiveFailure;
			VoiceType = GfSalvageVoiceType_DiveFailure;
			SeId = GfGameSalvageSeId_DiveFailure;
			Vibration = fw::PadVibration_AUDIO_BUBOOM;
		}

		InContext->PlayAnimation(AnimationType);
		InContext->PlayVoice(VoiceType);
		InContext->PlaySe(SeId);

		fw::PadManager::PlayVibration(Vibration);

		GfGameSpeed::SetSalvageSpeed(1.0f);

		mm::Vec3 OriginPos;
		float OriginRot;

		if (InContext->GetEventOriginPosRot(OriginPos, OriginRot) and InContext->IsValidModel())
		{
			InContext->CreateCameraDive(AnimationType, OriginPos, OriginRot);
			InContext->DestroyCameraDiveStart();
		}

		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveStart::OnActionCallback()
{
	if (ButtonChallengeStep < BUTTON_CHALLENGE_COUNT)
	{
		ButtonChallengeId = ButtonChallengeIds[ButtonChallengeStep];

		if (GfMenuCallContext* CallContext = ButtonChallengeCallContexts[ButtonChallengeStep])
		{
			if (not CallContext->IsTerm())
			{
				GfMenuObjButtonChallenge::Close(CallContext);
			}

			CallContext->Reset();
		}
		else
		{
			ButtonChallengeCallContexts[ButtonChallengeStep] = GfMenuCallContext::Create(MM_TAG_CALL());
		}

		GfMenuObjButtonChallenge::Open(ButtonChallengeCallContexts[ButtonChallengeStep], ButtonChallengeId, false, 0.16f);

		ButtonChallengeStep++;

		GfGameSpeed::SetSalvageSpeed(((BUTTON_CHALLENGE_COUNT - ButtonChallengeStep) * 0.05f) + 0.1f);
	}
}

void GfGameSalvage::StateDiveWait::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (InContext->IsCameraDive())
	{
		InContext->PlayCameraDive();

		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveEnd::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (InContext->IsAnimationEnd())
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveFadeOut::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();

	GfSmallComFade::Create(0, 10, mm::Col4::Black);
}

void GfGameSalvage::StateDiveFadeOut::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (mm::Time::GetElapsedSec(StartClock) >= 0.9f)
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveFadeWait::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();

	if (InContext->GetGmkObj()->GetId() != 42 and not InContext->IsChaseKikuInSuperbia())
	{
		uint32 Hour = GfFieldTime::GetHour();
		uint32 Minute = GfFieldTime::GetMinute();

		uint32 NewTime = (Hour * 60 + Minute + mm::ThreadRand::Int(180, 420)) % (60 * 24);

		GfFieldTime::SetHour(NewTime / 60);
		GfFieldTime::SetMinute(NewTime % 60);
	}

	const bdat::Sheet* GmkSheet = InContext->GetGmkObj()->GetSheet();
	uint32 GmkId = InContext->GetGmkObj()->GetId();
	uint32 SpecialEventId = GmkSheet->GetUInt16Check("SpecialEventID", GmkId);
	uint32 SpecialItemId = GmkSheet->GetUInt16Check("SpecialItem", GmkId);

	if (not SpecialEventId or SpecialItemId != InContext->SalvageItemId)
	{
		uint32 SalvageItemIndex = InContext->SalvageItemId - GfSalvageItemId_START;
		uint32 SalvageTableId = GmkSheet->GetUInt16Check(mm::Str16::Format("SalvageTable%d", mm::Math::Min(SalvageItemIndex + 1, 5)), GmkId);

		if (not SalvageTableId)
		{
			SalvageTableId = 1;
		}

		gmk::SalvageRaffleParams RaffleParams;

		RaffleParams.SalvageTableId = SalvageTableId;
		RaffleParams.Skill = InContext->SkillLevel;
		RaffleParams.Score = InContext->ButtonChallengeScore;

		InContext->ExecRaffle(RaffleParams);
	}

	InContext->CalcClimb();
	InContext->PlaySe(GfGameSalvageSeId_Dive);
	InContext->PlayDiveVibration();
}

void GfGameSalvage::StateDiveFadeWait::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	InContext->DestroyCameraDive();

	mm::Vec3 OriginPos;
	float OriginRot;

	if (InContext->GetEventOriginPosRot(OriginPos, OriginRot))
	{
		InContext->CreateCameraClimb(InContext->ClimbAnimationType, OriginPos, OriginRot);
	}
}

void GfGameSalvage::StateDiveFadeWait::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (mm::Time::GetElapsedSec(StartClock) >= 2.0f)
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveFadeIn::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();

	GfSmallComFade::Create(0, 10, mm::Col4::Transparent);

	InContext->PlayClimbReady();
	InContext->PlayWire(0.0f, 2.0f, 0.3f);
}

void GfGameSalvage::StateDiveFadeIn::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (mm::Time::GetElapsedSec(StartClock) >= 0.9f)
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveClimbStart::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	ClimbAnimationType = InContext->ClimbAnimationType;
	ClimbActionCount = 0;

	InContext->PlayClimb();
	InContext->PlayCameraClimb();

	mm::Vec3 TreasureBoxPos;
	float TreasureBoxRot;

	if (InContext->GetEventTreasureBoxPosRot(TreasureBoxPos, TreasureBoxRot))
	{
		InContext->CreateCameraCut(TreasureBoxPos, TreasureBoxRot);
	}

	if (GfComBehaviorSalvage* BehaviorComponent = InContext->GetBehaviorComponent())
	{
		BehaviorComponent->SetActionCallback(GfSalvageActionCallback(this, &StateDiveClimbStart::OnActionCallback));
	}
}

void GfGameSalvage::StateDiveClimbStart::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	if (GfComBehaviorSalvage* BehaviorComponent = InContext->GetBehaviorComponent())
	{
		BehaviorComponent->SetActionCallback(nullptr);
	}
}

void GfGameSalvage::StateDiveClimbStart::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (InContext->IsAnimationEnd() and InContext->IsCameraClimbEnd())
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateDiveClimbStart::OnActionCallback()
{
	fw::PadVibration Vibration;

	switch (ClimbAnimationType)
	{
		case GfSalvageAnimationType_Climb0:
			Vibration = fw::PadVibration_BEAT_20;
			break;
		case GfSalvageAnimationType_Climb1:
			Vibration = ClimbActionCount ? fw::PadVibration_BEAT_20 : fw::PadVibration_AUDIO_BU_1;
			break;
		case GfSalvageAnimationType_Climb2:
			Vibration = fw::PadVibration_AUDIO_BUBUBU;
			break;
		case GfSalvageAnimationType_Climb3:
			Vibration = fw::PadVibration_BEAT_40;
			break;
		case GfSalvageAnimationType_Climb4:
			Vibration = fw::PadVibration_SIMPLE_2;
			break;
		case GfSalvageAnimationType_Climb5:
			Vibration = ClimbActionCount ? fw::PadVibration_BEAT_40 : fw::PadVibration_AUDIO_BUBU_1;
			break;
		default:
			Vibration = fw::PadVibration_DAMPED_1;
			break;
	}

	fw::PadManager::PlayVibration(Vibration);

	ClimbActionCount++;
}

void GfGameSalvage::StateResult::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();
	bResultVibration = false;

	InContext->DestroyCameraClimb();
	InContext->PlayCameraCut();
	InContext->ExecPop();
}

void GfGameSalvage::StateResult::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	InContext->SetPartyNpcMove(true);
}

void GfGameSalvage::StateResult::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (mm::Time::GetElapsedSec(StartClock) >= 1.0f)
	{
		if (not bResultVibration)
		{
			bResultVibration = true;

			switch (InContext->GetResultTreasureBoxCount())
			{
				case 1:
					fw::PadManager::PlayVibration(fw::PadVibration_AUDIO_BAM_2);
					break;
				case 2:
					fw::PadManager::PlayVibration(fw::PadVibration_AUDIO_BUBU_1);
					break;
				case 3:
					fw::PadManager::PlayVibration(fw::PadVibration_AUDIO_BUBU_2);
					break;
			}
		}
	}

	if (InContext->IsCameraCutEnd())
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateResultUI::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	InContext->ApplyPartyFormation();

	CallContext = GfMenuCallContext::Create(MM_TAG_CALL());

	uint8 Rank = InContext->GetResultTreasureBoxRank();
	uint32 Points = 0;

	switch (InContext->GetResultTreasureBoxRank())
	{
		case 1:
			Points = 1;
			break;
		case 2:
			Points = 3;
			break;
		case 3:
			Points = 6;
			break;
	}

	InContext->AddSalvagerPoints(Points);

	GfMenuObjSalvage::OpenResult(CallContext, Rank, false);
	GfSmallComAchievement::CreateTotal(GfStatsId_Salvage, 1);
}

void GfGameSalvage::StateResultUI::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	mm::SafeRelease(CallContext);

	InContext->SetPartyDisp(true);

	GfSmallComQuestGimmick::Create(gmk::Type_Salvage, InContext->GetGmkObj()->GetId());
}

void GfGameSalvage::StateResultUI::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (CallContext->IsTerm())
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StatePartyFormationDelay::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();
}

void GfGameSalvage::StatePartyFormationDelay::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	GfPlayerCamera::SetOnceOff();

	InContext->DestroyCameraCut();
	InContext->DestroyModel();
}

void GfGameSalvage::StatePartyFormationDelay::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (mm::Time::GetElapsedSec(StartClock) >= 0.2f)
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateCamWait::OnEnter(GfGameSalvage* InContext, GfSalvageStateBase* InPrevState)
{
	StartClock = mm::Time::GetNowTicks();
}

void GfGameSalvage::StateCamWait::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	if (GfManager::IsDestroyNow())
	{
		SwitchState(GfSalvageStateType_Finish);

		return;
	}

	if (mm::Time::GetElapsedSec(StartClock) >= 1.0f)
	{
		SwitchState(GetType() + 1);
	}
}

void GfGameSalvage::StateFinish::OnLeave(GfGameSalvage* InContext, GfSalvageStateBase* InNextState)
{
	gmk::Util::SetDisp(gmk::Type_Salvage, true);
	GfEventManager::CallSalvageStateChange(GfSalvageStateType_Finish);
}

void GfGameSalvage::StateFinish::OnUpdate(GfGameSalvage* InContext, const fw::UpdateInfo& InUpdateContext)
{
	SwitchState(GfSalvageStateType_Wait);
}
