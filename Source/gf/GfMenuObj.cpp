#include "GfMenuObj.h"

#include "GfBdat_MNU_FSMenu.h"
#include "GfBdat_MNU_Msg_MenuDescription.h"
#include "GfBdat_MSG_menu_sub_contents_ms.h"
#include "GfMenuCallManager.h"
#include "GfMenuCommon.h"
#include "GfMenuFullscreen.h"
#include "GfMenuObjUtil.h"

#include "bdat/Sheet.h"

#include "ui/AnimationManager.h"
#include "ui/ControlManager.h"
#include "ui/EventConditionDisp.h"
#include "ui/EventConditionNumber.h"
#include "ui/EventConditionPosition.h"
#include "ui/IGameEventListener.h"
#include "ui/InputManager.h"
#include "ui/ListInfoBase.h"
#include "ui/Manager.h"
#include "ui/MotionData.h"
#include "ui/MotionLibrary.h"
#include "ui/Obj.h"
#include "ui/ObjAcc.h"
#include "ui/ObjPluginDisp.h"
#include "ui/ObjPluginNumber.h"
#include "ui/ObjPluginPosition.h"
#include "ui/TimerManager.h"
#include "ui/Util.h"

uint16 GfMenuObj::GetFSMenuLayerId(uint32 InFSMenuId)
{
	if (not MNU_FSMenu->IsValidRowId(InFSMenuId))
	{
		return GfMenuLayerId_Fade;
	}

	return MNU_FSMenu_layer_id(InFSMenuId);
}

uint32 GfMenuObj::GetFSMenuIconId(uint32 InFSMenuId)
{
	if (not MNU_FSMenu->IsValidRowId(InFSMenuId))
	{
		return 0;
	}

	return MNU_FSMenu_icon(InFSMenuId);
}

ui::Str GfMenuObj::GetFSMenuText(uint32 InFSMenuId)
{
	if (not MNU_FSMenu->IsValidRowId(InFSMenuId))
	{
		return ui::Str();
	}

	return ui::Str(menu_sub_contents_ms, MNU_FSMenu_text(InFSMenuId));
}

ui::Str GfMenuObj::GetFSMenuDesc(uint32 InFSMenuId)
{
	if (not MNU_FSMenu->IsValidRowId(InFSMenuId))
	{
		return ui::Str();
	}

	return ui::Str(menu_sub_contents_ms, MNU_Msg_MenuDescription_name(MNU_FSMenu_desc(InFSMenuId)));
}

void GfMenuObj::EnableInput(ui::ObjHandle InObjHandle)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().EnableInput(InputHandle);
	}
}

void GfMenuObj::DisableInput(ui::ObjHandle InObjHandle)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().DisableInput(InputHandle);
	}
}

void GfMenuObj::MigrateInput(ui::ObjHandle InObjHandle, ui::ObjHandle InInputObjHandle)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().MigrateInput(InputHandle, InInputObjHandle);
	}
}

void GfMenuObj::SetupInputSelect(ui::ObjHandle InObjHandle, int32 InIndex, uint32 InCount)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetupInputSelect(InputHandle, InIndex, InCount);
	}
}

void GfMenuObj::SetupInputSelect(ui::ObjHandle InObjHandle, ui::ListInfoBase* InList)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetupInputSelect(InputHandle, InList->GetIndex(), InList->GetSize());

		if (InList->GetColumnSize() == 1)
		{
			ui::InputManager::Get().SetPadPageSize(InputHandle, InList->GetPageRowSize());
		}
	}
}

void GfMenuObj::ResetInputSelect(ui::ObjHandle InObjHandle)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().ResetInputSelect(InputHandle);
	}
}

void GfMenuObj::SetInputSelectChecker(ui::ObjHandle InObjHandle, ui::IInputSelectChecker* InSelectChecker)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetSelectChecker(InputHandle, InSelectChecker);
	}
}

void GfMenuObj::SetInputActionEnable(ui::ObjHandle InObjHandle, ui::InputActionType InActionType, bool bInEnable)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetInputActionEnable(InputHandle, InActionType, bInEnable);
	}
}

void GfMenuObj::SetInputPadHideSelect(ui::ObjHandle InObjHandle, bool bInHide)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetPadHideSelect(InputHandle, bInHide);
	}
}

void GfMenuObj::SetInputPadLineSize(ui::ObjHandle InObjHandle, uint32 InSize)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetPadLineSize(InputHandle, InSize);
	}
}

