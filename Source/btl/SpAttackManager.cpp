#include "SpAttackManager.h"

#include "ArtsData.h"
#include "BalanceAccess.h"
#include "BattleGlobal.h"
#include "BladeArtsManager.h"
#include "BladeChangeManager.h"
#include "ChainAttackManager.h"
#include "CharacterManager.h"
#include "DataManager.h"
#include "TalkManager.h"
#include "Utility.h"

#include "gf/GfAppendHandles.h"
#include "gf/GfArtsMovie.h"
#include "gf/GfBdat_BTL_Arts_BlSpVo.h"
#include "gf/GfBdat_BTL_ArtsDirection.h"
#include "gf/GfGameManager.h"
#include "gf/GfGameVoice.h"
#include "gf/GfGimmickCamera.h"
#include "gf/GfMenuManager.h"
#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfSmallComFade.h"
#include "gf/GfSmallComMount.h"
#include "gf/GfTrinityAttack.h"

enum MirrorState : uint8
{
	MirrorState_None,
	MirrorState_Start,
	MirrorState_ReadyWait,
	MirrorState_NotifyWait,
	MirrorState_Progress,
	MirrorState_EndWait,
	MirrorState_End,
};

enum SeparateState : uint8
{
	SeparateState_None,
	SeparateState_Start,
	SeparateState_DriverReadyWait,
	SeparateState_BladeReadyWait,
	SeparateState_DriverNotifyWait,
	SeparateState_DriverProgress,
	SeparateState_BladeNotifyWait,
	SeparateState_BladeProgress,
	SeparateState_EndWait,
	SeparateState_End,
};

enum MovieState : uint8
{
	MovieState_None,
	MovieState_Start,
	MovieState_FadeOut,
	MovieState_Play,
	MovieState_FadeIn,
	MovieState_End,
};

void btl::SpAttackManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	bool bDeleteDirector = false;

	if (This->Camera and btl::BattleGlobal::IsElementalComboCameraProc())
	{
		DeleteCamera(false);

		bDeleteDirector = true;
	}

	for (auto Iter = This->Procs.Iter(); Iter; ++Iter)
	{
		btl::SpAttackProc& Proc = *Iter;

		if (bDeleteDirector)
		{
			Proc.bDirector = false;
		}

		bool bEnd;

		if (Proc.bActMirror)
		{
			bEnd = UpdateMirrorProc(Proc, InUpdateInfo);
		}
		else
		{
			bEnd = UpdateSeparateProc(Proc, InUpdateInfo);
		}

		UpdateVoiceProc(Proc);
		UpdateSlowProc(Proc, bEnd);

		if (bEnd)
		{
			ClearProc(Proc);

			Iter.RemoveCurrent();
		}
		else if (Proc.bUpdateAttack)
		{
			btl::BattleGlobal::UpdateAttackData(Proc.AttackHandle);
		}
	}

	if (This->Camera)
	{
		if (This->Camera->IsPlayEnd())
		{
			DeleteCamera(true);
		}
		else if (not This->Camera->IsPlayStart())
		{
			This->CameraWaitElapsed += InUpdateInfo.ElapsedRealTime;

			if (This->CameraWaitElapsed >= 1.0f)
			{
				DeleteCamera(true);
			}
		}
	}
}

