#include "InputManager.h"

#include "EventManager.h"
#include "InputLayer.h"
#include "InputPad.h"
#include "InputPointer.h"
#include "Obj.h"
#include "ObjAcc.h"
#include "Util.h"

ui::InputManager::InputManager()
{
}

ui::InputManager::~InputManager()
{
	InputLayerInfos.DeleteAll(ui::Mem_Proc);
}

void ui::InputManager::Update()
{
	if (not bEnable)
	{
		return;
	}

	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (not InputLayerInfo->bEnable or InputLayerInfo->bSuspend)
		{
			continue;
		}

		ui::ObjAcc ObjAcc(InputLayerInfo->InputLayer->GetObjHandle());

		if (ObjAcc.IsTerm())
		{
			continue;
		}

		if (InputLayerInfo->EventObjHandle)
		{
			ui::ObjAcc EventObjAcc(InputLayerInfo->EventObjHandle);

			if (not EventObjAcc.IsDisp())
			{
				continue;
			}
		}
		else
		{
			if (not ObjAcc.IsDisp())
			{
				continue;
			}
		}

		if (InputLayerInfo->InputLayer->GetPriority() < PriorityMin)
		{
			break;
		}

		if (ObjAcc.IsControl())
		{
			break;
		}

		if (not InputLayerInfo->InputLayer->Update())
		{
			continue;
		}

		if (InputLayerInfo->InputLayer->HasEvents())
		{
			SendEvents(InputLayerInfo);

			break;
		}
	}
}

void ui::InputManager::SetEnabled(bool bInEnable)
{
	bEnable = bInEnable;
}

uint32 ui::InputManager::SetPriorityMin(uint32 InMin)
{
	uint32 PrevPriorityMin = PriorityMin;

	PriorityMin = InMin;

	return PrevPriorityMin;
}

void ui::InputManager::SetInputEnabled(ui::InputHandle InInputHandle, bool bInEnable)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			InputLayerInfo->bEnable = bInEnable;

			break;
		}
	}
}

void ui::InputManager::SetInputSuspend(ui::InputHandle InInputHandle, bool bInEnable)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			InputLayerInfo->bSuspend = bInEnable;

			break;
		}
	}
}

void ui::InputManager::EnableInput(ui::InputHandle InInputHandle)
{
	SetInputEnabled(InInputHandle, true);
}

void ui::InputManager::DisableInput(ui::InputHandle InInputHandle)
{
	SetInputEnabled(InInputHandle, false);
}

bool ui::InputManager::MigrateInput(ui::InputHandle InInputHandle, ui::ObjHandle InObjHandle)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			InputLayerInfo->EventObjHandle = InObjHandle;

			if (InObjHandle)
			{
				ui::Util::GetObj(InObjHandle)->SetInput(true);
			}

			return true;
		}
	}

	return false;
}

void ui::InputManager::SetupInputSelect(ui::InputHandle InInputHandle, int32 InIndex, uint32 InCount)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			InputLayerInfo->InputLayer->SetupSelect(InIndex, InCount);

			SendEvents(InputLayerInfo);

			break;
		}
	}
}

void ui::InputManager::ResetInputSelect(ui::InputHandle InInputHandle)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			InputLayerInfo->InputLayer->ResetSelect();

			SendEvents(InputLayerInfo);

			break;
		}
	}
}

void ui::InputManager::SetSelectChecker(ui::InputHandle InInputHandle, ui::IInputSelectChecker* InSelectChecker)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			InputLayerInfo->InputLayer->SetSelectChecker(InSelectChecker);

			break;
		}
	}
}

void ui::InputManager::SetInputActionEnable(ui::InputHandle InInputHandle, ui::InputActionType InActionType, bool bInEnable)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			InputLayerInfo->InputLayer->SetActionEnable(InActionType, bInEnable);

			break;
		}
	}
}

void ui::InputManager::SetPadPageSize(ui::InputHandle InInputHandle, uint32 InSize)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPad* InputPad = mm::RTTI::Cast<ui::InputPad>(InputLayerInfo->InputLayer.Get()))
			{
				InputPad->SetPageSize(InSize);
			}

			break;
		}
	}
}

void ui::InputManager::SetPadHideSelect(ui::InputHandle InInputHandle, bool bInHide)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPad* InputPad = mm::RTTI::Cast<ui::InputPad>(InputLayerInfo->InputLayer.Get()))
			{
				InputPad->SetHideSelect(bInHide);
			}

			break;
		}
	}
}

void ui::InputManager::SetPadLineSize(ui::InputHandle InInputHandle, uint32 InSize)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPad* InputPad = mm::RTTI::Cast<ui::InputPad>(InputLayerInfo->InputLayer.Get()))
			{
				InputPad->SetLineSize(InSize);
			}

			break;
		}
	}
}

void ui::InputManager::SetPadLineLoop(ui::InputHandle InInputHandle, bool bInEnable)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPad* InputPad = mm::RTTI::Cast<ui::InputPad>(InputLayerInfo->InputLayer.Get()))
			{
				InputPad->SetLoopLine(bInEnable);
			}

			break;
		}
	}
}

void ui::InputManager::SetupPointerSelect(ui::InputHandle InInputHandle, const ui::InputPointerSelectParams& InParams)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPointer* InputPointer = mm::RTTI::Cast<ui::InputPointer>(InputLayerInfo->InputLayer.Get()))
			{
				InputPointer->SetupSelect(InParams);
			}

			break;
		}
	}
}