void GfMenuObj::SetInputPadLineLoop(ui::ObjHandle InObjHandle, bool bInEnable)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetPadLineLoop(InputHandle, bInEnable);
	}
}

void GfMenuObj::SetupInputPointerSelect(ui::ObjHandle InObjHandle, const ui::InputPointerSelectParams& InParams)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetupPointerSelect(InputHandle, InParams);
	}
}

void GfMenuObj::SetInputPointerPosition(ui::ObjHandle InObjHandle, const mm::Vec2i16& InPosition)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetPointerPosition(InputHandle, InPosition);
	}
}

void GfMenuObj::SetInputPointerRegionRect(ui::ObjHandle InObjHandle, const mm::Recti16& InRect)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetPointerRegionRect(InputHandle, InRect);
	}
}

void GfMenuObj::SetInputPointerRegionScale(ui::ObjHandle InObjHandle, float InScale)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetPointerRegionScale(InputHandle, InScale);
	}
}

void GfMenuObj::SetInputPointerSpeedRate(ui::ObjHandle InObjHandle, float InRate)
{
	if (ui::InputHandle InputHandle = ui::InputManager::Get().SearchInputHandle(InObjHandle))
	{
		ui::InputManager::Get().SetPointerSpeedRate(InputHandle, InRate);
	}
}

void GfMenuObj::RegisterTimer(ui::ObjHandle InObjHandle, uint16 InTag, float InDuration, bool bInRepeat)
{
	ui::TimerManager::Get().RegisterTimer(InObjHandle, InTag, ui::Util::TimeToUITime(InDuration), bInRepeat);
}

void GfMenuObj::ReleaseTimer(ui::ObjHandle InObjHandle)
{
	if (ui::TimerHandle TimerHandle = ui::TimerManager::Get().GetTimerHandle(InObjHandle))
	{
		ui::TimerManager::Get().ReleaseTimer(TimerHandle);
	}
}

void GfMenuObj::SetTimerSpeed(ui::ObjHandle InObjHandle, float InSpeed)
{
	if (ui::TimerHandle TimerHandle = ui::TimerManager::Get().GetTimerHandle(InObjHandle))
	{
		ui::TimerManager::Get().SetTimerSpeed(TimerHandle, InSpeed);
	}
}

void GfMenuObj::SendEvent(ui::ObjHandle InObjHandle, const ui::ObjEvent& InEvent, float InDelay)
{
	if (not InObjHandle)
	{
		return;
	}

	ui::Manager::Get().RequestObjEvent(InObjHandle, InEvent, InDelay);
}

void GfMenuObj::AddDispEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex)
{
	if (not InEventObjHandle)
	{
		return;
	}

	if (not ui::Util::GetObj(InEventObjHandle)->IsEvent())
	{
		return;
	}

	if (ui::Obj* Obj = ui::Util::GetObj(InObjHandle))
	{
		if (ui::ObjPluginDisp* Plugin = Obj->GetPlugin<ui::ObjPluginDisp>())
		{
			ui::EventCondition* Condition = ui::EventConditionDisp::Create(InId, InIndex, Plugin);

			ui::EventManager::Get().AddCondition(InEventObjHandle, Condition);

			Condition->Release();
		}
	}
}

void GfMenuObj::AddNumberEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex)
{
	if (not InEventObjHandle)
	{
		return;
	}

	if (not ui::Util::GetObj(InEventObjHandle)->IsEvent())
	{
		return;
	}

	if (ui::Obj* Obj = ui::Util::GetObj(InObjHandle))
	{
		if (ui::ObjPluginNumber* Plugin = Obj->GetPlugin<ui::ObjPluginNumber>())
		{
			ui::EventCondition* Condition = ui::EventConditionNumber::Create(InId, InIndex, Plugin);

			ui::EventManager::Get().AddCondition(InEventObjHandle, Condition);

			Condition->Release();
		}
	}
}

void GfMenuObj::AddNumberEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex, float InThreshold)
{
	if (not InEventObjHandle)
	{
		return;
	}

	if (not ui::Util::GetObj(InEventObjHandle)->IsEvent())
	{
		return;
	}

	if (ui::Obj* Obj = ui::Util::GetObj(InObjHandle))
	{
		if (ui::ObjPluginNumber* Plugin = Obj->GetPlugin<ui::ObjPluginNumber>())
		{
			ui::EventCondition* Condition = ui::EventConditionNumber::Create(InId, InIndex, Plugin, InThreshold);

			ui::EventManager::Get().AddCondition(InEventObjHandle, Condition);

			Condition->Release();
		}
	}
}

