#include "InputSwitcher.h"

#include "InputManager.h"
#include "Manager.h"
#include "ObjAcc.h"
#include "Util.h"

ui::InputSwitcher::InputSwitcher(uint32 InCount)
{
	ObjHandles.Initialize(ui::Mem_Proc, InCount);
}

ui::InputSwitcher::~InputSwitcher()
{
}

bool ui::InputSwitcher::SetInputObj(uint32 InIndex, ui::ObjHandle InObjHandle)
{
	ui::InputManager* InputManager = ui::InputManager::GetPtr();

	if (not InputManager)
	{
		return false;
	}

	if (InIndex >= ObjHandles.GetSize())
	{
		return false;
	}

	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return false;
	}

	ui::InputHandle InputHandle = InputManager->SearchInputHandle(InObjHandle);

	if (not InputHandle)
	{
		return false;
	}

	InputManager->DisableInput(InputHandle);

	ObjHandles[InIndex] = InObjHandle;

	return true;
}

void ui::InputSwitcher::ClearInputObjects()
{
	for (uint32 i = 0; i < ObjHandles.GetSize(); ++i)
	{
		ObjHandles[i] = ui::ObjHandle();
	}
}

void ui::InputSwitcher::Enable(uint32 InIndex)
{
	ui::InputManager* InputManager = ui::InputManager::GetPtr();

	if (not InputManager)
	{
		return;
	}

	if (InIndex >= ObjHandles.GetSize())
	{
		return;
	}

	ui::ObjHandle ObjHandle = ObjHandles[InIndex];

	if (not ObjHandle)
	{
		return;
	}

	if (ActiveIndex != NO_INDEX)
	{
		ui::ObjHandle ActiveObjHandle = ObjHandles[ActiveIndex];

		if (ui::Util::IsValidObj(ActiveObjHandle))
		{
			if (ui::InputHandle InputHandle = InputManager->SearchInputHandle(ActiveObjHandle))
			{
				InputManager->DisableInput(InputHandle);
			}
		}

		ActiveIndex = NO_INDEX;
	}

	if (ui::Util::IsValidObj(ObjHandle))
	{
		if (ui::InputHandle InputHandle = InputManager->SearchInputHandle(ObjHandle))
		{
			InputManager->EnableInput(InputHandle);

			ActiveIndex = InIndex;
		}
	}
}

void ui::InputSwitcher::Disable()
{
	ui::InputManager* InputManager = ui::InputManager::GetPtr();

	if (not InputManager)
	{
		return;
	}

	for (uint32 i = 0; i < ObjHandles.GetSize(); ++i)
	{
		ui::ObjHandle ObjHandle = ObjHandles[i];

		if (ui::Util::IsValidObj(ObjHandle))
		{
			if (ui::InputHandle InputHandle = InputManager->SearchInputHandle(ObjHandle))
			{
				InputManager->DisableInput(InputHandle);
			}
		}
	}

	ActiveIndex = NO_INDEX;
}

ui::ObjHandle ui::InputSwitcher::GetInputObj(uint32 InIndex) const
{
	ui::InputManager* InputManager = ui::InputManager::GetPtr();

	if (not InputManager)
	{
		return ui::ObjHandle();
	}

	if (InIndex >= ObjHandles.GetSize())
	{
		return ui::ObjHandle();
	}

	return ObjHandles[InIndex];
}
