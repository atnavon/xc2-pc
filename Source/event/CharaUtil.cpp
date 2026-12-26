#include "CharaUtil.h"

#include "CharaManager.h"
#include "SkipManager.h"

#include "fw/ColiQuery.h"

#include "gf/GfAnimCommon.h"
#include "gf/GfComAsm.h"
#include "gf/GfComEventAnim.h"
#include "gf/GfObj.h"
#include "gf/GfObjAcc.h"

bool event::CharaUtil::HasAsm(GfObj* InGameObj)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->IsAsm();
	}

	return false;
}

bool event::CharaUtil::SetState(GfObj* InGameObj, const char* InState)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->SetState(InState);
	}

	return false;
}

const char* event::CharaUtil::GetState(GfObj* InGameObj)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->GetState();
	}

	if (GfComAsm* AsmComponent = InGameObj->GetAsmComponent())
	{
		return AsmComponent->GetState();
	}

	return "";
}

bool event::CharaUtil::CheckState(GfObj* InGameObj, const char* InState)
{
	const char* State = GetState(InGameObj);

	if (not State)
	{
		return false;
	}

	return mm::String::Equals(State, InState);
}

bool event::CharaUtil::CheckStates(GfObj* InGameObj, const char* InState1, const char* InState2)
{
	const char* State = GetState(InGameObj);

	if (not State)
	{
		return false;
	}

	return mm::String::Equals(State, InState1) or mm::String::Equals(State, InState2);
}

bool event::CharaUtil::CheckStateSeries(GfObj* InGameObj, const char* InState)
{
	const char* State = GetState(InGameObj);

	if (not State)
	{
		return false;
	}

	return mm::String::Contains(State, InState);
}

bool event::CharaUtil::EaseIn(GfObj* InGameObj, const char* InState, GfAnimLayer InAnimLayer)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->EaseIn(InState, InAnimLayer);
	}

	return false;
}

bool event::CharaUtil::EaseOut(GfObj* InGameObj, const char* InState, GfAnimLayer InAnimLayer)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->EaseOut(InState, InAnimLayer);
	}

	return false;
}

bool event::CharaUtil::SetEaseSpeed(GfObj* InGameObj, const char* InState, float InSpeed, GfAnimLayer InAnimLayer)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->SetEaseSpeed(InState, InSpeed, InAnimLayer);
	}

	return false;
}

bool event::CharaUtil::SetEaseWeight(GfObj* InGameObj, const char* InState, float InWeight, GfAnimLayer InAnimLayer)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->SetEaseWeight(InState, InWeight, InAnimLayer);
	}

	return false;
}

bool event::CharaUtil::ExecCommand(GfObj* InGameObj, const char* InCommand)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->ExecCommand(InCommand);
	}

	return false;
}

void event::CharaUtil::ExecCommand(GfObj* InGameObj, const char* InCommand, const char* InFallbackState, const char* InExpectedState)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		EventAnimComponent->ExecCommand(InCommand);

		const char* State = EventAnimComponent->GetState();

		if (not State)
		{
			State = "";
		}

		if (not mm::String::Equals(State, InExpectedState))
		{
			EventAnimComponent->SetState(InFallbackState);
		}
	}
}

bool event::CharaUtil::SetVariable(GfObj* InGameObj, const char* InVariable, float InValue)
{
	if (GfComEventAnim* EventAnimComponent = InGameObj->GetEventAnimComponent())
	{
		return EventAnimComponent->SetVariableFloat(InVariable, InValue);
	}

	return false;
}

bool event::CharaUtil::IsActionBusy(GfObj* InGameObj)
{
	if (event::SkipManager::Get().IsSkip())
	{
		return false;
	}

	if (not event::CharaManager::Get().IsSeamlessAction())
	{
		return false;
	}

	return not CheckStateSeries(InGameObj, "S_idle");
}

bool event::CharaUtil::IsNeedTurn(float InYaw, float InYawTo)
{
	return mm::Math::Abs(InYawTo - mm::Math::NormalizeRotation(InYaw, InYawTo)) > mm::Math::DegToRad(25.0f);
}

void event::CharaUtil::SetGravity(GfObjHandle InGameObjHandle, bool bInEnable)
{
	if (event::SkipManager::Get().IsSkipFast())
	{
		return;
	}

	GfObjAcc GameObjAcc(InGameObjHandle);

	GameObjAcc.SetCollisionGround(bInEnable);
}

void event::CharaUtil::SnapHeightToGround(mm::Vec3& InOutPosition, const mm::Vec3* InRefPosition)
{
	mm::Vec3 StartPos = InOutPosition;
	float Range = 1.0f;

	if (InRefPosition and InOutPosition.Y < InRefPosition->Y)
	{
		Range += (InRefPosition->Y - InOutPosition.Y);
	}

	StartPos.Y += Range;
	Range += 5.0f;

	for (uint32 i = 0; i < 3; ++i)
	{
		mm::Vec3 SnapPos;

		if (fw::ColiQuery::GetSnapPos(SnapPos, StartPos, Range))
		{
			InOutPosition = SnapPos;

			return;
		}

		StartPos.Y += 0.5f;
		Range += 0.5f;
	}
}
