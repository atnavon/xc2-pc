#include "ControlManager.h"

#include "ControlObj.h"
#include "EventManager.h"
#include "IControlUpdater.h"
#include "MotionData.h"
#include "MotionLibrary.h"
#include "Obj.h"
#include "Util.h"

ui::ControlManager::ControlManager()
{
}

ui::ControlManager::~ControlManager()
{
	for (auto Iter = ControlObjList.Iter(); Iter; ++Iter)
	{
		ui::ControlObj* ControlObj = *Iter;

		Iter.RemoveCurrent();

		ControlObj->Release();
	}
}

void ui::ControlManager::Update(float InDeltaTime)
{
	for (auto Iter = ControlObjList.Iter(); Iter; ++Iter)
	{
		ui::ControlObj* ControlObj = *Iter;

		if (ControlObj->IsTerm())
		{
			Iter.RemoveCurrent();

			ControlObj->Release();
		}
		else
		{
			ControlObj->Update(InDeltaTime);
		}
	}

	for (auto Iter = Updaters.Iter(); Iter; ++Iter)
	{
		ui::IControlUpdater* Updater = *Iter;

		if (not Updater->IControlUpdater_Update(InDeltaTime))
		{
			Iter.RemoveCurrent();
		}
	}

	ui::EventManager& EventManager = ui::EventManager::Get();

	for (uint32 i = 0; i < SLOT_MAX; ++i)
	{
		ui::ControlSlot& Slot = Slots[i];

		if (not Slot.Obj)
		{
			continue;
		}

		if (Slot.Obj->IsTerm())
		{
			Release(Slot.Handle);

			continue;
		}

		if (not Slot.Obj->IsControl())
		{
			continue;
		}

		if (Slot.Obj->IsStreamImage() and Slot.Obj->IsStreaming())
		{
			continue;
		}

		if (Slot.DelayTime > 0.0f)
		{
			Slot.DelayTime = mm::Math::Max(Slot.DelayTime - InDeltaTime, 0.0f);
		}
		else
		{
			Slot.Control.Update(InDeltaTime);
		}

		if (Slot.Control.IsBusy())
		{
			continue;
		}

		if (Slot.Control.GetObj())
		{
			continue;
		}

		if (not (Slot.Flags & ui::ControlSlotFlag_EndTerminate))
		{
			if (Slot.EventObjHandle)
			{
				if (ui::Obj* EventObj = ui::Util::GetObj(Slot.EventObjHandle))
				{
					if (EventObj->IsEvent())
					{
						EventManager.PushObjEvent(ui::ObjEvent_ControlEnd(Slot.EventParam, Slot.ObjHandle), Slot.EventObjHandle);
					}
				}
			}
		}

		if (Slot.Flags & ui::ControlSlotFlag_EndDefault)
		{
			SetDefault(Slot.Handle);
		}

		if (Slot.Flags & ui::ControlSlotFlag_EndHide)
		{
			Slot.Obj->SetDisp(false);
		}

		if (Slot.Flags & ui::ControlSlotFlag_EndRelease)
		{
			Release(Slot.Handle);
		}
		else
		{
			Slot.Obj->SetControl(false);
		}
	}
}

void ui::ControlManager::AddObj(ui::ControlObj* InControlObj)
{
	InControlObj->AddRef();

	ControlObjList.Add(InControlObj);
}

void ui::ControlManager::AddUpdater(ui::IControlUpdater* InUpdater)
{
	if (not Updaters.Contains(InUpdater))
	{
		Updaters.Add(InUpdater);
	}
}

void ui::ControlManager::RemoveUpdater(ui::IControlUpdater* InUpdater)
{
	if (Updaters.Contains(InUpdater))
	{
		Updaters.Remove(InUpdater);
	}
}

ui::ControlHandle ui::ControlManager::Find(ui::ObjHandle InObjHandle) const
{
	for (uint32 i = 0; i < SLOT_MAX; ++i)
	{
		const ui::ControlSlot& Slot = Slots[i];

		if (Slot.ObjHandle == InObjHandle)
		{
			return Slot.Handle;
		}
	}

	return ui::ControlHandle();
}

ui::ControlHandle ui::ControlManager::Reserve(ui::ObjHandle InObjHandle, bool bInLooping)
{
	if (not ui::Util::IsValidObj(InObjHandle))
	{
		return ui::ControlHandle();
	}

	for (uint32 i = 0; i < SLOT_MAX; ++i)
	{
		if (Slots[i].ObjHandle == InObjHandle)
		{
			Slots[i].bLooping = bInLooping;

			return Slots[i].Handle;
		}
	}

	uint32 SlotIndex = NO_INDEX;

	for (uint32 i = 0; i < SLOT_MAX; ++i)
	{
		if (not Slots[i].Obj)
		{
			SlotIndex = i;

			break;
		}
	}

	if (SlotIndex == NO_INDEX)
	{
		return ui::ControlHandle();
	}

	ui::ControlSlot& Slot = Slots[SlotIndex];

	Slot.Handle.Index = SlotIndex;
	Slot.Handle.Counter = Slot.HandleCounter.Next();
	Slot.ObjHandle = InObjHandle;
	Slot.EventObjHandle = InObjHandle;
	Slot.Obj = ui::Util::GetObj(InObjHandle);
	Slot.MethodInfos.Clear();
	Slot.DelayTime = 0.0f;
	Slot.bLooping = bInLooping;
	Slot.Flags = ui::ControlSlotFlag_None;
	Slot.DefaultTransform.Copy(Slot.Obj->GetTransform());
	Slot.DefaultDisplayInfo.Copy(Slot.Obj->GetDisplayInfo());

	return Slot.Handle;
}