void GfMenuObj::AddPositionEventCondition(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, uint32 InId, uint32 InIndex)
{
	if (not InEventObjHandle)
	{
		return;
	}

	if (not ui::Util::GetObj(InEventObjHandle)->IsEvent())
	{
		return;
	}

	if (ui::Obj* Obj = ui::Util::GetObj(InObjHandle))
	{
		if (ui::ObjPluginPosition* Plugin = Obj->GetPlugin<ui::ObjPluginPosition>())
		{
			ui::EventCondition* Condition = ui::EventConditionPosition::Create(InId, InIndex, Plugin);

			ui::EventManager::Get().AddCondition(InEventObjHandle, Condition);

			Condition->Release();
		}
	}
}

void GfMenuObj::ChangeFSLayer(ui::ObjHandle InObjHandle, uint16 InLayerId, bool bInStackEnable)
{
	if (not InObjHandle)
	{
		return;
	}

	ui::Manager::Get().RequestGameEvent(InObjHandle, GfMenuGameEvent_FullscreenSwitch(0, InLayerId, bInStackEnable));
}

void GfMenuObj::ChangeFSLayer(ui::ObjHandle InObjHandle, uint32 InIndex, uint16 InLayerId, bool bInStackEnable)
{
	if (not InObjHandle)
	{
		return;
	}

	ui::Manager::Get().RequestGameEvent(InObjHandle, GfMenuGameEvent_FullscreenSwitch(InIndex, InLayerId, bInStackEnable));
}

void GfMenuObj::ReturnFSLayer(ui::ObjHandle InObjHandle)
{
	if (not InObjHandle)
	{
		return;
	}

	ui::Manager::Get().RequestGameEvent(InObjHandle, GfMenuGameEvent_FullscreenReturn(0));
}

void GfMenuObj::ReturnFSLayer(ui::ObjHandle InObjHandle, uint32 InIndex)
{
	if (not InObjHandle)
	{
		return;
	}

	ui::Manager::Get().RequestGameEvent(InObjHandle, GfMenuGameEvent_FullscreenReturn(InIndex));
}

void GfMenuObj::CloseFSLayer(ui::ObjHandle InObjHandle, bool bInFadeIn, bool bInFadeOut)
{
	if (not InObjHandle)
	{
		return;
	}

	ui::Manager::Get().RequestGameEvent(InObjHandle, GfMenuGameEvent_FullscreenClose(bInFadeIn, bInFadeOut));
}

void GfMenuObj::EnableFSInput(uint32 InIndex)
{
	GfMenuFullscreen::EnableInput(InIndex);
}

void GfMenuObj::DisableFSInput()
{
	GfMenuFullscreen::DisableInput();
}

void GfMenuObj::SetFSInputObj(uint32 InIndex, ui::ObjHandle InObjHandle)
{
	GfMenuFullscreen::SetInputObj(InIndex, InObjHandle);
}

ui::ObjHandle GfMenuObj::GetFSInputObj(uint32 InIndex)
{
	return GfMenuFullscreen::GetInputObj(InIndex);
}

void GfMenuObj::SetFSShadowLayer(uint16 InLayerId, bool bInEnable)
{
	GfMenuFullscreen::SetShadowLayer(InLayerId, bInEnable);
}