bool btl::SpAttackManager::UpdateMirrorProc(btl::SpAttackProc& InProc, const fw::UpdateInfo& InUpdateInfo)
{
	if (InProc.State == 0)
	{
		return true;
	}

	if (not UpdateMovieProc(InProc))
	{
		return false;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (InProc.State < MirrorState_End)
	{
		if (not DriverCharacter
			or not DriverCharacter->IsBattle()
			or DriverCharacter->IsReturnField()
			or DriverCharacter->IsDead()
			or (DriverCharacter->IsPlayer() and btl::ChainAttackManager::IsStartWait()))
		{
			InProc.State = MirrorState_End;
		}
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

	if (InProc.State < MirrorState_End)
	{
		if (not BladeCharacter
			or not BladeCharacter->IsBattle()
			or BladeCharacter->IsReturnField())
		{
			InProc.State = MirrorState_End;
		}
	}

	GfObjHandle TrinityBladeObjHandle;

	if (InProc.TrinityAttack and InProc.TrinityAttack->IsPlay())
	{
		TrinityBladeObjHandle = InProc.TrinityAttack->GetBladeObjHandle();
	}

	btl::Character* TrinityBladeCharacter = btl::CharacterManager::GetCharacter(TrinityBladeObjHandle);

	if (TrinityBladeCharacter)
	{
		if (not TrinityBladeCharacter->IsBattle())
		{
			GfMsgPcBattleStart BattleStartMsg;

			BattleStartMsg.Condition = GfPcBattleStartCondition_Idle;

			TrinityBladeCharacter->GetObj()->ReceiveMessage(BattleStartMsg);
		}

		if (not InProc.bTrinityBladeDisp
			and TrinityBladeCharacter->GetAction() == btl::ActionType_SpAttack
			and TrinityBladeCharacter->GetAnimation() == btl::AnimationType_SpAttack)
		{
			GfObjAcc TrinityBladeObjAcc(TrinityBladeObjHandle);

			if (TrinityBladeObjAcc.GetAlphaNormal() > 0.0f
				and btl::Utility::GetVolumeFadeAlphaRate(TrinityBladeObjHandle) > 0.0f
				and TrinityBladeCharacter->GetAlphaSetRate(btl::AlphaSetType_Main) > 0.0f)
			{
				InProc.bTrinityBladeDisp = true;
			}
		}

		if (GfAppendHandles* WeaponAppendHandles = InProc.TrinityAttack->GetWeaponAppendHandles())
		{
			float WeaponAlpha = 0.0f;

			if (TrinityBladeCharacter->IsAction(btl::ActionType_SpAttack) and TrinityBladeCharacter->GetActionState() > 0)
			{
				WeaponAlpha = TrinityBladeCharacter->GetAlphaSetRate(btl::AlphaSetType_Main);
			}

			for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
			{
				if (GfObjHandle WeaponObjHandle = WeaponAppendHandles->GetObjHandle(i))
				{
					if (btl::Utility::GetVolumeFadeAlphaRate(WeaponObjHandle) != WeaponAlpha)
					{
						btl::Utility::SetVolumeFadeRate(WeaponObjHandle, WeaponAlpha, NO_INDEX);
					}
				}
			}
		}
	}

	switch (InProc.State)
	{
		case MirrorState_Start:
		{
			DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, true);
			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, true);

			if (InProc.TrinityAttack)
			{
				InProc.TrinityAttack->StartAttack();
				InProc.bTrinityBladeDisp = false;
			}

			InProc.State = MirrorState_ReadyWait;

			[[fallthrough]];
		}
		case MirrorState_ReadyWait:
		{
			if (InProc.TrinityAttack)
			{
				InProc.bTrinityBladeDisp = false;

				if (not TrinityBladeCharacter)
				{
					break;
				}

				if (not mm::OneOf(TrinityBladeCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_KizunaMax, btl::ActionType_Support, btl::ActionType_BladeGuard))
				{
					break;
				}
			}

			if (not mm::OneOf(DriverCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_Attack, btl::ActionType_Arts))
			{
				break;
			}

			if (not mm::OneOf(BladeCharacter->GetAction(), btl::ActionType_Idle, btl::ActionType_Move, btl::ActionType_KizunaMax, btl::ActionType_Support, btl::ActionType_BladeGuard))
			{
				break;
			}

			DriverCharacter->SetAction(btl::ActionType_SpAttack, false, InProc.AttackHandle.Value);
			BladeCharacter->SetAction(btl::ActionType_SpAttack, false, InProc.AttackHandle.Value);

			if (TrinityBladeCharacter)
			{
				TrinityBladeCharacter->SetAction(btl::ActionType_SpAttack, false, InProc.AttackHandle.Value);
			}

			InProc.State = MirrorState_NotifyWait;

			break;
		}
		case MirrorState_Progress:
		{
			if (not DriverCharacter->ProgressActionState(btl::ActionType_SpAttack, 1, true)
				or not BladeCharacter->ProgressActionState(btl::ActionType_SpAttack, 1, true)
				or (TrinityBladeCharacter and not TrinityBladeCharacter->ProgressActionState(btl::ActionType_SpAttack, 1, true)))
			{
				InProc.TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

				if (InProc.TimeoutElapsed >= 15.0f)
				{
					InProc.State = MirrorState_End;

					break;
				}
			}

			DriverCharacter->ProgressActionState(btl::ActionType_SpAttack, 1, false);
			BladeCharacter->ProgressActionState(btl::ActionType_SpAttack, 1, false);

			if (TrinityBladeCharacter)
			{
				TrinityBladeCharacter->ProgressActionState(btl::ActionType_SpAttack, 1, false);
			}

			if (InProc.bDirector)
			{
				btl::BattleGlobal::DeleteUniteComboDirector();

				DeleteCamera(false);

				const btl::ArtsData& ArtsData = btl::DataManager::GetArtsData(btl::ArtsDataType_SpAttack, InProc.BladeArtsId);

				if (const char* CameraName = ArtsData.GetSpAttackDirectorCameraName(0))
				{
					if (GfGimmickCamera* Camera = GfGimmickCamera::Create(CameraName, InProc.DriverObjHandle))
					{
						This->Camera <<= Camera;
						This->CameraEndFade = ml::FrameToTime(ArtsData.GetSpAttackDirectorCameraFadeFrame());

						Camera->Push(0, 0.0f);
						Camera->SetCollision(true);
						Camera->Play();

						This->CameraObjHandles[0] = InProc.DriverObjHandle;

						DriverCharacter->SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_SpecialAttackDirector, true);

						This->CameraObjHandles[1] = InProc.BladeObjHandle;

						BladeCharacter->SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_SpecialAttackDirector, true);

						if (TrinityBladeCharacter)
						{
							This->CameraObjHandles[2] = TrinityBladeObjHandle;

							TrinityBladeCharacter->SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_SpecialAttackDirector, true);
						}
					}
				}
			}

			InProc.State = MirrorState_EndWait;

			break;
		}
		case MirrorState_EndWait:
		{
			if (TrinityBladeCharacter)
			{
				if (not InProc.bTrinityBladeDisp)
				{
					break;
				}

				if (TrinityBladeCharacter->GetAlphaSetRate(btl::AlphaSetType_Main) > 0.0f)
				{
					break;
				}

				InProc.TrinityAttack->EndAttack();
			}

			if (DriverCharacter->IsAction(btl::ActionType_SpAttack))
			{
				break;
			}

			if (BladeCharacter->IsAction(btl::ActionType_SpAttack))
			{
				break;
			}

			InProc.State = MirrorState_End;

			break;
		}
	}

	if (InProc.State != MirrorState_End)
	{
		return false;
	}

	if (DriverCharacter)
	{
		if (DriverCharacter->IsAction(btl::ActionType_SpAttack))
		{
			DriverCharacter->SetAction(btl::ActionType_Idle);
		}

		DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, ml::FrameToTime(5.0f), false);
	}

	if (BladeCharacter)
	{
		if (BladeCharacter->IsAction(btl::ActionType_SpAttack))
		{
			BladeCharacter->SetAction(btl::ActionType_Idle);
		}

		BladeCharacter->RegisterAlphaAnimation(btl::AlphaType_MainEx, 1.0f, ml::FrameToTime(5.0f), false);
	}

	if (DriverCharacter)
	{
		DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, false);
	}

	if (BladeCharacter)
	{
		BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, false);
	}

	if (InProc.bDirector)
	{
		DeleteCamera(true);
	}

	if (BladeCharacter and mm::OneOf(BladeCharacter->GetObjId(), GfBladeId_Hikari, GfBladeId_Pneuma))
	{
		btl::BattleGlobal::SetSirenSpAttack(true);
	}

	return true;
}

