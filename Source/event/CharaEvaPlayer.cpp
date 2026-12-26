#include "CharaEvaPlayer.h"

#include "Chara.h"
#include "RchaChara.h"

#include "gf/GfBdat_EVT_acttype.h"
#include "gf/GfComEffectCaster.h"
#include "gf/GfComEventAnim.h"
#include "gf/GfEventModel.h"
#include "gf/GfMessage.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"

event::CharaEvaPlayer::CharaEvaPlayer()
{
}

event::CharaEvaPlayer::~CharaEvaPlayer()
{
	Stop();
}

void event::CharaEvaPlayer::Update(float InDeltaFrame)
{
	if (not GetGameObj())
	{
		return;
	}

	if (not Animation)
	{
		return;
	}

	float Frame = mm::Math::Min(ElapsedFrame, Animation->GetFrameCount() - 1);

	if (Flags.Test(event::CharaEvaPlayerFlag_WeaponControl))
	{
		if (Animation->IsWeaponAnimation(Frame))
		{
			if (Flags.Set(event::CharaEvaPlayerFlag_WeaponAnimation, true))
			{
				if (BinAnimData)
				{
					if (GameModel->GetType() == GfEventModelType_Weapon)
					{
						WeaponAsm[GF_HAND_RIGHT].ExecCommand(GameModel, event::CharaWeaponCommand_Special, GF_HAND_RIGHT, BinAnimData);

						CurWeaponBattle = event::CharaWeaponCommand_Special + 1;
					}

					Chara->SetPosition(Position);
					Chara->SetRotation(mm::Vec3::Zero);
				}
			}
		}
		else
		{
			Flags.Clear(event::CharaEvaPlayerFlag_WeaponAnimation);
		}
	}

	if (Flags.Test(event::CharaEvaPlayerFlag_WeaponControl) and not Flags.Test(event::CharaEvaPlayerFlag_WeaponAnimation))
	{
		mm::Vec3 WeaponPosition;
		mm::Quat WeaponRotation;

		if (Flags.Test(event::CharaEvaPlayerFlag_WeaponAsObj))
		{
			WeaponPosition = Animation->GetObjectPosition(Frame);
			WeaponRotation = Animation->GetObjectRotation(Frame);
		}
		else
		{
			WeaponPosition = Animation->GetWeaponPosition(Frame);
			WeaponRotation = Animation->GetWeaponRotation(Frame);
		}

		float ObjectScale = Animation->GetObjectScale(Frame);
		float WeaponScale = Animation->GetWeaponScale(Frame);

		Chara->SetPosition(WeaponPosition);
		Chara->SetRotation(mm::Quat::ToRollPitchYaw(WeaponRotation));

		if (GameModel->GetType() == GfEventModelType_Weapon)
		{
			if (WeaponScale != 1.0f)
			{
				Chara->SetWeaponScale(WeaponScale);
			}
			else
			{
				Chara->SetWeaponScale(ObjectScale);
			}
		}
	}

	if (Flags.Test(event::CharaEvaPlayerFlag_ObjControl) and not Flags.Test(event::CharaEvaPlayerFlag_WeaponAnimation))
	{
		mm::Vec3 ObjectPosition = Animation->GetObjectPosition(Frame);
		mm::Quat ObjectRotation = Animation->GetObjectRotation(Frame);
		bool bTarget = Animation->IsTarget(Frame);
		mm::Vec3 Target = bTarget ? Animation->GetTarget(Frame) : mm::Vec3::Zero;
		event::CharaActionType ActionType = event::CharaActionType(Animation->GetActionType(Frame));

		Chara->SetPosition(ObjectPosition);
		Chara->SetRotation(mm::Quat::ToRollPitchYaw(ObjectRotation));

		if (bCurTarget != bTarget or not mm::Vec3::IsNearlyEqual(CurTarget, Target))
		{
			PlayTarget(bTarget, Target);
		}

		if (CurActionType != ActionType)
		{
			PlayAction(ActionType);
		}
	}

	if (not Flags.Test(event::CharaEvaPlayerFlag_WeaponAnimation))
	{
		float DynamicsBlendWeight = Animation->GetDynamicsBlendWeight(Frame);
		uint32 WeaponDisp = Animation->GetWeaponDisp(Frame);
		uint32 WeaponMount = Animation->GetWeaponMount(Frame);
		uint32 WeaponBattle = Animation->GetWeaponBattle(Frame);

		DynamicsUpdater->SetBlendWeight(DynamicsBlendWeight);

		if (WeaponDisp > 0 and CurWeaponDisp != WeaponDisp)
		{
			SetWeaponDisp(WeaponDisp);
		}

		if (WeaponMount > 0 and CurWeaponMount != WeaponMount)
		{
			SetWeaponMount(WeaponMount);
		}

		if (WeaponBattle > 0 and CurWeaponBattle != WeaponBattle)
		{
			SetWeaponBattle(WeaponBattle);
		}

		for (; TriggerFrame <= Frame; ++TriggerFrame)
		{
			if (Animation->GetFootEffectLeft(TriggerFrame) > 0)
			{
				PlayFoot(false);
			}

			if (Animation->GetFootEffectRight(TriggerFrame) > 0)
			{
				PlayFoot(true);
			}
		}
	}

	GfObjAcc GameObjAcc(GameModel->GetObjHandle());
	uint32 PartCount = GameObjAcc.GetPartCount();

	for (uint32 i = 0; i < PartCount; ++i)
	{
		const char* PartName = GameObjAcc.GetPartName(i);

		if (mm::String::IsEmpty(PartName))
		{
			continue;
		}

		int32 Disp = Animation->GetPartDisp(PartName, Frame);

		if (Disp == 1)
		{
			Chara->SetDispPart(PartName, true);
		}
		else if (Disp == 2)
		{
			Chara->SetDispPart(PartName, false);
		}
	}

	float NewElapsedFrame = mm::Math::Min(ElapsedFrame + InDeltaFrame, Animation->GetFrameCount() - 1);

	for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
	{
		WeaponAsm[i].Update(Flags.Test(event::CharaEvaPlayerFlag_WeaponAnimation) ? NewElapsedFrame - ElapsedFrame : InDeltaFrame);
	}

	ElapsedFrame = NewElapsedFrame;
}

