#include "GfMenuFullscreen.h"

#include "GfManager.h"
#include "GfMenuFade.h"
#include "GfMenuManager.h"
#include "GfMenuObjCommonText.h"
#include "GfMenuObjOperationInfo.h"

#include "ml/SceneAccSystem.h"

#include "ui/InputManager.h"
#include "ui/Manager.h"
#include "ui/Util.h"

void GfMenuFullscreen::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	This->MainLayerDelegate.TryInvoke();
	This->SubLayerDelegate.TryInvoke();
}

void GfMenuFullscreen::ReceiveUIEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle)
{
	switch (InEvent.Type)
	{
		case GfMenuGameEvent_FullscreenSwitch::EventType:
		{
			const GfMenuGameEvent_FullscreenSwitch& Event = InEvent.As<GfMenuGameEvent_FullscreenSwitch>();

			if (This->bSwitchingAllowed)
			{
				if (Event.LayerIndex != 0)
				{
					if (This->SubLayerDelegate)
					{
						break;
					}

					This->bSwitching = true;
					This->bStackEnable = Event.bStackPush;
					This->SubLayerIndex = Event.LayerIndex;
					This->SubLayerId = Event.LayerId;
					This->SubLayerDelegate.Bind(This, &GfMenuFullscreen::SubLayerStart);
				}
				else
				{
					if (This->MainLayerDelegate)
					{
						break;
					}

					This->bSwitching = true;
					This->PendingOpenType = This->OpenType;
					This->MainLayerId = Event.LayerId;
					This->MainLayerDelegate.Bind(This, &GfMenuFullscreen::MainLayerStart);
				}
			}

			break;
		};
		case GfMenuGameEvent_FullscreenSwitchSub::EventType:
		{
			const GfMenuGameEvent_FullscreenSwitchSub& Event = InEvent.As<GfMenuGameEvent_FullscreenSwitchSub>();

			if (Event.LayerIndex != 0)
			{
				if (This->SubLayerDelegate)
				{
					break;
				}

				This->bSwitching = true;
				This->bStackEnable = true;
				This->SubLayerIndex = Event.LayerIndex;
				This->SubLayerId = Event.LayerId;
				This->SubLayerDelegate.Bind(This, &GfMenuFullscreen::SubLayerStart);
			}

			break;
		};
		case GfMenuGameEvent_FullscreenReturn::EventType:
		{
			const GfMenuGameEvent_FullscreenReturn& Event = InEvent.As<GfMenuGameEvent_FullscreenReturn>();

			if (This->bSwitchingAllowed)
			{
				GfMenuFullscreenLayer& Layer = This->Layers[Event.LayerIndex];
				uint32 LayerStackSize = Layer.StackLayerIds.GetSize();

				if (LayerStackSize)
				{
					This->bStackEnable = false;

					if (Event.LayerIndex != 0)
					{
						if (This->SubLayerDelegate)
						{
							break;
						}

						This->bSwitching = true;
						This->SubLayerIndex = Event.LayerIndex;
						This->SubLayerId = Layer.StackLayerIds[LayerStackSize - 1];
						This->SubLayerDelegate.Bind(This, &GfMenuFullscreen::SubLayerStart);
					}
					else
					{
						if (This->MainLayerDelegate)
						{
							break;
						}

						This->bSwitching = true;
						This->PendingOpenType = This->OpenType;
						This->MainLayerId = Layer.StackLayerIds[LayerStackSize - 1];
						This->MainLayerDelegate.Bind(This, &GfMenuFullscreen::MainLayerStart);
					}

					Layer.StackLayerIds.Resize(LayerStackSize - 1);
				}
				else
				{
					This->bFadeIn = true;

					for (uint32 i = Event.LayerIndex; i > 0; --i)
					{
						if (not This->Layers[i - 1].bShadow)
						{
							This->bSwitching = true;
							This->bStackEnable = true;
							This->SubLayerIndex = Event.LayerIndex;
							This->SubLayerId = 0;
							This->SubLayerDelegate.Bind(This, &GfMenuFullscreen::SubLayerStart);

							return;
						}
					}

					Close(true, true);
				}
			}

			break;
		};
		case ui::GameEvent_LayerTerm::EventType:
		{
			const ui::GameEvent_LayerTerm& Event = InEvent.As<ui::GameEvent_LayerTerm>();

			for (uint32 i = 0; i < LAYER_MAX; ++i)
			{
				if (This->Layers[i].LayerId == Event.LayerId)
				{
					This->Layers[i].LayerId = 0;

					break;
				}
			}

			break;
		}
		case GfMenuGameEvent_FullscreenClose::EventType:
		{
			const GfMenuGameEvent_FullscreenClose& Event = InEvent.As<GfMenuGameEvent_FullscreenClose>();

			if (This->bSwitchingAllowed)
			{
				Close(Event.bFadeOut, Event.bFadeIn);
			}

			break;
		}
		case GfMenuGameEvent_FullscreenClearStack::EventType:
		{
			const GfMenuGameEvent_FullscreenClearStack& Event = InEvent.As<GfMenuGameEvent_FullscreenClearStack>();

			This->Layers[Event.LayerIndex].StackLayerIds.Clear();

			break;
		}
	}
}