ui::ControlHandle GfMenuObj::StartControl(ui::ObjHandle InObjHandle, const GfMenuControlParams& InParams)
{
	float Duration = InParams.Duration;

	if (Duration < 0.0f)
	{
		return ui::ControlHandle();
	}

	ui::ObjAcc ObjAcc(InObjHandle);

	if (not ObjAcc)
	{
		return ui::ControlHandle();
	}

	ui::ControlManager& ControlManager = ui::ControlManager::Get();
	ui::ControlHandle ControlHandle = InParams.ControlHandle;

	if (not ControlHandle)
	{
		ControlHandle = ControlManager.Reserve(InObjHandle, InParams.bLoop);

		if (not ControlHandle)
		{
			return ui::ControlHandle();
		}
	}

	if (InParams.bStartDefault)
	{
		ControlManager.SetDefault(ControlHandle);
	}

	if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Undo))
	{
		ControlManager.AddUndoMethod(ControlHandle, InParams.CurveType);
	}
	else
	{
		mm::Vec2i16 ObjPos = ObjAcc.GetPosition();
		mm::Vec2i16 ObjSize = ObjAcc.GetSize(true);

		ObjAcc.SetDisp(true);

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_AlphaIn))
		{
			ObjAcc.SetAlpha(0.0f);
			ControlManager.AddAlphaMethod(ControlHandle, 1.0f, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_AlphaOut))
		{
			ControlManager.AddAlphaMethod(ControlHandle, 0.0f, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Alpha))
		{
			float Alpha = InParams.Alpha;

			if (InParams.bAddDefault)
			{
				ui::DisplayInfo DefaultDisplayInfo;

				ControlManager.GetDefaultDisplayInfo(ControlHandle, DefaultDisplayInfo);

				Alpha += DefaultDisplayInfo.GetAlpha();
			}

			ControlManager.AddAlphaMethod(ControlHandle, Alpha, InParams.CurveType);
		}

		if (InParams.bAddDefault)
		{
			ui::Transform DefaultTransform;

			ControlManager.GetDefaultTransform(ControlHandle, DefaultTransform);

			mm::Vec2i16 DisplayOffset = ObjAcc.GetDisplayOffset();
			mm::Vec2i16 TargetPosition = DefaultTransform.GetPosition() + DisplayOffset;

			if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddRight))
			{
				ControlManager.AddPositionMethod(ControlHandle, TargetPosition.X + InParams.Offset, ObjPos.Y, InParams.CurveType);
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddLeft))
			{
				ControlManager.AddPositionMethod(ControlHandle, TargetPosition.X - InParams.Offset, ObjPos.Y, InParams.CurveType);
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddTop))
			{
				ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, TargetPosition.Y - InParams.Offset, InParams.CurveType);
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddBottom))
			{
				ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, TargetPosition.Y + InParams.Offset, InParams.CurveType);
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Pos))
			{
				ControlManager.AddPositionMethod(ControlHandle, TargetPosition.X + InParams.Pos.X, TargetPosition.Y + InParams.Pos.Y, InParams.CurveType);
			}
		}
		else
		{
			if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddRight))
			{
				if (InParams.Offset)
				{
					ControlManager.AddPositionMethod(ControlHandle, ObjPos.X + InParams.Offset, ObjPos.Y, InParams.CurveType);
				}
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddLeft))
			{
				if (InParams.Offset)
				{
					ControlManager.AddPositionMethod(ControlHandle, ObjPos.X - InParams.Offset, ObjPos.Y, InParams.CurveType);
				}
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddTop))
			{
				if (InParams.Offset)
				{
					ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, ObjPos.Y - InParams.Offset, InParams.CurveType);
				}
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosAddBottom))
			{
				if (InParams.Offset)
				{
					ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, ObjPos.Y + InParams.Offset, InParams.CurveType);
				}
			}
			else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Pos))
			{
				if (InParams.Pos != mm::Vec2i16::Zero)
				{
					ControlManager.AddPositionMethod(ControlHandle, InParams.Pos.X, InParams.Pos.Y, InParams.CurveType);
				}
			}
		}

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosInRight))
		{
			ObjAcc.SetPosition(mm::Vec2i16(ui::Util::GetScreenSize().X, ObjPos.Y));
			ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, ObjPos.Y, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosInLeft))
		{
			ObjAcc.SetPosition(mm::Vec2i16(-ObjSize.X, ObjPos.Y));
			ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, ObjPos.Y, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosInTop))
		{
			ObjAcc.SetPosition(mm::Vec2i16(ObjPos.X, -ObjSize.Y));
			ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, ObjPos.Y, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosInBottom))
		{
			ObjAcc.SetPosition(mm::Vec2i16(ObjPos.X, ui::Util::GetScreenSize().Y));
			ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, ObjPos.Y, InParams.CurveType);
		}

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosOutRight))
		{
			ControlManager.AddPositionMethod(ControlHandle, ui::Util::GetScreenSize().X, ObjPos.Y, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosOutLeft))
		{
			ControlManager.AddPositionMethod(ControlHandle, -ObjSize.X, ObjPos.Y, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosOutTop))
		{
			ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, -ObjSize.Y, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_PosOutBottom))
		{
			ControlManager.AddPositionMethod(ControlHandle, ObjPos.X, ui::Util::GetScreenSize().Y, InParams.CurveType);
		}

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_ScaleAdd))
		{
			mm::Vec2 ObjScale = ObjAcc.GetScale();

			ControlManager.AddScaleMethod(ControlHandle, ObjScale.X + InParams.Scale.X, ObjScale.Y + InParams.Scale.X, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Scale))
		{
			if (InParams.bAddDefault)
			{
				ui::Transform DefaultTransform;

				ControlManager.GetDefaultTransform(ControlHandle, DefaultTransform);

				ControlManager.AddScaleMethod(ControlHandle, DefaultTransform.GetScale().X + InParams.Scale.X, DefaultTransform.GetScale().Y + InParams.Scale.X, InParams.CurveType);
			}
			else
			{
				ControlManager.AddScaleMethod(ControlHandle, InParams.Scale.X, InParams.Scale.X, InParams.CurveType);
			}
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Scale2D))
		{
			if (InParams.bAddDefault)
			{
				ui::Transform DefaultTransform;

				ControlManager.GetDefaultTransform(ControlHandle, DefaultTransform);

				ControlManager.AddScaleMethod(ControlHandle, DefaultTransform.GetScale().X + InParams.Scale.X, DefaultTransform.GetScale().Y + InParams.Scale.Y, InParams.CurveType);
			}
			else
			{
				ControlManager.AddScaleMethod(ControlHandle, InParams.Scale.X, InParams.Scale.Y, InParams.CurveType);
			}
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_ScaleIn))
		{
			ObjAcc.SetScale(mm::Vec2::Zero);

			ControlManager.AddScaleMethod(ControlHandle, 1.0f, 1.0f, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_ScaleOut))
		{
			ControlManager.AddScaleMethod(ControlHandle, 0.0f, 0.0f, InParams.CurveType);
		}

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_RotationAdd))
		{
			float ObjRotation = ObjAcc.GetRotation();

			ControlManager.AddRotationMethod(ControlHandle, ObjRotation + InParams.Rotation, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Rotation))
		{
			if (InParams.bAddDefault)
			{
				ui::Transform DefaultTransform;

				ControlManager.GetDefaultTransform(ControlHandle, DefaultTransform);

				ControlManager.AddRotationMethod(ControlHandle, DefaultTransform.GetRotation() + InParams.Rotation, InParams.CurveType);
			}
			else
			{
				ControlManager.AddRotationMethod(ControlHandle, InParams.Rotation, InParams.CurveType);
			}
		}

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_ColorMul))
		{
			mm::Col3 Color = InParams.Color;

			if (InParams.bAddDefault)
			{
				ui::DisplayInfo DefaultDisplayInfo;

				ControlManager.GetDefaultDisplayInfo(ControlHandle, DefaultDisplayInfo);

				Color += mm::Col3(DefaultDisplayInfo.GetColorMul());
			}

			ControlManager.AddColorMulMethod(ControlHandle, Color, InParams.CurveType);
		}
		else if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_ColorAdd))
		{
			mm::Col3 Color = InParams.Color;

			if (InParams.bAddDefault)
			{
				ui::DisplayInfo DefaultDisplayInfo;

				ControlManager.GetDefaultDisplayInfo(ControlHandle, DefaultDisplayInfo);

				Color += DefaultDisplayInfo.GetColorAdd();
			}

			ControlManager.AddColorAddMethod(ControlHandle, Color, InParams.CurveType);
		}

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Brightness))
		{
			ControlManager.AddBrightnessMethod(ControlHandle, InParams.Brightness, InParams.CurveType);
		}

		if (InParams.MethodFlags.Test(GfMenuControlMethodFlag_Motion))
		{
			ControlManager.AddMotionMethod(ControlHandle, InParams.MotionDataName, InParams.MotionName);

			if (InParams.Duration == 0.0f)
			{
				ui::MotionData* MotionData = ui::MotionLibrary::Get().Find(InParams.MotionDataName);

				if (not MotionData)
				{
					return ui::ControlHandle();
				}

				Duration = MotionData->GetMotionDuration(MotionData->SearchMotion(InParams.MotionName));
			}
		}
	}

	ui::ControlSlotFlags Flags = ui::ControlSlotFlag_None;

	if (InParams.EndFlags.Test(GfMenuControlEndFlag_Term))
	{
		Flags = ui::ControlSlotFlag_EndRelease | ui::ControlSlotFlag_EndTerminate;
	}
	else
	{
		if (InParams.EndFlags.Test(GfMenuControlEndFlag_Hide))
		{
			Flags |= ui::ControlSlotFlag_EndHide;
		}

		if (not InParams.EndFlags.Test(GfMenuControlEndFlag_KeepSlot))
		{
			Flags |= ui::ControlSlotFlag_EndRelease;
		}

		if (InParams.EndFlags.Test(GfMenuControlEndFlag_Default))
		{
			Flags |= ui::ControlSlotFlag_EndDefault;
		}
	}

	if (InParams.EventObjHandle)
	{
		ControlManager.SetEventObj(ControlHandle, InParams.EventObjHandle);
	}

	ControlManager.SetDelayTime(ControlHandle, InParams.DelayTime);
	ControlManager.Start(ControlHandle, Duration, Flags, InParams.EventParam);

	return ControlHandle;
}

