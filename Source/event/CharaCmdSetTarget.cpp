#include "CharaCmdSetTarget.h"

#include "AttachActor.h"
#include "Chara.h"
#include "CharaTargetUtil.h"
#include "SkipManager.h"
#include "TarAxis.h"

#include "gf/GfObjUtil.h"

void event::CharaCmdSetTarget::ICmd_Finalize()
{
	if (Flags.Test(event::CharaSetTargetFlag_Play))
	{
		Idle();

		Flags.Clear(event::CharaSetTargetFlag_Play);
	}
}

event::CmdResult event::CharaCmdSetTarget::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	if (not GfObjUtil::GetObj(GameObjHandle))
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float DeltaFrame = Chara->GetFrameInfo().DeltaFrame;

	if (InUpdateParams.IterIndex == 0)
	{
		event::TarAxisType AxisType = (event::TarAxisType)InUpdateParams.Params.Args[1].GetInt();
		float X = InUpdateParams.Params.Args[2].GetFloat();
		float Y = InUpdateParams.Params.Args[3].GetFloat();
		float Z = InUpdateParams.Params.Args[4].GetFloat();

		TarAxis = event::TarAxis(AxisType, X, Y, Z);
		Type = (event::CharaTargetType)InUpdateParams.Params.Args[6].GetInt();
		AimType = (event::CharaAimType)InUpdateParams.Params.Args[7].GetInt();
		Life = InUpdateParams.Params.Args[5].GetFloat();
		BlendInDuration = InUpdateParams.Params.Args[8].GetFloat();
		BlendOutDuration = InUpdateParams.Params.Args[9].GetFloat();

		if (BlendInDuration < 0.0f)
		{
			BlendInDuration = 15.0f;
		}

		if (BlendOutDuration < 0.0f)
		{
			BlendOutDuration = 15.0f;
		}

		bool bLinear = Type == event::CharaTargetType_Linear and not event::SkipManager::Get().IsSkip();

		switch (AimType)
		{
			case event::CharaAimType_Normal:
			{
				TargetPlayer->SetEnable(true, bLinear ? BlendInDuration : 0.0f, false);
				TargetMotionPlayer->SetEnable(false, 0.0f, false);

				break;
			}
			case event::CharaAimType_Neck:
			{
				TargetPlayer->SetEnable(true, bLinear ? BlendInDuration : 0.0f, true);
				TargetMotionPlayer->SetEnable(false, 0.0f, false);

				break;
			}
			case event::CharaAimType_NormalMotion:
			{
				TargetPlayer->SetEnable(false, 0.0f, false);
				TargetMotionPlayer->SetEnable(true, bLinear ? BlendInDuration : 0.0f, false);

				break;
			}
			case event::CharaAimType_NeckMotion:
			{
				TargetPlayer->SetEnable(false, 0.0f, false);
				TargetMotionPlayer->SetEnable(true, bLinear ? BlendInDuration : 0.0f, true);

				break;
			}
		}

		if (not bLinear)
		{
			DynamicsUpdater->ResetMovement(0);
		}

		Flags.Set(event::CharaSetTargetFlag_Play);

		if (Life >= 0.0f)
		{
			Flags.Set(event::CharaSetTargetFlag_Duration);
		}
		else
		{
			Flags.Clear(event::CharaSetTargetFlag_Duration);
		}
	}

	TargetPosition = TarAxis.CalcTar(EyePosition);

	mm::Mat44 HeadBoneMatrix;
	mm::Vec3 WaistTarget = TargetPosition;
	mm::Vec2 LensTarget = mm::Vec2::Zero;

	if (AttachActor and AttachActor->GetBoneMatrixGlobal(HeadBoneMatrix, "JU_head"))
	{
		EyePosition = mm::Mat44::GetTranslation(HeadBoneMatrix);

		if (not mm::Vec3::IsNearlyEqual(EyePosition, TargetPosition))
		{
			mm::Vec3 TargetVector = TargetPosition - EyePosition;
			float TargetDistance = mm::Vec3::Length(TargetVector);
			mm::Vec3 WaistVector = mm::Mat44::TransformDir(mm::Mat44::Yaw(Chara->GetRotation().Y), mm::Vec3::UnitZ * TargetDistance);
			mm::Vec3 EyeVector = mm::Mat44::TransformDir(HeadBoneMatrix, EyeDirection * TargetDistance);

			WaistTarget = event::CharaTargetUtil::CalcWaistTarget(WaistVector, TargetVector, TargetPosition, EyePosition);
			LensTarget = event::CharaTargetUtil::CalcLensTarget(mm::Vec3(EyeVector.X, WaistTarget.Y - EyePosition.Y, EyeVector.Z), TargetVector);
		}
	}

	TargetPlayer->SetTargetPosition(WaistTarget);
	TargetMotionPlayer->SetTargetPosition(WaistTarget);
	LensPlayer->SetAutoTarget(LensTarget, (Type == event::CharaTargetType_Warp) and InUpdateParams.IterIndex == 0);

	if (Flags.Test(event::CharaSetTargetFlag_Duration))
	{
		Life -= DeltaFrame;

		if (Life < 0.0f)
		{
			Idle();

			Flags.Clear(event::CharaSetTargetFlag_Play);

			return event::CmdResult_Done;
		}
	}

	return event::CmdResult_Continue;
}

void event::CharaCmdSetTarget::Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater, event::CharaTargetPlayer* InTargetPlayer, event::CharaTargetMotionPlayer* InTargetMotionPlayer, event::CharaLensPlayer* InLensPlayer, event::AttachActor* InAttachActor)
{
	GameObjHandle = InGameObjHandle;
	DynamicsUpdater = InDynamicsUpdater;
	TargetPlayer = InTargetPlayer;
	TargetMotionPlayer = InTargetMotionPlayer;
	LensPlayer = InLensPlayer;
	AttachActor = InAttachActor;
	EyeDirection = event::CharaTargetUtil::GetDefaultEyeVector(InGameObjHandle);
}

void event::CharaCmdSetTarget::Cleanup()
{
	GameObjHandle = GfObjHandle();
	DynamicsUpdater = nullptr;
	TargetPlayer = nullptr;
	TargetMotionPlayer = nullptr;
	LensPlayer = nullptr;
	AttachActor = nullptr;
	EyeDirection = mm::Vec3::UnitY;
}

void event::CharaCmdSetTarget::Idle()
{
	if (not GfObjUtil::GetObj(GameObjHandle))
	{
		return;
	}

	bool bLinear = Type == event::CharaTargetType_Linear and not event::SkipManager::Get().IsSkip();

	if (bLinear)
	{
		TargetPlayer->SetEnable(false, BlendOutDuration, false);
		TargetMotionPlayer->SetEnable(false, BlendOutDuration, false);
		LensPlayer->SetAutoTarget(mm::Vec2::Zero, false);
	}
	else
	{
		TargetPlayer->SetEnable(false, 0.0f, false);
		TargetMotionPlayer->SetEnable(false, 0.0f, false);
		LensPlayer->SetAutoTarget(mm::Vec2::Zero, Type == event::CharaTargetType_Warp);
		DynamicsUpdater->ResetMovement(0);
	}
}

void event::CharaCmdSetTarget::SetEyePosition(const mm::Vec3& InPosition)
{
	EyePosition = InPosition;
}

const mm::Vec3& event::CharaCmdSetTarget::GetPosition() const
{
	return TargetPosition;
}