void GfMenuFullscreen::Open(GfMenuFullscreenType InType, bool bInFadeOut, bool bInFadeIn)
{
	if (This->PendingOpenType != GfMenuFullscreenType_None)
	{
		return;
	}

	if (This->OpenType == InType)
	{
		return;
	}

	This->bSwitching = true;
	This->PendingOpenType = InType;
	This->MainLayerId = GetScreenLayerId(InType);
	This->bFadeOut = bInFadeOut;
	This->bFadeIn = bInFadeIn;
	This->MainLayerDelegate.Bind(This, &GfMenuFullscreen::MainLayerStart);
}

void GfMenuFullscreen::Close(bool bInFadeOut, bool bInFadeIn)
{
	bool bAnyOpen = false;

	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		if (This->Layers[i].LayerId)
		{
			bAnyOpen = true;

			break;
		}
	}

	if (not bAnyOpen and This->MainLayerDelegate)
	{
		return;
	}

	GfMenuObjCommonText::Close();

	This->PendingOpenType = GfMenuFullscreenType_None;
	This->bFadeOut = bInFadeOut;
	This->bFadeIn = bInFadeIn;
	This->MainLayerDelegate.Bind(This, &GfMenuFullscreen::MainLayerStart);
}

void GfMenuFullscreen::RegisterLayerParam(uint16 InLayerId, const void* InData, uint32 InSize)
{
	MM_ASSERT(InSize <= sizeof(GfMenuFullscreenLayerParam::Data));

	for (GfMenuFullscreenLayerParam& LayerParam : This->LayerParams)
	{
		if (LayerParam.LayerId == InLayerId)
		{
			mm::Mem::Copy(LayerParam.Data, InData, InSize);

			return;
		}
	}

	if (not This->LayerParams.IsFull())
	{
		GfMenuFullscreenLayerParam& LayerParam = This->LayerParams.Add();

		LayerParam.LayerId = InLayerId;

		mm::Mem::Copy(LayerParam.Data, InData, InSize);
	}
}

void GfMenuFullscreen::RemoveLayerParam(uint16 InLayerId)
{
	This->LayerParams.RemoveWhere([InLayerId](const GfMenuFullscreenLayerParam& IterParam)
	{
		return IterParam.LayerId == InLayerId;
	});
}

bool GfMenuFullscreen::GetLayerParam(uint16 InLayerId, void* InData, uint32 InSize)
{
	for (GfMenuFullscreenLayerParam& LayerParam : This->LayerParams)
	{
		if (LayerParam.LayerId == InLayerId)
		{
			mm::Mem::Copy(InData, LayerParam.Data, InSize);

			return true;
		}
	}

	return false;
}

void GfMenuFullscreen::RegisterLayerObj(uint16 InLayerId, ui::ObjHandle InObjHandle)
{
	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		if (This->Layers[i].LayerId == InLayerId)
		{
			This->Layers[i].ObjHandle = InObjHandle;

			break;
		}
	}
}

void GfMenuFullscreen::EnableInput(uint32 InIndex)
{
	This->InputSwitcher.Enable(InIndex);
}

void GfMenuFullscreen::DisableInput()
{
	This->InputSwitcher.Disable();
}

bool GfMenuFullscreen::SetInputObj(uint32 InIndex, ui::ObjHandle InObjHandle)
{
	return This->InputSwitcher.SetInputObj(InIndex, InObjHandle);
}

void GfMenuFullscreen::SetShadowLayer(uint16 InLayerId, bool bInEnable)
{
	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		if (This->Layers[i].LayerId == InLayerId)
		{
			This->Layers[i].bShadow = bInEnable;

			break;
		}
	}
}

ui::ObjHandle GfMenuFullscreen::GetInputObj(uint32 InIndex)
{
	return This->InputSwitcher.GetInputObj(InIndex);
}

void GfMenuFullscreen::EnableSwitching()
{
	This->bSwitchingAllowed = true;
}

void GfMenuFullscreen::DisableSwitching()
{
	This->bSwitchingAllowed = false;
}

bool GfMenuFullscreen::IsSwitching()
{
	return This->bSwitching;
}