bool btl::SpAttackManager::UpdateSeparateProc(btl::SpAttackProc& InProc, const fw::UpdateInfo& InUpdateInfo)
{
	if (InProc.State == 0)
	{
		return true;
	}

	if (not UpdateMovieProc(InProc))
	{
		return false;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (InProc.State < SeparateState_End)
	{
		if (not DriverCharacter
			or not DriverCharacter->IsBattle()
			or DriverCharacter->IsReturnField()
			or DriverCharacter->IsDead()
			or (DriverCharacter->IsPlayer() and btl::ChainAttackManager::IsStartWait()))
		{
			InProc.State = SeparateState_End;
		}
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

	if (InProc.State < SeparateState_End)
	{
		if (not BladeCharacter
			or not BladeCharacter->IsBattle()
			or BladeCharacter->IsReturnField())
		{
			InProc.State = SeparateState_End;
		}
	}

	uint32 CameraIndex = NO_INDEX;

	switch (InProc.State)
	{
		case SeparateState_Start:
		{
			DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, true);
			BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, true);

			InProc.State = SeparateState_DriverReadyWait;

			[[fallthrough]];
		}
		case SeparateState_DriverReadyWait:
		{
			bool bReady = false;

			switch (DriverCharacter->GetAction())
			{
				case btl::ActionType_Idle:
				case btl::ActionType_Move:
				case btl::ActionType_Attack:
				case btl::ActionType_Arts:
				case btl::ActionType_BladeChange:
					bReady = true;
					break;
			}

			if (not bReady)
			{
				break;
			}

			DriverCharacter->SetAction(btl::ActionType_SpAttack, false, InProc.AttackHandle.Value);

			CameraIndex = 0;

			InProc.State = SeparateState_BladeReadyWait;

			[[fallthrough]];
		}
		case SeparateState_BladeReadyWait:
		{
			bool bReady = false;

			switch (BladeCharacter->GetAction())
			{
				case btl::ActionType_Idle:
				case btl::ActionType_Move:
				case btl::ActionType_KizunaMax:
				case btl::ActionType_Support:
				case btl::ActionType_BladeGuard:
					bReady = true;
					break;
			}

			if (not bReady)
			{
				break;
			}

			BladeCharacter->SetAction(btl::ActionType_SpAttack, false, InProc.AttackHandle.Value);

			InProc.State = SeparateState_DriverNotifyWait;

			break;
		}
		case SeparateState_DriverProgress:
		{
			if (not BladeCharacter->ProgressActionState(btl::ActionType_SpAttack, 2, false))
			{
				InProc.TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

				if (InProc.TimeoutElapsed >= 15.0f)
				{
					InProc.State = SeparateState_End;

					break;
				}
			}

			CameraIndex = 1;

			InProc.TimeoutElapsed = 0.0f;
			InProc.State = SeparateState_BladeNotifyWait;

			break;
		}
		case SeparateState_BladeProgress:
		{
			if (not DriverCharacter->ProgressActionState(btl::ActionType_SpAttack, 3, false))
			{
				InProc.TimeoutElapsed += ml::TimeToFrame(InUpdateInfo.ElapsedRealTime);

				if (InProc.TimeoutElapsed >= 15.0f)
				{
					InProc.State = SeparateState_End;

					break;
				}
			}

			CameraIndex = 2;

			InProc.TimeoutElapsed = 0.0f;
			InProc.State = SeparateState_EndWait;

			break;
		}
		case SeparateState_EndWait:
		{
			if (DriverCharacter->IsAction(btl::ActionType_SpAttack))
			{
				break;
			}

			if (BladeCharacter->IsAction(btl::ActionType_SpAttack))
			{
				break;
			}

			InProc.State = SeparateState_End;

			break;
		}
	}

	if (CameraIndex != NO_INDEX and InProc.bDirector)
	{
		btl::BattleGlobal::DeleteUniteComboDirector();

		DeleteCamera(false);

		uint32 CameraArtsId;
		GfObjHandle CameraObjHandle;

		if (CameraIndex == 1)
		{
			CameraArtsId = InProc.BladeArtsId;
			CameraObjHandle = InProc.BladeObjHandle;
		}
		else
		{
			CameraArtsId = InProc.DriverArtsId;
			CameraObjHandle = InProc.DriverObjHandle;
		}

		const btl::ArtsData& ArtsData = btl::DataManager::GetArtsData(btl::ArtsDataType_SpAttack, CameraArtsId);

		if (const char* CameraName = ArtsData.GetSpAttackDirectorCameraName(CameraIndex))
		{
			if (GfGimmickCamera* Camera = GfGimmickCamera::Create(CameraName, CameraObjHandle))
			{
				This->Camera <<= Camera;
				This->CameraEndFade = ml::FrameToTime(ArtsData.GetSpAttackDirectorCameraFadeFrame());

				Camera->Push(0, 0.0f);
				Camera->SetCollision(true);
				Camera->Play();

				if (btl::Character* CameraCharacter = btl::CharacterManager::GetCharacter(CameraObjHandle))
				{
					CameraCharacter->SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_SpecialAttackDirector, true);

					This->CameraObjHandles[0] = CameraObjHandle;
				}
			}
		}
	}

	if (InProc.State != SeparateState_End)
	{
		return false;
	}

	if (DriverCharacter)
	{
		if (DriverCharacter->IsAction(btl::ActionType_SpAttack))
		{
			DriverCharacter->SetAction(btl::ActionType_Idle);
		}

		GfSmallComMount::Create(DriverCharacter->GetObjHandle(), GfObjMountType_Out);

		DriverCharacter->RegisterAlphaAnimation(btl::AlphaType_WeaponSpAttack, 1.0f, ml::FrameToTime(5.0f), false);
	}

	if (BladeCharacter)
	{
		if (BladeCharacter->IsAction(btl::ActionType_SpAttack))
		{
			BladeCharacter->SetAction(btl::ActionType_Idle);
		}
	}

	if (DriverCharacter)
	{
		DriverCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, false);
	}

	if (BladeCharacter)
	{
		BladeCharacter->SetBanOperateFlag(btl::BanOperateFlag_SpAttack, false);
	}

	if (InProc.bDirector)
	{
		DeleteCamera(true);
	}

	return true;
}