void GfMenuObj::SuspendControl(ui::ControlHandle InControlHandle)
{
	ui::ControlManager::Get().Stop(InControlHandle, false, false);
}

void GfMenuObj::StopControl(ui::ControlHandle InControlHandle)
{
	ui::ControlManager::Get().Stop(InControlHandle, true, false);
}

void GfMenuObj::StopControl(ui::ObjHandle InObjHandle)
{
	StopControl(GetControlHandle(InObjHandle));
}

ui::ControlHandle GfMenuObj::GetControlHandle(ui::ObjHandle InObjHandle)
{
	return ui::ControlManager::Get().Find(InObjHandle);
}

void GfMenuObj::SetControlDefault(ui::ControlHandle InControlHandle)
{
	ui::ControlManager::Get().SetDefault(InControlHandle);
}

void GfMenuObj::SetControlDefault(ui::ObjHandle InObjHandle)
{
	SetControlDefault(GetControlHandle(InObjHandle));
}

void GfMenuObj::SetControlSpeed(ui::ControlHandle InControlHandle, float InSpeed)
{
	ui::ControlManager::Get().SetSpeed(InControlHandle, InSpeed);
}

void GfMenuObj::SetControlSpeed(ui::ObjHandle InObjHandle, float InSpeed)
{
	SetControlSpeed(GetControlHandle(InObjHandle), InSpeed);
}

