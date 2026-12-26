#include "Scheduler.h"

#include "Manager.h"
#include "ObjectCharacter.h"
#include "ObjectManager.h"

#include "gf/GfComAsm.h"
#include "gf/GfComTransform.h"
#include "gf/GfGameParty.h"
#include "gf/GfGameUtil.h"
#include "gf/GfInfo.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfPauseManager.h"

event::Scheduler::Scheduler(GfObjHandle InGameObjHandle, uint32 InTurnType)
	: Item(InGameObjHandle)
{
	TurnType = InTurnType;
	GameObjHandle = InGameObjHandle;

	GfObjAcc GameObjAcc(InGameObjHandle);

	GameObjId = GameObjAcc.GetId();

	for (uint32 i = 0; i < event::ScheduleOrder_COUNT; ++i)
	{
		UpdateFuncs[i] = &event::Scheduler::SeqStandby;
	}

	Setup();
}

event::Scheduler::Scheduler(event::Scheduler* InScheduler, uint32 InTurnType)
	: Item(InScheduler->GameObjHandle)
{
	UseFlags = InScheduler->UseFlags;
	TurnType = InTurnType;
	GameObjHandle = InScheduler->GameObjHandle;
	GameObjId = InScheduler->GameObjId;

	for (uint32 i = 0; i < event::ScheduleOrder_COUNT; ++i)
	{
		UpdateFuncs[i] = &event::Scheduler::SeqStandby;
	}

	Setup();
}

event::Scheduler::~Scheduler()
{
	Item.Clear();
}

void event::Scheduler::Setup()
{
	UseFlags.Clear();

	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		if (GameObj->GetType() == GfObjType_Driver)
		{
			UseFlags.Set(event::ScheduleUseFlag_Look);
			UseFlags.Set(event::ScheduleUseFlag_LookReset);
		}
		else if (GameObj->GetType() == GfObjType_Npc)
		{
			switch (TurnType)
			{
				case 0:
				{
					UseFlags.Set(event::ScheduleUseFlag_Look);
					UseFlags.Set(event::ScheduleUseFlag_LookReset);
					UseFlags.Set(event::ScheduleUseFlag_Turn);
					UseFlags.Set(event::ScheduleUseFlag_TurnReset);

					if (Item.HasItem())
					{
						UseFlags.Set(event::ScheduleUseFlag_ItemFade);
						UseFlags.Set(event::ScheduleUseFlag_ItemFadeReset);
					}

					break;
				}
				case 1:
				{
					UseFlags.Set(event::ScheduleUseFlag_Look);
					UseFlags.Set(event::ScheduleUseFlag_LookReset);
					AimType = event::CharaAimType_Neck;

					break;
				}
				case 2:
				{
					UseFlags.Set(event::ScheduleUseFlag_Look);
					UseFlags.Set(event::ScheduleUseFlag_LookReset);
					UseFlags.Set(event::ScheduleUseFlag_Turn);
					UseFlags.Set(event::ScheduleUseFlag_TurnReset);

					break;
				}
			}
		}
	}
}

void event::Scheduler::Update()
{
	if (GfObj* GameObj = GfObjUtil::GetObj(GameObjHandle))
	{
		for (uint32 i = 0; i < event::ScheduleOrder_COUNT; ++i)
		{
			while (UpdateFuncs[i])
			{
				mm::MemberFunction<void (event::Scheduler::*)(GfObj*)> PrevUpdateFunc = UpdateFuncs[i];

				UpdateFuncs[i].Invoke(this, GameObj);

				if (UpdateFuncs[i] == PrevUpdateFunc)
				{
					break;
				}
			}
		}

		Item.Update();
	}
	else
	{
		for (uint32 i = 0; i < event::ScheduleOrder_COUNT; ++i)
		{
			UpdateFuncs[i] = nullptr;
		}
	}
}