bool btl::SpAttackManager::UpdateMovieProc(btl::SpAttackProc& InProc)
{
	switch (InProc.MovieState)
	{
		case MovieState_Start:
		{
			btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

			if (not BladeCharacter)
			{
				return true;
			}

			if (BladeCharacter->GetAnimationParam2() < InProc.MovieAnimationIndex)
			{
				return true;
			}

			if (BladeCharacter->GetAnimationParam2() == InProc.MovieAnimationIndex)
			{
				if (BladeCharacter->GetAnimationFrame() < (InProc.MovieAnimationFrame - 6))
				{
					return true;
				}
			}

			GfSmallComFade::Create(2, 6, mm::Col4::Black);

			InProc.MovieState = MovieState_FadeOut;

			break;
		}
		case MovieState_FadeOut:
		{
			if (GfGameManager::IsFading())
			{
				break;
			}

			InProc.ArtsMovie = GfArtsMovie::Create();

			if (not InProc.ArtsMovie)
			{
				GfSmallComFade::Create(2, 5, mm::Col4::Transparent);

				InProc.MovieState = MovieState_End;

				return true;
			}

			if (This->Camera)
			{
				This->Camera->SetPause(true);
			}

			GfMenuManager::SetHideAll(true);

			InProc.MovieState = MovieState_Play;

			break;
		}
		case MovieState_Play:
		{
			if (InProc.ArtsMovie->GetState() < GfArtsMovieState_Play)
			{
				break;
			}

			GfSmallComFade::Create(2, 5, mm::Col4::Transparent);

			InProc.MovieState = MovieState_FadeIn;

			break;
		}
		case MovieState_FadeIn:
		{
			if (InProc.ArtsMovie->GetState() != GfArtsMovieState_End)
			{
				break;
			}

			GfArtsMovie::Destroy();

			InProc.ArtsMovie = nullptr;

			if (This->Camera)
			{
				This->Camera->SetPause(false);
			}

			GfMenuManager::SetHideAll(false);

			InProc.MovieState = MovieState_End;

			return true;
		}
		default:
		{
			return true;
		}
	}

	return false;
}