bool GfMenuFullscreen::IsOpen()
{
	return This->OpenType != GfMenuFullscreenType_None or This->MainLayerId;
}

uint32 GfMenuFullscreen::GetLayerIndex(uint16 InLayerId)
{
	if (not InLayerId)
	{
		return NO_INDEX;
	}

	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		if (This->Layers[i].LayerId == InLayerId)
		{
			return i;
		}
	}

	return NO_INDEX;
}

uint16 GfMenuFullscreen::GetScreenLayerId(GfMenuFullscreenType InType)
{
	switch (InType)
	{
		case GfMenuFullscreenType_Main:
			return GfMenuLayerId_MainMenu;
		case GfMenuFullscreenType_MainRoot:
			return GfMenuLayerId_MainRoot;
		case GfMenuFullscreenType_Title:
			return GfMenuLayerId_Title;
		case GfMenuFullscreenType_Minigame:
			return GfMenuLayerId_Minigame;
		case GfMenuFullscreenType_LevelUp:
			return GfMenuLayerId_LevelUp;
		case GfMenuFullscreenType_EventTheater:
			return GfMenuLayerId_EventTheater;
		case GfMenuFullscreenType_Options:
			return GfMenuLayerId_Options;
	}

	return GfMenuLayerId_None;
}

GfMenuFullscreen::GfMenuFullscreen()
	: InputSwitcher(INPUT_MAX)
{
	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		ResetLayer(i);
	}
}

GfMenuFullscreen::~GfMenuFullscreen()
{
}

void GfMenuFullscreen::CreateLayer(uint32 InIndex, uint16 InLayerId)
{
	if (InIndex >= LAYER_MAX)
	{
		return;
	}

	if (not InLayerId)
	{
		return;
	}

	ui::Manager::Get().CreateLayer(InLayerId);

	Layers[InIndex].LayerId = InLayerId;
}

void GfMenuFullscreen::ReleaseLayer(uint32 InIndex)
{
	if (InIndex >= LAYER_MAX)
	{
		return;
	}

	GfMenuFullscreenLayer& Layer = Layers[InIndex];

	if (not Layer.LayerId)
	{
		return;
	}

	ui::Manager::Get().ReleaseLayer(Layer.LayerId);
}

void GfMenuFullscreen::TerminateLayer(uint32 InIndex, bool bInRelease, bool bInStackPush)
{
	if (InIndex >= LAYER_MAX)
	{
		return;
	}

	GfMenuFullscreenLayer& Layer = Layers[InIndex];

	if (not Layer.LayerId)
	{
		return;
	}

	if (bInStackPush)
	{
		if (not Layer.StackLayerIds.IsFull())
		{
			Layer.StackLayerIds.Add(Layer.LayerId);
		}
	}

	ui::Manager::Get().TerminateLayer(Layer.LayerId, bInRelease);
}

void GfMenuFullscreen::ResetLayer(uint32 InIndex)
{
	GfMenuFullscreenLayer& Layer = Layers[InIndex];

	Layer.LayerId = 0;
	Layer.StackLayerIds.Clear();
	Layer.ObjHandle = ui::ObjHandle();
	Layer.bShadow = false;
}

void GfMenuFullscreen::StartProcess()
{
	if (ui::InputManager* InputManager = ui::InputManager::GetPtr())
	{
		InputManager->SetPriorityMin(ui::Util::GetGroupPriority(ui::GroupType_Dialog));
	}
}

void GfMenuFullscreen::ExitProcess(bool bInFinal)
{
	if (ui::InputManager* InputManager = ui::InputManager::GetPtr())
	{
		if (bInFinal)
		{
			InputManager->SetPriorityMin(0);
		}
		else
		{
			InputManager->SetPriorityMin(ui::Util::GetGroupPriority(ui::GroupType_Menu));
		}
	}

	if (not MainLayerDelegate and not SubLayerDelegate)
	{
		bSwitching = false;
	}

	bStackEnable = true;
}

void GfMenuFullscreen::MainLayerStart()
{
	StartProcess();

	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		TerminateLayer(i, false, false);
	}

	if (bFadeOut)
	{
		GfMenuFade::SetFade(2, FS_FADE_DURATION, mm::Col4::Black);
	}

	bFadeOut = true;
	MainLayerDelegate.Bind(this, &GfMenuFullscreen::MainLayerWaitFadeOut);
}

void GfMenuFullscreen::MainLayerWaitFadeOut()
{
	if (GfMenuManager::IsFading())
	{
		return;
	}

	ml::SceneAccSystem SceneAccSystem;

	if (PendingOpenType == GfMenuFullscreenType_None)
	{
		SceneAccSystem.SetViewRenderSkip(0, false);
	}
	else if (GfManager::IsExecModeGame())
	{
		SceneAccSystem.SetViewRenderSkip(0, true);
	}

	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		ReleaseLayer(i);
	}

	InputSwitcher.ClearInputObjects();

	MainLayerDelegate.Bind(this, &GfMenuFullscreen::MainLayerWaitRelease);
}

