#include "CharaCmdWalkPos.h"

#include "Chara.h"
#include "CharaUtil.h"
#include "SkipManager.h"

#include "gf/GfComPropertyEvent.h"
#include "gf/GfComTransform.h"
#include "gf/GfGameUtil.h"
#include "gf/GfObj.h"
#include "gf/GfObjUtil.h"

void event::CharaCmdWalkPos::ICmd_Finalize()
{
	if (mm::OneOf(State, event::CharaWalkPosState_Turn, event::CharaWalkPosState_Move))
	{
		if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
		{
			GfComPropertyEvent* PropertyEventComponent = GameObj->GetPropertyEventComponent();

			event::CharaUtil::SetState(GameObj, "S_idle");

			if (State == event::CharaWalkPosState_Turn)
			{
				GfGameUtil::DisposeTurnCmd(GameObjHandle);
			}

			DynamicsUpdater->ResetMovement(0);

			if (ViewIndex == 0)
			{
				event::CharaUtil::SetGravity(GameObjHandle, true);
			}

			event::CharaUtil::SetVariable(GameObj, "V_speed", 0.0f);

			if (PropertyEventComponent)
			{
				PropertyEventComponent->SetMoveSpeed(0.0f);
			}

			IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Walk);
		}
	}

	State = event::CharaWalkPosState_None;
}