void btl::SpAttackManager::UpdateVoiceProc(btl::SpAttackProc& InProc)
{
	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (not DriverCharacter)
	{
		return;
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InProc.BladeObjHandle);

	if (not BladeCharacter)
	{
		return;
	}

	btl::Character* TriniyBladeCharacter = nullptr;

	if (InProc.TrinityAttack and InProc.TrinityAttack->IsPlay())
	{
		TriniyBladeCharacter = btl::CharacterManager::GetCharacter(InProc.TrinityAttack->GetBladeObjHandle());

		if (not TriniyBladeCharacter)
		{
			return;
		}
	}

	uint32 PassCount = InProc.bActMirror ? 1 : 2;

	for (uint32 i = 0; i < PassCount; ++i)
	{
		uint32 VoIndex;
		uint32 VoId;
		btl::AnimationType AnimationType;
		uint32 AnimationIndex;
		float AnimationFrame;

		if (i == 0)
		{
			VoIndex = InProc.DriverVoIndex;
			VoId = InProc.DriverVoId;
			AnimationType = DriverCharacter->GetAnimation();
			AnimationIndex = DriverCharacter->GetAnimationParam2();
			AnimationFrame = DriverCharacter->GetAnimationFrame();
		}
		else
		{
			VoIndex = InProc.BladeVoIndex;
			VoId = InProc.BladeVoId;
			AnimationType = BladeCharacter->GetAnimation();
			AnimationIndex = BladeCharacter->GetAnimationParam2();
			AnimationFrame = BladeCharacter->GetAnimationFrame();
		}

		if (AnimationType != btl::AnimationType_SpAttack or not VoId)
		{
			continue;
		}

		while (VoIndex < BTL_Arts_BlSpVo_Talker_COUNT)
		{
			uint32 VoAnimationIndex = BTL_Arts_BlSpVo_MotionNum(VoId, VoIndex);

			if (AnimationIndex < VoAnimationIndex)
			{
				break;
			}

			uint32 VoTalker = BTL_Arts_BlSpVo_Talker(VoId, VoIndex);
			int32 VoAnimationFrame = BTL_Arts_BlSpVo_Motionf(VoId, VoIndex);

			if (VoAnimationFrame < 0)
			{
				GfVoiceHandle WaitVoHandle1;
				GfVoiceHandle WaitVoHandle2;
				int32 WaitVoIndex = 0;

				switch (VoTalker)
				{
					case 0:
						WaitVoHandle1 = InProc.BladeVoHandle;
						WaitVoHandle2 = InProc.TrinityBladeVoHandle;
						WaitVoIndex = InProc.BladeVoIndex;
						break;
					case 1:
						WaitVoHandle1 = InProc.DriverVoHandle;
						WaitVoHandle2 = InProc.TrinityBladeVoHandle;
						WaitVoIndex = InProc.DriverVoIndex;
						break;
					case 2:
						WaitVoHandle1 = InProc.DriverVoHandle;
						WaitVoHandle2 = InProc.BladeVoHandle;
						WaitVoIndex = InProc.DriverVoIndex;
						break;
				}

				if (WaitVoHandle1)
				{
					GfGameVoiceResult VoiceResult = GfGameVoice::GetResult(WaitVoHandle1);

					if (mm::OneOf(VoiceResult, GfGameVoiceResult_Clear, GfGameVoiceResult_Play))
					{
						if (InProc.bActMirror or WaitVoIndex <= -VoAnimationFrame)
						{
							break;
						}
					}
				}

				if (WaitVoHandle2)
				{
					GfGameVoiceResult VoiceResult = GfGameVoice::GetResult(WaitVoHandle2);

					if (mm::OneOf(VoiceResult, GfGameVoiceResult_Clear, GfGameVoiceResult_Play))
					{
						if (InProc.bActMirror or WaitVoIndex <= -VoAnimationFrame)
						{
							break;
						}
					}
				}
			}
			else if (AnimationIndex == VoAnimationIndex and AnimationFrame < VoAnimationFrame)
			{
				break;
			}

			uint32 VoVoiceIndex = BTL_Arts_BlSpVo_VoiceNum(VoId, VoIndex);

			if (VoVoiceIndex == 0)
			{
				VoIndex = BTL_Arts_BlSpVo_Talker_COUNT;

				break;
			}

			btl::Character* VoCharacter = nullptr;

			switch (VoTalker)
			{
				case 0:
					VoCharacter = DriverCharacter;
					break;
				case 1:
					VoCharacter = BladeCharacter;
					break;
				case 2:
					VoCharacter = TriniyBladeCharacter;
					break;
			}

			if (VoCharacter)
			{
				mm::Str32 VoiceName = mm::Str32::Format("%s40%04d", VoCharacter->GetVoiceStr(), VoVoiceIndex);
				GfVoiceHandle VoiceHandle = btl::TalkManager::PlayVoice(VoCharacter->GetHandle(), VoiceName);

				switch (VoTalker)
				{
					case 0:
						InProc.DriverVoHandle = VoiceHandle;
						break;
					case 1:
						InProc.BladeVoHandle = VoiceHandle;
						break;
					case 2:
						InProc.TrinityBladeVoHandle = VoiceHandle;
						break;
				}
			}

			VoIndex++;
		}

		if (i == 0)
		{
			InProc.DriverVoIndex = VoIndex;
		}
		else
		{
			InProc.BladeVoIndex = VoIndex;
		}
	}
}