void ui::ControlManager::Release(ui::ControlHandle InHandle)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->Obj->SetControl(false);

	if (Slot->Flags & ui::ControlSlotFlag_EndTerminate)
	{
		Slot->Obj->SetTerm();
	}

	Slot->Control.Stop();

	mm::SafeRelease(Slot->Obj);

	Slot->Handle = ui::ControlHandle();
	Slot->ObjHandle = ui::ObjHandle();
	Slot->EventObjHandle = ui::ObjHandle();
}

void ui::ControlManager::Start(ui::ControlHandle InHandle, float InDuration, ui::ControlSlotFlags InFlags, int32 InEventParam)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->Control.Start(Slot->Obj, InDuration, Slot->MethodInfos, Slot->bLooping);
	Slot->MethodInfos.Clear();
	Slot->Flags = InFlags;
	Slot->EventParam = InEventParam;
	Slot->Obj->SetControl(true);
}

void ui::ControlManager::Stop(ui::ControlHandle InHandle, bool bInRelease, bool bInEvent)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->Control.Stop();

	if (bInEvent)
	{
		if (ui::Obj* EventObj = ui::Util::GetObj(Slot->EventObjHandle))
		{
			if (EventObj->IsEvent())
			{
				ui::EventManager::Get().PushObjEvent(ui::ObjEvent_ControlEnd(0, ui::ObjHandle()), Slot->EventObjHandle);
			}
		}
	}

	if (Slot->Flags & ui::ControlSlotFlag_EndDefault)
	{
		SetDefault(InHandle);
	}

	if (bInRelease)
	{
		Release(InHandle);
	}
}

void ui::ControlManager::SetDefault(ui::ControlHandle InHandle)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->Obj->GetTransform().Copy(Slot->DefaultTransform);
	Slot->Obj->GetDisplayInfo().Copy(Slot->DefaultDisplayInfo);
}

void ui::ControlManager::SetDelayTime(ui::ControlHandle InHandle, float InTime)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->DelayTime = InTime;
}

void ui::ControlManager::SetSpeed(ui::ControlHandle InHandle, float InSpeed)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->Control.SetSpeed(InSpeed);
}

void ui::ControlManager::SetEventObj(ui::ControlHandle InHandle, ui::ObjHandle InObjHandle)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->EventObjHandle = InObjHandle;
}

void ui::ControlManager::AddAlphaMethod(ui::ControlHandle InHandle, float InAlpha, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->AlphaMethod.Setup(Slot->Obj, InAlpha);

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->AlphaMethod;
	MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
}

void ui::ControlManager::AddColorMulMethod(ui::ControlHandle InHandle, const mm::Col3& InColor, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->ColorMulMethod.Setup(Slot->Obj, InColor);

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->ColorMulMethod;
	MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
}

void ui::ControlManager::AddColorAddMethod(ui::ControlHandle InHandle, const mm::Col3& InColor, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->ColorAddMethod.Setup(Slot->Obj, InColor);

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->ColorAddMethod;
	MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
}

void ui::ControlManager::AddBrightnessMethod(ui::ControlHandle InHandle, float InBright, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->BrightnessMethod.Setup(Slot->Obj, InBright);

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->BrightnessMethod;
	MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
}

void ui::ControlManager::AddPositionMethod(ui::ControlHandle InHandle, int16 InX, int16 InY, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->PositionMethod.Setup(Slot->Obj, mm::Vec2i16(InX, InY));

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->PositionMethod;
	MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
}

void ui::ControlManager::AddScaleMethod(ui::ControlHandle InHandle, float InX, float InY, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->ScaleMethod.Setup(Slot->Obj, mm::Vec2(InX, InY));

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->ScaleMethod;
	MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
}

void ui::ControlManager::AddRotationMethod(ui::ControlHandle InHandle, float InRotation, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	Slot->RotationMethod.Setup(Slot->Obj, InRotation);

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->RotationMethod;
	MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
}

