#include "AccActObj.h"

#include "ObjActDef.h"

layer::AccActObj::AccActObj(layer::Obj* InObj)
{
	MM_ASSERT(InObj->GetType() == layer::Type_Def);

	ActObj = mm::BaseCast<layer::ObjActDef>(InObj);
}

bool layer::AccActObj::StartAction(const char* InName)
{
	if (not ActObj->IsActionData())
	{
		return false;
	}

	for (uint32 i = 0; i < ActObj->GetActionCount(); ++i)
	{
		if (mm::String::Equals(ActObj->GetActionName(i), InName))
		{
			ActObj->StartAction(i);

			return true;
		}
	}

	return false;
}

bool layer::AccActObj::StartAction(uint32 InIndex)
{
	if (not ActObj->IsActionData())
	{
		return false;
	}

	if (InIndex >= ActObj->GetActionCount())
	{
		return false;
	}

	ActObj->StartAction(InIndex);

	return true;
}

bool layer::AccActObj::StartActionID(uint32 InID)
{
	if (not ActObj->IsActionData())
	{
		return false;
	}

	for (uint32 i = 0; i < ActObj->GetActionCount(); ++i)
	{
		if (ActObj->GetActionID(i) == InID)
		{
			ActObj->StartAction(i);

			return true;
		}
	}

	return false;
}

void layer::AccActObj::StopAction()
{
	if (not ActObj->IsActionData())
	{
		return;
	}

	ActObj->EndAction();
}

void layer::AccActObj::SetActionTime(float InTime)
{
	return ActObj->SetActionElapsedTime(InTime);
}

const char* layer::AccActObj::GetActionName(uint32 InIndex) const
{
	return ActObj->GetActionName(InIndex);
}

uint32 layer::AccActObj::GetActionCount() const
{
	if (not ActObj->IsActionData())
	{
		return 0;
	}

	return ActObj->GetActionCount();
}

uint32 layer::AccActObj::GetRunningActionIndex() const
{
	return ActObj->GetActionIndex();
}

float layer::AccActObj::GetRunningActionTime() const
{
	return ActObj->GetActionElapsedTime();
}

float layer::AccActObj::GetActionDuration(uint32 InIndex) const
{
	if (not ActObj->IsActionData())
	{
		return 0.0f;
	}

	if (InIndex >= ActObj->GetActionCount())
	{
		return 0.0f;
	}

	return ActObj->GetActionDuration(InIndex);
}

bool layer::AccActObj::IsActionData() const
{
	return ActObj->IsActionData();
}

bool layer::AccActObj::IsRunning() const
{
	return ActObj->IsRunning();
}