void btl::SpAttackManager::UpdateSlowProc(btl::SpAttackProc& InProc, bool bInEnd)
{
	if (not InProc.bDirector or bInEnd)
	{
		btl::BattleGlobal::DeleteSlow(InProc.SlowHandle);

		return;
	}

	if (InProc.SlowIndex == NO_INDEX)
	{
		return;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InProc.DriverObjHandle);

	if (not DriverCharacter)
	{
		InProc.SlowIndex = NO_INDEX;

		return;
	}

	if (DriverCharacter->GetAnimation() != btl::AnimationType_SpAttack)
	{
		return;
	}

	const btl::ArtsData& BladeArtsData = btl::DataManager::GetArtsData(btl::ArtsDataType_SpAttack, InProc.BladeArtsId);
	uint32 SlowDirectorId = BladeArtsData.GetSpAttackSlowDirectorId();

	if (not SlowDirectorId)
	{
		InProc.SlowIndex = NO_INDEX;

		return;
	}

	uint32 KeepFrame = BTL_ArtsDirection_Keepf(SlowDirectorId, InProc.SlowIndex);

	if (not KeepFrame)
	{
		InProc.SlowIndex = NO_INDEX;

		return;
	}

	uint32 AnimationIndex = DriverCharacter->GetAnimationParam2();
	uint32 SlowAnimationIndex = BTL_ArtsDirection_MotionNo(SlowDirectorId, InProc.SlowIndex);

	if (AnimationIndex < SlowAnimationIndex)
	{
		return;
	}

	if (AnimationIndex == SlowAnimationIndex)
	{
		uint32 SlowAnimationFrame = BTL_ArtsDirection_Startf(SlowDirectorId, InProc.SlowIndex);

		if (DriverCharacter->GetAnimationFrame() < SlowAnimationFrame)
		{
			return;
		}

		float SlowRate = BTL_ArtsDirection_SlowRate(SlowDirectorId, InProc.SlowIndex) / 100.0f;

		btl::BattleGlobal::RegisterSlow(SlowRate, ml::FrameToTime(KeepFrame), 0.0f);
	}

	InProc.SlowIndex++;
}

void btl::SpAttackManager::ClearProc(btl::SpAttackProc& InProc)
{
	if (InProc.ArtsMovie)
	{
		GfArtsMovie::Destroy();
	}

	if (InProc.TrinityAttack)
	{
		GfTrinityAttack::Destroy();
	}

	InProc = btl::SpAttackProc();
}

void btl::SpAttackManager::NotifyMapChange()
{
	for (btl::SpAttackProc& Proc : This->Procs)
	{
		ClearProc(Proc);
	}

	This->Procs.Clear();
}