void ui::ControlManager::AddMotionMethod(ui::ControlHandle InHandle, const char* InMotionFileName, const char* InMotionName)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	ui::MotionData* MotionData = ui::MotionLibrary::Get().Find(InMotionFileName);

	if (not MotionData)
	{
		return;
	}

	Slot->MotionMethod.Setup(Slot->Obj, MotionData, InMotionName);

	ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

	MethodInfo.Method = &Slot->MotionMethod;
	MethodInfo.Curve = ui::Util::GetCurve(ui::CurveType_Linear);
}

static bool IsBrightnessColor(const mm::Col3& InColor)
{
	return InColor.R == InColor.G and InColor.R == InColor.B;
}

void ui::ControlManager::AddUndoMethod(ui::ControlHandle InHandle, ui::CurveType InCurveType)
{
	ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	if (Slot->Obj->GetTransform().GetPosition() != Slot->DefaultTransform.GetPosition())
	{
		Slot->PositionMethod.Setup(Slot->Obj, Slot->DefaultTransform.GetPosition() + Slot->Obj->GetDisplayOffset(false));

		ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

		MethodInfo.Method = &Slot->PositionMethod;
		MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
	}

	if (not mm::Vec2::IsNearlyEqual(Slot->Obj->GetTransform().GetScale(), Slot->DefaultTransform.GetScale()))
	{
		Slot->ScaleMethod.Setup(Slot->Obj, Slot->DefaultTransform.GetScale());

		ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

		MethodInfo.Method = &Slot->ScaleMethod;
		MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
	}

	if (Slot->Obj->GetTransform().GetRotation() != Slot->DefaultTransform.GetRotation())
	{
		Slot->RotationMethod.Setup(Slot->Obj, Slot->DefaultTransform.GetRotation());

		ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

		MethodInfo.Method = &Slot->RotationMethod;
		MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
	}

	if (Slot->Obj->GetDisplayInfo().GetAlpha() != Slot->DefaultDisplayInfo.GetAlpha())
	{
		Slot->AlphaMethod.Setup(Slot->Obj, Slot->DefaultDisplayInfo.GetAlpha());

		ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

		MethodInfo.Method = &Slot->AlphaMethod;
		MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
	}

	if (Slot->Obj->GetColorMul().RGB != Slot->DefaultDisplayInfo.GetColorMul().RGB)
	{
		Slot->ColorMulMethod.Setup(Slot->Obj, Slot->DefaultDisplayInfo.GetColorMul().RGB);

		ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

		MethodInfo.Method = &Slot->ColorMulMethod;
		MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
	}

	if (IsBrightnessColor(Slot->Obj->GetColorAdd()) and IsBrightnessColor(Slot->DefaultDisplayInfo.GetColorAdd()))
	{
		if (Slot->Obj->GetColorAdd().R != Slot->DefaultDisplayInfo.GetColorAdd().R)
		{
			Slot->BrightnessMethod.Setup(Slot->Obj, Slot->DefaultDisplayInfo.GetColorAdd().R);

			ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

			MethodInfo.Method = &Slot->BrightnessMethod;
			MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
		}
	}
	else
	{
		if (Slot->Obj->GetColorAdd() != Slot->DefaultDisplayInfo.GetColorAdd())
		{
			Slot->ColorAddMethod.Setup(Slot->Obj, Slot->DefaultDisplayInfo.GetColorAdd());

			ui::ControlMethodInfo& MethodInfo = Slot->MethodInfos.Add();

			MethodInfo.Method = &Slot->ColorAddMethod;
			MethodInfo.Curve = ui::Util::GetCurve(InCurveType);
		}
	}
}

void ui::ControlManager::GetDefaultTransform(ui::ControlHandle InHandle, ui::Transform& OutTransform)
{
	const ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	OutTransform.Copy(Slot->DefaultTransform);
}

void ui::ControlManager::GetDefaultDisplayInfo(ui::ControlHandle InHandle, ui::DisplayInfo& OutDisplayInfo)
{
	const ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return;
	}

	OutDisplayInfo.Copy(Slot->DefaultDisplayInfo);
}

bool ui::ControlManager::IsControlBusy(ui::ControlHandle InHandle) const
{
	const ui::ControlSlot* Slot = GetSlot(InHandle);

	if (not Slot)
	{
		return false;
	}

	return Slot->Control.IsBusy();
}

ui::ControlSlot* ui::ControlManager::GetSlot(ui::ControlHandle InHandle)
{
	if (not InHandle)
	{
		return nullptr;
	}

	ui::ControlSlot& Slot = Slots[InHandle.Index];

	if (Slot.Handle != InHandle)
	{
		return nullptr;
	}

	if (not Slot.Obj)
	{
		return nullptr;
	}

	return &Slot;
}

const ui::ControlSlot* ui::ControlManager::GetSlot(ui::ControlHandle InHandle) const
{
	if (not InHandle)
	{
		return nullptr;
	}

	const ui::ControlSlot& Slot = Slots[InHandle.Index];

	if (Slot.Handle != InHandle)
	{
		return nullptr;
	}

	if (not Slot.Obj)
	{
		return nullptr;
	}

	return &Slot;
}