void GfMenuFullscreen::MainLayerWaitRelease()
{
	for (uint32 i = 0; i < LAYER_MAX; ++i)
	{
		if (Layers[i].LayerId)
		{
			return;
		}
	}

	MainLayerDelegate.Bind(this, &GfMenuFullscreen::MainLayerOpen);
}

void GfMenuFullscreen::MainLayerOpen()
{
	if (PendingOpenType != GfMenuFullscreenType_None)
	{
		CreateLayer(0, MainLayerId);
	}
	else
	{
		GfMenuObjOperationInfo::Close();
		GfMenuObjCommonText::Close();

		for (uint32 i = 0; i < LAYER_MAX; ++i)
		{
			ResetLayer(i);
		}

		LayerParams.Clear();
	}

	MainLayerOpenWaitFrameCounter = 2;
	MainLayerDelegate.Bind(this, &GfMenuFullscreen::MainLayerWaitOpen);
}

void GfMenuFullscreen::MainLayerWaitOpen()
{
	if (ui::Manager::Get().IsLoading())
	{
		return;
	}

	if (--MainLayerOpenWaitFrameCounter)
	{
		return;
	}

	if (bFadeIn)
	{
		GfMenuFade::SetFade(2, FS_FADE_DURATION, mm::Col4::Transparent);
	}

	bFadeIn = true;

	if (PendingOpenType != GfMenuFullscreenType_None)
	{
		MainLayerDelegate.Bind(this, &GfMenuFullscreen::MainLayerWaitFadeIn);
	}
	else
	{
		OpenType = GfMenuFullscreenType_None;
		PendingOpenType = GfMenuFullscreenType_None;
		MainLayerId = 0;
		MainLayerDelegate.Unbind();

		ExitProcess(true);
	}
}

void GfMenuFullscreen::MainLayerWaitFadeIn()
{
	if (GfMenuManager::IsFading())
	{
		return;
	}

	OpenType = PendingOpenType;
	PendingOpenType = GfMenuFullscreenType_None;
	MainLayerId = 0;
	MainLayerDelegate.Unbind();

	ExitProcess(false);
}

void GfMenuFullscreen::SubLayerStart()
{
	StartProcess();

	uint32 OpenLayerCount = 0;

	for (uint32 i = SubLayerIndex; i < LAYER_MAX; ++i)
	{
		if (Layers[i].LayerId)
		{
			OpenLayerCount++;
		}
	}

	if (OpenLayerCount)
	{
		for (uint32 i = SubLayerIndex; i < LAYER_MAX; ++i)
		{
			TerminateLayer(i, true, i == SubLayerIndex and bStackEnable);
		}

		SubLayerDelegate.Bind(this, &GfMenuFullscreen::SubLayerWaitRelease);
	}
	else
	{
		if (SubLayerId)
		{
			CreateLayer(SubLayerIndex, SubLayerId);
		}
		else
		{
			ResetLayer(SubLayerIndex);
		}

		SubLayerDelegate.Bind(this, &GfMenuFullscreen::SubLayerWaitOpen);
	}
}

void GfMenuFullscreen::SubLayerWaitRelease()
{
	for (uint32 i = SubLayerIndex; i < LAYER_MAX; ++i)
	{
		if (Layers[i].LayerId)
		{
			return;
		}
	}

	SubLayerDelegate.Bind(this, &GfMenuFullscreen::SubLayerOpen);
}

void GfMenuFullscreen::SubLayerOpen()
{
	if (SubLayerId)
	{
		CreateLayer(SubLayerIndex, SubLayerId);
	}
	else
	{
		ResetLayer(SubLayerIndex);
	}

	SubLayerDelegate.Bind(this, &GfMenuFullscreen::SubLayerWaitOpen);
}

void GfMenuFullscreen::SubLayerWaitOpen()
{
	if (ui::Manager::Get().IsLoading())
	{
		return;
	}

	if (not SubLayerId and SubLayerIndex)
	{
		if (ui::ObjHandle ObjHandle = Layers[SubLayerIndex - 1].ObjHandle)
		{
			ui::Manager::Get().RequestObjEvent(ObjHandle, GfMenuObjEvent_FullscreenSubLayerClosed(SubLayerIndex));
		}
	}

	SubLayerId = 0;
	SubLayerIndex = 0;
	SubLayerDelegate.Unbind();

	ExitProcess(false);
}