bool btl::SpAttackManager::Register(GfObjHandle InDriverObjHandle, GfObjHandle InBladeObjHandle, GfObjHandle InTargetObjHandle, bool bInActMirror)
{
	if (not btl::BattleGlobal::IsEnableBattle())
	{
		return false;
	}

	if (not GfObjUtil::IsValid(InDriverObjHandle))
	{
		return false;
	}

	if (not GfObjUtil::IsValid(InBladeObjHandle))
	{
		return false;
	}

	if (not GfObjUtil::IsValid(InTargetObjHandle))
	{
		return false;
	}

	if (FindProc(InDriverObjHandle))
	{
		return false;
	}

	if (FindProc(InBladeObjHandle))
	{
		return false;
	}

	btl::Character* DriverCharacter = btl::CharacterManager::GetCharacter(InDriverObjHandle);

	if (not DriverCharacter or not DriverCharacter->IsBattle() or DriverCharacter->IsReturnField())
	{
		return false;
	}

	btl::Character* BladeCharacter = btl::CharacterManager::GetCharacter(InBladeObjHandle);

	if (not BladeCharacter or not BladeCharacter->IsBattle() or BladeCharacter->IsReturnField())
	{
		return false;
	}

	uint32 TrinityBladeId = 0;
	uint32 ArtsSlotIndex = btl::ARTS_SLOT_BLADE_SP_ATTACK;

	if (bInActMirror
		and DriverCharacter->IsPlayer()
		and DriverCharacter->GetObjId() == GfDriverId_Rex
		and btl::Utility::IsSatisfyCondition(btl::ConditionType_TrinityAttack)
		and not btl::ChainAttackManager::IsProc(true))
	{
		uint32 CheckTrinityBladeId = 0;

		if (BladeCharacter->GetObjId() == GfBladeId_Homura)
		{
			CheckTrinityBladeId = GfBladeId_Nia;
		}
		else if (BladeCharacter->GetObjId() == GfBladeId_Nia)
		{
			CheckTrinityBladeId = GfBladeId_Homura;
		}

		if (CheckTrinityBladeId)
		{
			if (btl::GroupData* Group = DriverCharacter->GetGroup())
			{
				for (uint32 i = 0; i < GF_DRIVER_BLADE_SLOT_MAX_WITH_MOMO; ++i)
				{
					btl::GroupBladeData& GroupBlade = Group->GetBlade(i);

					if (GroupBlade.IsActive() and GroupBlade.GetBladeId() == CheckTrinityBladeId)
					{
						if (GroupBlade.GetKizunaGauge().GetKizunaStage() == btl::KIZUNA_STAGE_MAX)
						{
							if (BladeCharacter->GetObjId() == GfBladeId_Homura)
							{
								ArtsSlotIndex = btl::ARTS_SLOT_BLADE_SP_ATTACK_TRINITY_HOMURA;
							}
							else
							{
								ArtsSlotIndex = btl::ARTS_SLOT_BLADE_SP_ATTACK_TRINITY_NIA;
							}

							TrinityBladeId = CheckTrinityBladeId;
						}

						break;
					}
				}
			}
		}
	}

	const btl::ArtsData& DriverArtsData = DriverCharacter->GetArtsSlotData(ArtsSlotIndex);
	uint32 DriverArtsId = DriverArtsData.GetId();

	if (not DriverArtsId)
	{
		return false;
	}

	const btl::ArtsData& BladeArtsData = BladeCharacter->GetArtsSlotData(ArtsSlotIndex);
	uint32 BladeArtsId = BladeArtsData.GetId();

	if (not BladeArtsId)
	{
		return false;
	}

	bool bDirector = false;

	if (DriverCharacter->IsControlCharacterGroup())
	{
		uint32 ArtsPermitGroupIndex = btl::DataManager::GetPermitGroupIndex();

		if (ArtsPermitGroupIndex != NO_INDEX and ArtsPermitGroupIndex != DriverCharacter->GetGroupIndex())
		{
			bDirector = btl::DataManager::GetPermitElementalComboStage() != btl::ELEM_COMBO_STAGE_MAX;
		}
		else
		{
			bDirector = true;
		}
	}

	if (btl::Utility::IsDummyBlade(BladeCharacter->GetObjHandle()))
	{
		return false;
	}

	if (btl::BladeArtsManager::IsRegister(InDriverObjHandle))
	{
		return false;
	}

	if (btl::BladeArtsManager::IsRegister(InBladeObjHandle))
	{
		return false;
	}

	if (btl::BladeChangeManager::IsRegister(InDriverObjHandle))
	{
		return false;
	}

	if (btl::BladeChangeManager::IsRegister(InBladeObjHandle) and not DriverCharacter->IsCancelComboEnable())
	{
		return false;
	}

	if (This->Procs.IsFull())
	{
		return false;
	}

	btl::SpAttackProc& Proc = This->Procs.Add();

	Proc.DriverObjHandle = InDriverObjHandle;
	Proc.BladeObjHandle = InBladeObjHandle;
	Proc.TargetObjHandle = InTargetObjHandle;

	if (bInActMirror)
	{
		Proc.State = MirrorState_Start;
	}
	else
	{
		Proc.State = SeparateState_Start;
	}

	Proc.AttackHandle = btl::BattleGlobal::CreateAttackData(InTargetObjHandle);
	Proc.ArtsSlotIndex = ArtsSlotIndex;
	Proc.DriverArtsId = DriverArtsId;
	Proc.BladeArtsId = BladeArtsId;
	Proc.bActMirror = bInActMirror;
	Proc.bDirector = bDirector;
	Proc.bUpdateAttack = true;
	Proc.bLastAttackDriver = bInActMirror or DriverArtsData.GetLastDamageTimingIndex() >= (btl::ATTACK_TIMING_MAX / 2);
	Proc.DriverVoId = DriverArtsData.GetSpAttackVoId();
	Proc.BladeVoId = BladeArtsData.GetSpAttackVoId();

	if (bDirector and BladeCharacter->GetObjId() == GfBladeId_Pneuma)
	{
		Proc.MovieAnimationIndex = btl::BalanceAccess::GetPneumaArtsMovieAnimationIndex();
		Proc.MovieAnimationFrame = btl::BalanceAccess::GetPneumaArtsMovieAnimationFrame();
		Proc.MovieState = MovieState_Start;
	}

	if (TrinityBladeId)
	{
		Proc.TrinityAttack = GfTrinityAttack::Create(TrinityBladeId);
	}

	return true;
}