void event::CharaEvaPlayer::Play(event::Chara* InChara, GfEventModel* InGameModel, event::CharaDynamicsUpdater* InDynamicsUpdater, const void* InBinEvaData, const void* InBinAnimData, bool bInObjControl, bool bInWeaponControl, const char* InPath, const mm::Vec3& InPosition)
{
	Stop();

	Flags.Clear();

	if (bInObjControl)
	{
		Flags.Set(event::CharaEvaPlayerFlag_ObjControl);
	}

	if (bInWeaponControl)
	{
		Flags.Set(event::CharaEvaPlayerFlag_WeaponControl);

		if (mm::String::Contains(InPath, "wp050101_l") or mm::String::Contains(InPath, "wp050101_r"))
		{
			Flags.Set(event::CharaEvaPlayerFlag_WeaponAsObj);
		}
	}

	Chara = InChara;
	GameModel = InGameModel;
	DynamicsUpdater = InDynamicsUpdater;
	BinAnimData = InBinAnimData;
	Position = InPosition;
	Animation = mm::New<event::RchaChara>(MM_TAG_ALLOC(event::Mem_System));
	Animation->Initialize(InBinEvaData);
	ElapsedFrame = 0.0f;
	TriggerFrame = 0;
}

void event::CharaEvaPlayer::Stop()
{
	if (Animation)
	{
		if (Flags.Test(event::CharaEvaPlayerFlag_WeaponControl) and Flags.Test(event::CharaEvaPlayerFlag_WeaponAnimation))
		{
			if (GameModel->GetType() == GfEventModelType_Weapon)
			{
				SetWeaponBattle(event::CharaWeaponCommand_Normal + 1);
			}

			Flags.Clear(event::CharaEvaPlayerFlag_WeaponAnimation);
		}

		Animation->Finalize();

		mm::SafeDelete(event::Mem_System, Animation);
	}

	for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
	{
		WeaponAsm[i].Update(1.0f);
		WeaponAsm[i].ResetSpeed();
	}

	Chara = nullptr;
	GameModel = nullptr;
	DynamicsUpdater = nullptr;
	BinAnimData = nullptr;
}