event::CmdResult event::CharaCmdWalkPos::ICmd_Update(const event::CmdUpdateParams& InUpdateParams)
{
	GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle);

	if (not GameObj)
	{
		return event::CmdResult_Done;
	}

	event::Chara* Chara = InUpdateParams.Params.Args[0].GetPtr<event::Chara>();
	float X = InUpdateParams.Params.Args[1].GetFloat();
	float Y = InUpdateParams.Params.Args[2].GetFloat();
	float Z = InUpdateParams.Params.Args[3].GetFloat();
	event::CharaWalkType Type = (event::CharaWalkType)InUpdateParams.Params.Args[4].GetInt();
	bool bAlignToGround = InUpdateParams.Params.Args[5].GetBool();
	float RenderDeltaFrame = Chara->GetFrameInfo().RenderDeltaFrame;
	mm::Vec3 PositionTo(X, Y, Z);
	GfComTransform* TransformComponent = GameObj->GetTransformComponent();
	GfComPropertyEvent* PropertyEventComponent = GameObj->GetPropertyEventComponent();
	float Yaw = mm::Quat::ToRollPitchYaw(TransformComponent->GetRotation()).Y;
	float Height = TransformComponent->GetPosition().Y;

	if (Type == event::CharaWalkType_Warp)
	{
		if (bAlignToGround)
		{
			event::CharaUtil::SnapHeightToGround(PositionTo, nullptr);
		}

		Chara->SetPosition(PositionTo);

		DynamicsUpdater->ResetMovement(0);

		if (ViewIndex == 0)
		{
			event::CharaUtil::SetGravity(GameObjHandle, true);
		}

		IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Main);
		IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Walk);

		return event::CmdResult_Done;
	}

	if (event::SkipManager::Get().IsSkip())
	{
		State = event::CharaWalkPosState_None;

		DynamicsUpdater->ResetMovement(0);

		if (ViewIndex == 0)
		{
			event::CharaUtil::SetGravity(GameObjHandle, true);
		}

		IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Main);
		IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Walk);

		mm::Vec3 Displacement = PositionTo - Chara->GetPosition();
		mm::Vec3 Rotation = mm::Vec3(0.0f, mm::Math::ATan2(Displacement.X, Displacement.Z), 0.0f);

		Chara->SetRotation(Rotation);

		if (bAlignToGround)
		{
			event::CharaUtil::SnapHeightToGround(PositionTo, nullptr);
		}

		Chara->SetPosition(PositionTo);

		event::CharaUtil::SetState(GameObj, "S_idle");

		return event::CmdResult_Done;
	}

	if (InUpdateParams.IterIndex == 0)
	{
		if (ViewIndex == 0)
		{
			event::CharaUtil::SetGravity(GameObjHandle, true);
		}

		IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Main);
		IkUpdater->SetFootEnable(false, event::CharaIkUpdaterFootType_Walk);

		State = event::CharaWalkPosState_TurnStart;
	}

	if (State == event::CharaWalkPosState_TurnStart)
	{
		mm::Vec3 Displacement = PositionTo - Chara->GetPosition();
		mm::Vec3 Rotation = mm::Vec3(0.0f, mm::Math::ATan2(Displacement.X, Displacement.Z), 0.0f);

		if (mm::OneOf(Type, event::CharaWalkType_WalkEnd, event::CharaWalkType_RunEnd) or not event::CharaUtil::IsNeedTurn(Yaw, Rotation.Y))
		{
			Chara->SetRotation(Rotation);

			State = event::CharaWalkPosState_MoveStart;
		}
		else if (Chara->IsTurnable())
		{
			GfGameUtil::ExecTurnCmd(GameObjHandle, Rotation.Y, 1.0f, 0.0f, 0.25f);

			State = event::CharaWalkPosState_Turn;
		}
	}

	if (State == event::CharaWalkPosState_Turn)
	{
		if (GfGameUtil::IsTurnEnd(GameObjHandle))
		{
			State = event::CharaWalkPosState_MoveStart;
		}
	}

	if (State == event::CharaWalkPosState_MoveStart)
	{
		WalkCalculator.Setup(Type, Chara->GetPosition(), PositionTo);

		switch (Type)
		{
			case event::CharaWalkType_Walk:
			case event::CharaWalkType_Run:
			case event::CharaWalkType_WalkStart:
			case event::CharaWalkType_RunStart:
			case event::CharaWalkType_WalkSync:
			case event::CharaWalkType_RunSync:
			{
				event::CharaUtil::ExecCommand(GameObj, "C_move", "S_move", "S_move");

				break;
			}
			case event::CharaWalkType_WalkEnd:
			case event::CharaWalkType_RunEnd:
			{
				event::CharaUtil::SetState(GameObj, "S_move");

				break;
			}
		}

		Flags.Set(event::CharaWalkPosFlag_Animation);
		MoveStartPosition = Chara->GetPosition();
		State = event::CharaWalkPosState_Move;
	}

	if (State == event::CharaWalkPosState_Move)
	{
		WalkCalculator.Update(RenderDeltaFrame);

		mm::Vec3 Position = WalkCalculator.GetPosition();

		if (bAlignToGround)
		{
			event::CharaUtil::SnapHeightToGround(Position, &MoveStartPosition);

			if (InUpdateParams.IterIndex != 0)
			{
				switch (Type)
				{
					case event::CharaWalkType_Walk:
					case event::CharaWalkType_WalkStart:
					case event::CharaWalkType_WalkEnd:
					case event::CharaWalkType_WalkSync:
					{
						Position.Y = Height + ((Position.Y - Height) * mm::Math::RateAlpha(0.25f, RenderDeltaFrame));

						break;
					}
				}
			}
		}

		Chara->SetPosition(Position);

		float MoveSpeed = mm::Math::MpsToKmph(WalkCalculator.GetSpeed()) * ml::FRAME_RATE;

		event::CharaUtil::SetVariable(GameObj, "V_speed", MoveSpeed);

		if (PropertyEventComponent)
		{
			PropertyEventComponent->SetMoveSpeed(MoveSpeed);
		}

		if (WalkCalculator.GetTime() > (WalkCalculator.GetDuration() - 5.0f))
		{
			switch (Type)
			{
				case event::CharaWalkType_Walk:
				case event::CharaWalkType_Run:
				case event::CharaWalkType_WalkEnd:
				case event::CharaWalkType_RunEnd:
				case event::CharaWalkType_WalkSync:
				case event::CharaWalkType_RunSync:
				{
					if (Flags.Test(event::CharaWalkPosFlag_Animation))
					{
						event::CharaUtil::ExecCommand(GameObj, "C_idle");

						Flags.Clear(event::CharaWalkPosFlag_Animation);
					}

					break;
				}
			}
		}

		if (WalkCalculator.IsEnd())
		{
			Chara->SetPosition(Position);

			WalkCalculator.Clear();

			switch (Type)
			{
				case event::CharaWalkType_Walk:
				case event::CharaWalkType_Run:
				case event::CharaWalkType_WalkEnd:
				case event::CharaWalkType_RunEnd:
				case event::CharaWalkType_WalkSync:
				case event::CharaWalkType_RunSync:
				{
					if (Flags.Test(event::CharaWalkPosFlag_Animation))
					{
						event::CharaUtil::ExecCommand(GameObj, "C_idle");

						Flags.Clear(event::CharaWalkPosFlag_Animation);
					}
					else
					{
						event::CharaUtil::SetState(GameObj, "S_idle");
					}

					break;
				}
				case event::CharaWalkType_WalkStart:
				case event::CharaWalkType_RunStart:
				{
					event::CharaUtil::SetState(GameObj, "S_idle");

					break;
				}
			}

			event::CharaUtil::SetVariable(GameObj, "V_speed", 0.0f);

			if (PropertyEventComponent)
			{
				PropertyEventComponent->SetMoveSpeed(0.0f);
			}

			IkUpdater->SetFootEnable(true, event::CharaIkUpdaterFootType_Walk);

			State = event::CharaWalkPosState_Idle;
		}
	}

	if (State == event::CharaWalkPosState_Idle)
	{
		State = event::CharaWalkPosState_None;

		return event::CmdResult_Done;
	}

	return event::CmdResult_Stop;
}

void event::CharaCmdWalkPos::Setup(GfObjHandle InGameObjHandle, uint8 InViewIndex, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater)
{
	GameObjHandle = InGameObjHandle;
	ViewIndex = InViewIndex;
	IkUpdater = InIkUpdater;
	DynamicsUpdater = InDynamicsUpdater;
}