void ui::InputManager::SetPointerPosition(ui::InputHandle InInputHandle, const mm::Vec2i16& InPosition)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPointer* InputPointer = mm::RTTI::Cast<ui::InputPointer>(InputLayerInfo->InputLayer.Get()))
			{
				InputPointer->SetPosition(InPosition);
			}

			break;
		}
	}
}

void ui::InputManager::SetPointerRegionRect(ui::InputHandle InInputHandle, const mm::Recti16& InRect)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPointer* InputPointer = mm::RTTI::Cast<ui::InputPointer>(InputLayerInfo->InputLayer.Get()))
			{
				InputPointer->SetRegionRect(InRect);
			}

			break;
		}
	}
}

void ui::InputManager::SetPointerRegionScale(ui::InputHandle InInputHandle, float InScale)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPointer* InputPointer = mm::RTTI::Cast<ui::InputPointer>(InputLayerInfo->InputLayer.Get()))
			{
				InputPointer->SetRegionScale(InScale);
			}

			break;
		}
	}
}

void ui::InputManager::SetPointerSpeedRate(ui::InputHandle InInputHandle, float InRate)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			if (ui::InputPointer* InputPointer = mm::RTTI::Cast<ui::InputPointer>(InputLayerInfo->InputLayer.Get()))
			{
				InputPointer->SetSpeedRate(InRate);
			}

			break;
		}
	}
}

ui::InputHandle ui::InputManager::SearchInputHandle(ui::ObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return ui::InputHandle();
	}

	ui::Obj* Obj = ui::Util::GetObj(InObjHandle);

	if (not Obj)
	{
		return ui::InputHandle();
	}

	if (not Obj->IsInput())
	{
		return ui::InputHandle();
	}

	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputLayer->GetObjHandle() == InObjHandle or InputLayerInfo->EventObjHandle == InObjHandle)
		{
			return InputLayerInfo->InputHandle;
		}
	}

	return ui::InputHandle();
}

ui::InputHandle ui::InputManager::RegisterInputLayer(ui::InputLayer* InInputLayer, const char* InName)
{
	ui::InputLayerInfo* InputLayerInfo = mm::New<ui::InputLayerInfo>(MM_TAG_ALLOC(ui::Mem_Proc));

	InputLayerInfo->InputLayer = InInputLayer;
	InputLayerInfo->bEnable = true;
	InputLayerInfo->EventObjHandle = ui::ObjHandle();
	InputLayerInfo->InputHandle.Hash = mm::String::Hash(InName);

	ui::InputLayerInfo* InsertBeforeLayerInfo = nullptr;

	for (ui::InputLayerInfo* IterLayerInfo : InputLayerInfos)
	{
		if (InInputLayer->GetPriority() >= IterLayerInfo->InputLayer->GetPriority())
		{
			InsertBeforeLayerInfo = IterLayerInfo;

			break;
		}
	}

	InputLayerInfos.Insert(InsertBeforeLayerInfo, InputLayerInfo);

	if (ui::Obj* Obj = ui::Util::GetObj(InInputLayer->GetObjHandle()))
	{
		Obj->SetInput(true);
	}

	return InputLayerInfo->InputHandle;
}

void ui::InputManager::ReleaseInputLayer(ui::InputHandle InInputHandle)
{
	for (auto Iter = InputLayerInfos.Iter(); Iter; ++Iter)
	{
		ui::InputLayerInfo* IterLayerInfo = *Iter;

		if (IterLayerInfo->InputHandle != InInputHandle)
		{
			continue;
		}

		if (ui::Obj* Obj = ui::Util::GetObj(IterLayerInfo->InputLayer->GetObjHandle()))
		{
			Obj->SetInput(false);
		}

		Iter.DeleteCurrent(ui::Mem_Proc);
	}
}

void ui::InputManager::SendEvents(ui::InputLayerInfo* InInputLayerInfo)
{
	ui::ObjHandle ObjHandle;

	if (InInputLayerInfo->EventObjHandle and ui::Util::IsValidObj(InInputLayerInfo->EventObjHandle))
	{
		ObjHandle = InInputLayerInfo->EventObjHandle;
	}
	else
	{
		ObjHandle = InInputLayerInfo->InputLayer->GetObjHandle();
	}

	if (InInputLayerInfo->InputLayer->GetInputEvent())
	{
		ui::EventManager::Get().PushObjEvent(InInputLayerInfo->InputLayer->GetInputEvent(), ObjHandle);
	}

	if (InInputLayerInfo->InputLayer->GetActionEvent())
	{
		ui::EventManager::Get().PushObjEvent(InInputLayerInfo->InputLayer->GetActionEvent(), ObjHandle);
	}

	if (InInputLayerInfo->InputLayer->GetCustomEvent())
	{
		ui::EventManager::Get().PushObjEvent(InInputLayerInfo->InputLayer->GetCustomEvent(), ObjHandle);
	}

	InInputLayerInfo->InputLayer->ClearEvents();
}

ui::InputLayer* ui::InputManager::GetInputLayer(ui::InputHandle InInputHandle)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			return InputLayerInfo->InputLayer;
		}
	}

	return nullptr;
}

bool ui::InputManager::IsEnableInput(ui::InputHandle InInputHandle)
{
	for (ui::InputLayerInfo* InputLayerInfo : InputLayerInfos)
	{
		if (InputLayerInfo->InputHandle == InInputHandle)
		{
			return InputLayerInfo->bEnable;
		}
	}

	return false;
}