void btl::SpAttackManager::NotifyProgress(GfObjHandle InObjHandle, uint32 InParam)
{
	if (btl::SpAttackProc* Proc = FindProc(InObjHandle))
	{
		if (InParam == 0)
		{
			if (Proc->TrinityAttack)
			{
				if (btl::Utility::IsTrinityBlade(InObjHandle))
				{
					Proc->bMirrorTrinityReady = true;
				}
				else
				{
					Proc->bMirrorReady = true;
				}

				if (not Proc->bMirrorReady or not Proc->bMirrorTrinityReady)
				{
					return;
				}
			}

			Proc->State = MirrorState_Progress;
		}
		else if (InParam == 2)
		{
			Proc->State = SeparateState_DriverProgress;
		}
		else if (InParam == 3)
		{
			Proc->State = SeparateState_BladeProgress;
		}
	}
}

void btl::SpAttackManager::FinishUpdateAttackData(GfObjHandle InObjHandle)
{
	if (btl::SpAttackProc* Proc = FindProc(InObjHandle))
	{
		Proc->bUpdateAttack = false;
	}
}

void btl::SpAttackManager::DeleteCamera(bool bInFadeOut)
{
	if (This->Camera)
	{
		This->Camera->Pop(0, bInFadeOut ? This->CameraEndFade : 0.0f);
		This->Camera = nullptr;
		This->CameraWaitElapsed = 0.0f;
	}

	for (uint32 i = 0; i < mm::CountOf(This->CameraObjHandles); ++i)
	{
		if (btl::Character* Character = btl::CharacterManager::GetCharacter(This->CameraObjHandles[i]))
		{
			Character->SetCameraFadeDisable(btl::CharacterCameraFadeDisableFlag_SpecialAttackDirector, false);
		}

		This->CameraObjHandles[i] = GfObjHandle();
	}
}

btl::SpAttackProc* btl::SpAttackManager::FindProc(GfObjHandle InObjHandle)
{
	for (btl::SpAttackProc& Proc : This->Procs)
	{
		if (Proc.DriverObjHandle == InObjHandle
			or Proc.BladeObjHandle == InObjHandle
			or (Proc.TrinityAttack and btl::Utility::IsTrinityBlade(InObjHandle)))
		{
			return &Proc;
		}
	}

	return nullptr;
}

GfObjHandle btl::SpAttackManager::GetTargetObjHandle(GfObjHandle InObjHandle)
{
	if (btl::SpAttackProc* Proc = FindProc(InObjHandle))
	{
		return Proc->TargetObjHandle;
	}

	return GfObjHandle();
}

uint32 btl::SpAttackManager::GetArtsSlotIndex(GfObjHandle InObjHandle)
{
	if (btl::SpAttackProc* Proc = FindProc(InObjHandle))
	{
		return Proc->ArtsSlotIndex;
	}

	return NO_INDEX;
}

bool btl::SpAttackManager::IsRegister(GfObjHandle InObjHandle)
{
	return FindProc(InObjHandle) != nullptr;
}

bool btl::SpAttackManager::IsLastAttackDriver(GfObjHandle InObjHandle)
{
	if (btl::SpAttackProc* Proc = FindProc(InObjHandle))
	{
		return Proc->bLastAttackDriver;
	}

	return false;
}

bool btl::SpAttackManager::IsTarget(GfObjHandle InObjHandle)
{
	for (const btl::SpAttackProc& Proc : This->Procs)
	{
		if (Proc.TargetObjHandle == InObjHandle)
		{
			return true;
		}
	}

	return false;
}

bool btl::SpAttackManager::IsProc()
{
	return not This->Procs.IsEmpty();
}

bool btl::SpAttackManager::IsCameraProc()
{
	return This->Camera != nullptr;
}

bool btl::SpAttackManager::IsMovie()
{
	for (const btl::SpAttackProc& Proc : This->Procs)
	{
		if (mm::OneOf(Proc.MovieState, MovieState_Play, MovieState_FadeIn))
		{
			return true;
		}
	}

	return false;
}

bool btl::SpAttackManager::IsDispTrinityBlade()
{
	for (const btl::SpAttackProc& Proc : This->Procs)
	{
		if (Proc.TrinityAttack)
		{
			return Proc.bTrinityBladeDisp;
		}
	}

	return false;
}

btl::SpAttackManager::SpAttackManager()
{
}

btl::SpAttackManager::~SpAttackManager()
{
}