bool GfMenuObj::IsControlBusy(ui::ControlHandle InControlHandle)
{
	return ui::ControlManager::Get().IsControlBusy(InControlHandle);
}

bool GfMenuObj::IsControlBusy(ui::ObjHandle InObjHandle)
{
	return IsControlBusy(GetControlHandle(InObjHandle));
}

float GfMenuObj::GetControlMotionDuration(const char* InDataName, const char* InMotionName)
{
	if (InDataName and InMotionName)
	{
		if (ui::MotionData* MotionData = ui::MotionLibrary::Get().Find(InDataName))
		{
			uint32 MotionIndex = MotionData->SearchMotion(InMotionName);

			return MotionData->GetMotionDuration(MotionIndex);
		}
	}

	return 0.0f;
}

float GfMenuObj::GetPresetControlTime(GfMenuPresetControlMethod InMethod)
{
	if (const GfMenuParams* MenuParams = GfMenuObjUtil::GetMenuParams())
	{
		if (InMethod == GfMenuPresetControlMethod_Alpha)
		{
			return MenuParams->FadeTimeFS;
		}
		else
		{
			return MenuParams->FadeTimeHUD;
		}
	}

	return 0.5f;
}

ui::ControlHandle GfMenuObj::StartPresetControl(ui::ObjHandle InObjHandle, const GfMenuPresetControlParams& InParams)
{
	GfMenuControlParams ControlParams;

	ControlParams.Duration = GetPresetControlTime(InParams.Method);

	if (InParams.bOut)
	{
		switch (InParams.Method)
		{
			case GfMenuPresetControlMethod_Right:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosOutRight);
				break;
			case GfMenuPresetControlMethod_Left:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosOutLeft);
				break;
			case GfMenuPresetControlMethod_Top:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosOutTop);
				break;
			case GfMenuPresetControlMethod_Bottom:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosOutBottom);
				break;
			case GfMenuPresetControlMethod_Scale:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_ScaleOut);
				break;
			case GfMenuPresetControlMethod_AlphaHUD:
			case GfMenuPresetControlMethod_Alpha:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_AlphaOut);
				break;
		}

		ControlParams.EndFlags.Set(GfMenuControlEndFlag_Hide);
	}
	else
	{
		switch (InParams.Method)
		{
			case GfMenuPresetControlMethod_Right:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosInRight);
				break;
			case GfMenuPresetControlMethod_Left:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosInLeft);
				break;
			case GfMenuPresetControlMethod_Top:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosInTop);
				break;
			case GfMenuPresetControlMethod_Bottom:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_PosInBottom);
				break;
			case GfMenuPresetControlMethod_Scale:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_ScaleIn);
				break;
			case GfMenuPresetControlMethod_AlphaHUD:
			case GfMenuPresetControlMethod_Alpha:
				ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_AlphaIn);
				break;
		}

		ControlParams.bStartDefault = true;
	}

	ControlParams.CurveType = ui::CurveType_Sin90;

	if (InParams.bTerm)
	{
		ControlParams.EndFlags.Set(GfMenuControlEndFlag_Term);
	}
	else if (InParams.bKeepSlot)
	{
		ControlParams.EndFlags.Set(GfMenuControlEndFlag_KeepSlot);
	}

	ControlParams.EventObjHandle = InParams.EventObjHandle;
	ControlParams.EventParam = InParams.EventParam;
	ControlParams.DelayTime = InParams.DelayTime;
	ControlParams.ControlHandle = InParams.ControlHandle;

	return StartControl(InObjHandle, ControlParams);
}

