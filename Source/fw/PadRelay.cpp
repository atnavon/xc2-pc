#include "PadRelay.h"

#include "PadManager.h"
#include "PadResEvent.h"

fw::PadRelay::PadRelay()
{
}

fw::PadRelay::~PadRelay()
{
}

void fw::PadRelay::Update()
{
	fw::PadResEventManager* PadResEventManager = fw::PadResEventManager::GetPtr();

	if (not PadResEventManager)
	{
		return;
	}

	const fw::PadResEvent* PadResEvent = PadResEventManager->GetResource(ResourceIndex);

	if (not PadResEvent)
	{
		return;
	}

	for (const fw::PadResEventActionInfo& ActionInfo : PadResEvent->GetActionInfos())
	{
		bool bInvokeAction = false;

		for (const fw::PadResEventAction& Action : ActionInfo.Actions)
		{
			if (CheckAction(Action))
			{
				bInvokeAction = true;

				break;
			}
		}

		if (bInvokeAction)
		{
			InvokeAction(ActionInfo);
		}
	}

	for (const fw::PadResEventAxisInfo& AxisInfo : PadResEvent->GetAxisInfos())
	{
		InvokeAxis(AxisInfo);
	}
}

void fw::PadRelay::Bind(uint32 InResourceIndex, mm::MemHandle InMemHandle)
{
	ResourceIndex = InResourceIndex;

	ActionBindings.Initialize(InMemHandle);
	AxisBindings.Initialize(InMemHandle);
}

void fw::PadRelay::Unbind()
{
	ActionBindings.Finalize();
	AxisBindings.Finalize();

	ResourceIndex = NO_INDEX;
}

void fw::PadRelay::BindAction(const char* InName, const ActionDelegate& InDelegate)
{
	ActionBindings[InName] = InDelegate;
}

void fw::PadRelay::BindAxis(const char* InName, const AxisDelegate& InDelegate)
{
	AxisBindings[InName] = InDelegate;
}

bool fw::PadRelay::CheckAction(const fw::PadResEventAction& InAction) const
{
	if (InAction.Keys.IsEmpty())
	{
		return false;
	}

	const fw::PadData& ControlPadData = fw::PadManager::GetControlPadData();

	for (const fw::PadEventKey& Key : InAction.Keys)
	{
		ml::PadButton Button = fw::PadResEvent::GetPadButton(Key.RawKeyIndex);

		switch (Key.Action)
		{
			case fw::PadResEventKeyAction_Yes:
			{
				if (not ControlPadData.Button.Test(Button))
				{
					return false;
				}

				break;
			}
			case fw::PadResEventKeyAction_No:
			{
				if (ControlPadData.Button.Test(Button))
				{
					return false;
				}

				break;
			}
			case fw::PadResEventKeyAction_Down:
			{
				if (not ControlPadData.Down.Test(Button))
				{
					return false;
				}

				break;
			}
			case fw::PadResEventKeyAction_Up:
			{
				if (not ControlPadData.Up.Test(Button))
				{
					return false;
				}

				break;
			}
			case fw::PadResEventKeyAction_Repeat:
			{
				if (not ControlPadData.Repeat.Test(Button))
				{
					return false;
				}

				break;
			}
			case fw::PadResEventKeyAction_DoubleClick:
			{
				if (not ControlPadData.DoubleClick.Test(Button))
				{
					return false;
				}

				break;
			}
			case fw::PadResEventKeyAction_LongPress:
			{
				if (not ControlPadData.LongPress.Test(Button))
				{
					return false;
				}

				break;
			}
			case fw::PadResEventKeyAction_Hold:
			{
				if (not ControlPadData.Hold.Test(Button))
				{
					return false;
				}

				break;
			}
		}
	}

	return true;
}

void fw::PadRelay::InvokeAction(const fw::PadResEventActionInfo& InActionInfo)
{
	ActionDelegate* Delegate = ActionBindings.Find(InActionInfo.Name);

	if (not Delegate)
	{
		return;
	}

	Delegate->Invoke();
}

void fw::PadRelay::InvokeAxis(const fw::PadResEventAxisInfo& InAxisInfo)
{
	AxisDelegate* Delegate = AxisBindings.Find(InAxisInfo.Name);

	if (not Delegate)
	{
		return;
	}

	const fw::PadData& ControlPadData = fw::PadManager::GetControlPadData();
	float Value = 0.0f;

	switch (InAxisInfo.Axis)
	{
		case fw::PadResEventAxis_LX:
			Value = ControlPadData.ALX;
			break;
		case fw::PadResEventAxis_LY:
			Value = ControlPadData.ALY;
			break;
		case fw::PadResEventAxis_RX:
			Value = ControlPadData.ARX;
			break;
		case fw::PadResEventAxis_RY:
			Value = ControlPadData.ARY;
			break;
	}

	Delegate->Invoke(Value * InAxisInfo.Scale);
}