void event::Scheduler::Play(event::ScheduleOrder InOrder)
{
	if (GfObjUtil::GetObj(GameObjHandle))
	{
		switch (InOrder)
		{
			case event::ScheduleOrder_Enter:
			{
				if (UpdateFuncs[event::ScheduleOrder_Leave] == &event::Scheduler::SeqStandby)
				{
					UpdateFuncs[event::ScheduleOrder_Enter] = &event::Scheduler::SeqFieldToEvent;
				}

				break;
			}
			case event::ScheduleOrder_Idle:
			{
				if (UpdateFuncs[event::ScheduleOrder_Leave] == &event::Scheduler::SeqStandby)
				{
					UpdateFuncs[event::ScheduleOrder_Idle] = &event::Scheduler::SeqEventToIdle;
				}

				break;
			}
			case event::ScheduleOrder_Leave:
			{
				UpdateFuncs[event::ScheduleOrder_Enter] = nullptr;
				UpdateFuncs[event::ScheduleOrder_Idle] = nullptr;
				UpdateFuncs[event::ScheduleOrder_Leave] = &event::Scheduler::SeqEventToField;

				break;
			}
		}
	}
}

void event::Scheduler::SetUse(event::ScheduleUseFlag InFlag, bool bInEnable)
{
	UseFlags.Set(InFlag, bInEnable);
}

void event::Scheduler::SeqStandby(GfObj* InGameObj)
{
}

void event::Scheduler::SeqFieldToEvent(GfObj* InGameObj)
{
	if (UseFlags.Test(event::ScheduleUseFlag_ItemFade))
	{
		Item.FadeOut();
	}

	if (InGameObj->GetType() == GfObjType_Driver)
	{
		UpdateFuncs[event::ScheduleOrder_Enter] = nullptr;
	}
	else
	{
		UpdateFuncs[event::ScheduleOrder_Enter] = &event::Scheduler::SeqMotionEnd;
	}
}

void event::Scheduler::SeqMotionEnd(GfObj* InGameObj)
{
	UpdateFuncs[event::ScheduleOrder_Enter] = &event::Scheduler::SeqMotionEndLoop;
}

void event::Scheduler::SeqMotionEndLoop(GfObj* InGameObj)
{
	UpdateFuncs[event::ScheduleOrder_Enter] = &event::Scheduler::SeqTurn;
}

void event::Scheduler::SeqTurn(GfObj* InGameObj)
{
	if (not GfPauseManager::IsPause(GfPauseFlag_Play))
	{
		if (UseFlags.Test(event::ScheduleUseFlag_Turn))
		{
			GfObj* TargetGameObj = GfObjUtil::GetObj(GfGameParty::GetLeader());

			GfGameUtil::ExecTurnCmd(GameObjHandle, CalcTurnRotation(InGameObj, TargetGameObj), 1.0f, mm::Math::DegToRad(45.0f), 0.0f);
		}

		UpdateFuncs[event::ScheduleOrder_Enter] = &event::Scheduler::SeqTurnLoop;
	}
}

void event::Scheduler::SeqTurnLoop(GfObj* InGameObj)
{
	if (not UseFlags.Test(event::ScheduleUseFlag_Turn) or GfGameUtil::IsTurnEnd(GameObjHandle))
	{
		UpdateFuncs[event::ScheduleOrder_Enter] = nullptr;
	}
}

void event::Scheduler::SeqEventToIdle(GfObj* InGameObj)
{
	Flags.Set(event::SchedulerFlag_Look);

	UpdateFuncs[event::ScheduleOrder_Idle] = &event::Scheduler::SeqLook;
}

void event::Scheduler::SeqLook(GfObj* InGameObj)
{
	if (UseFlags.Test(event::ScheduleUseFlag_Look))
	{
		GfObj* TargetGameObj = nullptr;

		if (InGameObj->GetType() == GfObjType_Driver)
		{
			TargetGameObj = GfObjUtil::GetObj(event::Manager::Get().GetTalkNpcObjHandle());
		}
		else if (InGameObj->GetType() == GfObjType_Npc)
		{
			TargetGameObj = GfObjUtil::GetObj(GfGameParty::GetLeader());
		}

		if (TargetGameObj)
		{
			if (Flags.Test(event::SchedulerFlag_Look))
			{
				LookTo(true, InGameObj, TargetGameObj, AimType);

				Flags.Clear(event::SchedulerFlag_Look);
			}
		}
	}
	else
	{
		UpdateFuncs[event::ScheduleOrder_Idle] = nullptr;
	}
}