ui::ControlHandle GfMenuObj::SetCommonFadeIn(ui::ObjHandle InObjHandle, GfMenuCommonFadeType InType, int32 InEventParam, ui::ObjHandle InEventObjHandle)
{
	GfMenuControlParams ControlParams;

	ControlParams.EventObjHandle = InEventObjHandle;
	ControlParams.EventParam = InEventParam;

	if (InType == GfMenuCommonFadeType_Alpha)
	{
		ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_AlphaIn);
		ControlParams.Duration = GetPresetControlTime(GfMenuPresetControlMethod_Alpha);
	}
	else if (InType == GfMenuCommonFadeType_Left)
	{
		ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_Motion);
		ControlParams.MotionDataName = "cmn_fade_motion_lr";
		ControlParams.MotionName = "fade_in_l_early";
		ControlParams.bStartDefault = true;
	}
	else if (InType == GfMenuCommonFadeType_Right)
	{
		ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_Motion);
		ControlParams.MotionDataName = "cmn_fade_motion_lr";
		ControlParams.MotionName = "fade_in_r_early";
		ControlParams.bStartDefault = true;
	}

	return StartControl(InObjHandle, ControlParams);
}

ui::ControlHandle GfMenuObj::SetCommonFadeOut(ui::ObjHandle InObjHandle, GfMenuCommonFadeType InType, int32 InEventParam, ui::ObjHandle InEventObjHandle)
{
	GfMenuControlParams ControlParams;

	ControlParams.EventObjHandle = InEventObjHandle;
	ControlParams.EventParam = InEventParam;

	if (InType == GfMenuCommonFadeType_Alpha)
	{
		ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_AlphaOut);
		ControlParams.Duration = GetPresetControlTime(GfMenuPresetControlMethod_Alpha);
	}
	else if (InType == GfMenuCommonFadeType_Left)
	{
		ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_Motion);
		ControlParams.MotionDataName = "cmn_fade_motion_lr";
		ControlParams.MotionName = "fade_out_l_early";
		ControlParams.EndFlags.Set(GfMenuControlEndFlag_Hide);
		ControlParams.EndFlags.Set(GfMenuControlEndFlag_Default);
		ControlParams.bStartDefault = true;
	}
	else if (InType == GfMenuCommonFadeType_Right)
	{
		ControlParams.MethodFlags.Set(GfMenuControlMethodFlag_Motion);
		ControlParams.MotionDataName = "cmn_fade_motion_lr";
		ControlParams.MotionName = "fade_out_r_early";
		ControlParams.EndFlags.Set(GfMenuControlEndFlag_Hide);
		ControlParams.EndFlags.Set(GfMenuControlEndFlag_Default);
		ControlParams.bStartDefault = true;
	}

	return StartControl(InObjHandle, ControlParams);
}

void GfMenuObj::HookControlEvent(ui::ObjHandle InEventObjHandle, ui::ControlHandle InControlHandle)
{
	ui::ControlManager::Get().SetEventObj(InControlHandle, InEventObjHandle);
}

void GfMenuObj::HookAnimationEvent(ui::ObjHandle InEventObjHandle, ui::ObjHandle InObjHandle, int32 InEventParam)
{
	ui::AnimationManager::Get().SetEventObj(InObjHandle, InEventObjHandle, InEventParam);
}

bool GfMenuObj::CheckCallContextStart(GfMenuCallContext* InCallContext)
{
	if (InCallContext)
	{
		return not InCallContext->IsActive();
	}

	return false;
}

bool GfMenuObj::CheckCallContextNext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType)
{
	if (InCallContext)
	{
		return InCallContext->GetType() == InType;
	}

	return false;
}