void event::CharaEvaPlayer::PlayTarget(bool bInEnable, const mm::Vec3& InTarget)
{
	if (Flags.Test(event::CharaEvaPlayerFlag_ObjControl))
	{
		Chara->SetTarget(event::TarAxis(event::TarAxisType_Pos, InTarget), bInEnable ? -1.0f : 0.0f, event::CharaTargetType_Warp, event::CharaAimType_Normal, -1.0f, -1.0f);

		bCurTarget = bInEnable;
		CurTarget = InTarget;
	}
}

void event::CharaEvaPlayer::PlayAction(event::CharaActionType InType)
{
	if (GfObj* GameObj = GetGameObj())
	{
		if (Flags.Test(event::CharaEvaPlayerFlag_ObjControl))
		{
			StopAction();

			if (InType == event::CharaActionType_None)
			{
				if (GfComEventAnim* EventAnimComponent = GameObj->GetEventAnimComponent())
				{
					EventAnimComponent->SetState("S_idle");
				}
			}
			else
			{
				const char* State = EVT_acttype_stat1(InType);

				if (GfComEventAnim* EventAnimComponent = GameObj->GetEventAnimComponent())
				{
					EventAnimComponent->SetState(State);
				}

				if (InType >= event::CharaActionType_Action_15 and InType <= event::CharaActionType_Battle)
				{
					GameModel->SetWeaponBattleState();
				}
			}

			CurActionType = InType;
		}
	}
}

void event::CharaEvaPlayer::StopAction()
{
	if (GfObj* GameObj = GetGameObj())
	{
		if (CurActionType)
		{
			if (GfComEventAnim* EventAnimComponent = GameObj->GetEventAnimComponent())
			{
				EventAnimComponent->SetState("S_idle");
			}

			if (CurActionType >= event::CharaActionType_Action_15 and CurActionType <= event::CharaActionType_Battle)
			{
				GameModel->SetWeaponFieldState();
			}

			CurActionType = event::CharaActionType_None;
		}
	}
}

void event::CharaEvaPlayer::PlayFoot(bool bInRight)
{
	if (GfObj* GameObj = GetGameObj())
	{
		if (GfComEffectCaster* EffectCasterComponent = GameObj->GetEffectCasterComponent())
		{
			GfMsgFxFootprintEvent FootprintEventMsg;

			FootprintEventMsg.bRight = bInRight;

			EffectCasterComponent->ReceiveMessage(EffectCasterComponent->GetObj(), FootprintEventMsg);
		}
	}
}

void event::CharaEvaPlayer::SetWeaponDisp(uint32 InValue)
{
	if (mm::OneOf(GameModel->GetType(), GfEventModelType_Driver, GfEventModelType_Blade))
	{
		for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
		{
			Chara->SetHideWeapon(event::CharaWeaponHideType_Anim, InValue > 1, i);
		}
	}

	CurWeaponDisp = InValue;
}

void event::CharaEvaPlayer::SetWeaponMount(uint32 InValue)
{
	if (mm::OneOf(GameModel->GetType(), GfEventModelType_Driver, GfEventModelType_Blade))
	{
		for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
		{
			WeaponAsm[i].Mount(GameModel, InValue > 1, i);
		}
	}

	CurWeaponMount = InValue;
}

void event::CharaEvaPlayer::SetWeaponBattle(uint32 InValue)
{
	if (mm::OneOf(GameModel->GetType(), GfEventModelType_Driver, GfEventModelType_Blade))
	{
		for (uint32 i = 0; i < GF_HAND_COUNT; ++i)
		{
			WeaponAsm[i].ExecCommand(GameModel, event::CharaWeaponCommand(InValue - 1), i, nullptr);
		}
	}
	else
	{
		WeaponAsm[GF_HAND_RIGHT].ExecCommand(GameModel, event::CharaWeaponCommand(InValue - 1), GF_HAND_RIGHT, nullptr);
	}

	CurWeaponBattle = InValue;
}

GfObj* event::CharaEvaPlayer::GetGameObj()
{
	if (GameModel)
	{
		return GfObjUtil::GetObj(GameModel->GetObjHandle());
	}

	return nullptr;
}