void event::Scheduler::SeqEventToField(GfObj* InGameObj)
{
	if (UseFlags.Test(event::ScheduleUseFlag_LookReset))
	{
		LookTo(false, InGameObj, nullptr, event::CharaAimType_Normal);
	}

	UpdateFuncs[event::ScheduleOrder_Leave] = &event::Scheduler::SeqReturn;
}

void event::Scheduler::SeqReturn(GfObj* InGameObj)
{
	if (UseFlags.Test(event::ScheduleUseFlag_TurnReset))
	{
		MotionLoopRemaining = 360.0f;
	}

	UpdateFuncs[event::ScheduleOrder_Leave] = &event::Scheduler::SeqReturnLoop;
}

void event::Scheduler::SeqReturnLoop(GfObj* InGameObj)
{
	UpdateFuncs[event::ScheduleOrder_Leave] = &event::Scheduler::SeqMotion;
}

void event::Scheduler::SeqMotion(GfObj* InGameObj)
{
	UpdateFuncs[event::ScheduleOrder_Leave] = &event::Scheduler::SeqMotionLoop;
}

void event::Scheduler::SeqMotionLoop(GfObj* InGameObj)
{
	if (UseFlags.Test(event::ScheduleUseFlag_ItemFadeReset))
	{
		MotionLoopRemaining -= ml::TimeToFrame(GfInfo::GetFrameTime());

		if (MotionLoopRemaining >= 0.0f)
		{
			if (GfComAsm* AsmComponent = InGameObj->GetAsmComponent())
			{
				if (not AsmComponent->IsLoop() or mm::String::Equals(AsmComponent->GetState(), "S_idle"))
				{
					return;
				}
			}
		}
	}

	UpdateFuncs[event::ScheduleOrder_Leave] = &event::Scheduler::SeqItem;
}

void event::Scheduler::SeqItem(GfObj* InGameObj)
{
	if (UseFlags.Test(event::ScheduleUseFlag_ItemFadeReset))
	{
		Item.FadeIn();
	}

	UpdateFuncs[event::ScheduleOrder_Leave] = &event::Scheduler::SeqItemLoop;
}

void event::Scheduler::SeqItemLoop(GfObj* InGameObj)
{
	if (UseFlags.Test(event::ScheduleUseFlag_ItemFadeReset))
	{
		if (Item.IsFade())
		{
			return;
		}
	}

	UpdateFuncs[event::ScheduleOrder_Leave] = nullptr;
}

float event::Scheduler::CalcTurnRotation(GfObj* InGameObj, GfObj* InTargetGameObj)
{
	mm::Vec3 Pos = InGameObj->GetTransformComponent()->GetPosition();
	mm::Vec3 TargetPos = InTargetGameObj->GetTransformComponent()->GetPosition();
	mm::Vec3 Vector = Pos - TargetPos;

	return -mm::Math::ATan2(Vector.X, -Vector.Z);
}

void event::Scheduler::LookTo(bool bInEnable, GfObj* InGameObj, GfObj* InTargetGameObj, event::CharaAimType InAimType)
{
	if (event::ObjectCharacter* CharacterObject = event::ObjectManager::Get().SearchCharacterByHandle(InGameObj->GetObjHandle()))
	{
		if (bInEnable)
		{
			mm::Vec3 TargetPos = InTargetGameObj->GetTransformComponent()->GetPosition() + mm::Vec3(0.0f, 1.5f, 0.0f);
			GfObjAcc TargetObjAcc(InTargetGameObj);
			fw::Transform TargetHeadTransform;

			if (TargetObjAcc.GetBoneTransformByName(TargetHeadTransform, "JU_head"))
			{
				TargetPos = TargetHeadTransform.Position;
			}

			CharacterObject->SetTarget(event::TarAxis(event::TarAxisType_Pos, TargetPos), -1.0f, event::CharaTargetType_Linear, InAimType, -1.0f, -1.0f);
		}
		else
		{
			CharacterObject->ResetTarget();
		}
	}
}

GfObjHandle event::Scheduler::GetGameObjHandle() const
{
	return GameObjHandle;
}

bool event::Scheduler::IsDestroy() const
{
	return not UpdateFuncs[event::ScheduleOrder_Leave];
}

bool event::Scheduler::IsPlay(event::ScheduleOrder InOrder) const
{
	return UpdateFuncs[InOrder] != nullptr;
}