void GfMenuObj::StartCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType, ui::ObjHandle InObjHandle)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return;
	}

	GfMenuCallManager::Get().StartCallContext(InCallContext, InType, InObjHandle);
}

void GfMenuObj::NextCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return;
	}

	GfMenuCallManager::Get().NextCallContext(InCallContext, InType);
}

void GfMenuObj::TermCallContext(ui::ObjHandle InObjHandle)
{
	ui::Manager::Get().RequestGameEvent(InObjHandle, GfMenuGameEvent_CallContextTerm());
}

void GfMenuObj::SetCallContextEventHandler(GfMenuCallContext* InCallContext, ui::ObjHandle InObjHandle)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return;
	}

	GfMenuCallManager::Get().SetCallContextEventHandler(InCallContext, InObjHandle);
}

void GfMenuObj::AddResultCallContext(ui::ObjHandle InObjHandle, uint32 InValue1, uint32 InValue2)
{
	GfMenuGameEvent_CallContextResult ResultEvent;

	ResultEvent.Result.Value1 = InValue1;
	ResultEvent.Result.Value2 = InValue2;

	ui::Manager::Get().RequestGameEvent(InObjHandle, ResultEvent);
}

void GfMenuObj::AttachExternalCall(GfMenuCallContextType InType, ui::ObjHandle InObjHandle)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return;
	}

	GfMenuCallManager::Get().AttachCall(InType, InObjHandle);
}

void GfMenuObj::DetachExternalCall(GfMenuCallContextType InType)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return;
	}

	GfMenuCallManager::Get().DetachCall(InType);
}

ui::ObjHandle GfMenuObj::GetAttachedObj(GfMenuCallContextType InType)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return ui::ObjHandle();
	}

	return GfMenuCallManager::Get().GetAttachedObj(InType);
}

GfMenuStrHandle GfMenuObj::RegisterString(const ui::Str& InStr)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return GfMenuStrHandle();
	}

	return GfMenuCallManager::Get().RegisterString(InStr);
}

void GfMenuObj::ReleaseString(GfMenuStrHandle InHandle)
{
	if (not GfMenuCallManager::GetPtr())
	{
		return;
	}

	return GfMenuCallManager::Get().ReleaseString(InHandle);
}

const ui::Str& GfMenuObj::GetString(GfMenuStrHandle InHandle)
{
	return GfMenuCallManager::Get().GetString(InHandle);
}

void GfMenuObj::SetText(ui::ObjAcc InObjAcc, GfMenuStrHandle InTextStrHandle)
{
	InObjAcc.SetText(GetString(InTextStrHandle));

	ReleaseString(InTextStrHandle);
}

void GfMenuObj::RegisterFSLayerObj(uint16 InLayerId, ui::ObjHandle InObjHandle)
{
	GfMenuFullscreen::RegisterLayerObj(InLayerId, InObjHandle);
}

void GfMenuObj::RegisterFSLayerParam(uint16 InLayerId, const void* InData, uint32 InSize)
{
	GfMenuFullscreen::RegisterLayerParam(InLayerId, InData, InSize);
}

void GfMenuObj::RemoveFSLayerParam(uint16 InLayerId)
{
	GfMenuFullscreen::RemoveLayerParam(InLayerId);
}

bool GfMenuObj::GetFSLayerParam(uint16 InLayerId, void* InData, uint32 InSize)
{
	return GfMenuFullscreen::GetLayerParam(InLayerId, InData, InSize);
}

GfMenuObj::GfMenuObj(ui::ObjHandle InRootHandle)
{
	RootAcc = ui::ObjAcc(InRootHandle);
}

GfMenuObj::~GfMenuObj()
{
}

void GfMenuObj::Initialize()
{
	Flags.Set(GfMenuObjFlag_Initialize);
}

void GfMenuObj::Finalize()
{
	RootAcc = ui::ObjAcc();
	Flags.Set(GfMenuObjFlag_Finalize);
}

void GfMenuObj::Update()
{
}

void GfMenuObj::SetLayerId(uint16 InLayerId)
{
	LayerId = InLayerId;
}

ui::ObjHandle GfMenuObj::GetRootHandle() const
{
	return RootAcc.GetHandle();
}

uint16 GfMenuObj::GetLayerId() const
{
	return LayerId;
}

bool GfMenuObj::IsInitialize() const
{
	return Flags.Test(GfMenuObjFlag_Initialize);
}

bool GfMenuObj::IsFinalize() const
{
	return Flags.Test(GfMenuObjFlag_Finalize);
}
