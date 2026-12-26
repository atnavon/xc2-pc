#include "GfMenuCallManager.h"

#include "GfMenuObj.h"

#include "ui/IGameEventListener.h"
#include "ui/Manager.h"

void GfMenuCallManager::PostUpdate(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	for (auto Iter = This->CallContextInfos.Iter(); Iter; ++Iter)
	{
		GfMenuCallContextInfo& CallContextInfo = *Iter;
		GfMenuCallContext* CallContext = CallContextInfo.CallContext;

		if (CallContext->IsTerm() or CallContext->GetRefCount() == 1)
		{
			CallContext->Release();

			Iter.RemoveCurrent();
		}
	}
}

void GfMenuCallManager::ReceiveUIEvent(const ui::GameEvent& InEvent, ui::ObjHandle InObjHandle)
{
	switch (InEvent.Type)
	{
		case GfMenuGameEvent_CallContextResult::EventType:
		{
			const GfMenuGameEvent_CallContextResult& Event = InEvent.As<GfMenuGameEvent_CallContextResult>();

			for (GfMenuCallContextInfo& CallContextInfo : This->CallContextInfos)
			{
				GfMenuCallContext* CallContext = CallContextInfo.CallContext;

				if (CallContext->GetObjHandle() == InObjHandle)
				{
					CallContext->AddResult(Event.Result);

					if (CallContextInfo.EventObjHandle)
					{
						ui::Manager::Get().RequestObjEvent(CallContextInfo.EventObjHandle, GfMenuObjEvent_CallContextResult(CallContext->GetId(), CallContext->GetType(), Event.Result));
					}
				}
			}

			break;
		}
		case GfMenuGameEvent_CallContextTerm::EventType:
		{
			for (auto Iter = This->CallContextInfos.Iter(); Iter; ++Iter)
			{
				GfMenuCallContextInfo& CallContextInfo = *Iter;
				GfMenuCallContext* CallContext = CallContextInfo.CallContext;

				if (CallContext->GetObjHandle() == InObjHandle)
				{
					if (CallContextInfo.EventObjHandle)
					{
						ui::Manager::Get().RequestObjEvent(CallContextInfo.EventObjHandle, GfMenuObjEvent_CallContextTerm(CallContext->GetId(), CallContext->GetType()));
					}

					CallContext->Terminate();
					CallContext->Release();

					Iter.RemoveCurrent();

					break;
				}
			}

			break;
		}
	}
}

GfMenuCallManager::GfMenuCallManager()
{
}

GfMenuCallManager::~GfMenuCallManager()
{
	for (GfMenuCallContextInfo& CallContextInfo : This->CallContextInfos)
	{
		mm::Release(CallContextInfo.CallContext);
	}
}

void GfMenuCallManager::AttachCall(GfMenuCallContextType InType, ui::ObjHandle InObjHandle)
{
	CallObjHandles[InType] = InObjHandle;
}

void GfMenuCallManager::DetachCall(GfMenuCallContextType InType)
{
	CallObjHandles[InType] = ui::ObjHandle();
}

bool GfMenuCallManager::CanCall(GfMenuCallContextType InType)
{
	return CallObjHandles[InType] != ui::ObjHandle();
}

ui::ObjHandle GfMenuCallManager::GetAttachedObj(GfMenuCallContextType InType)
{
	return CallObjHandles[InType];
}

void GfMenuCallManager::StartCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType, ui::ObjHandle InObjHandle)
{
	if (CallContextInfos.IsFull())
	{
		return;
	}

	if (InCallContext->IsActive() and not InCallContext->IsTerm())
	{
		return;
	}

	for (GfMenuCallContextInfo& CallContextInfo : CallContextInfos)
	{
		if (CallContextInfo.CallContext->GetId() == InCallContext->GetId())
		{
			CallContextInfo.CallContext->Setup(InObjHandle, InType);

			return;
		}
	}

	InCallContext->Setup(InObjHandle, InType);
	InCallContext->AddRef();

	GfMenuCallContextInfo& CallContextInfo = CallContextInfos.Add();

	CallContextInfo.CallContext = InCallContext;
	CallContextInfo.EventObjHandle = ui::ObjHandle();
}

void GfMenuCallManager::NextCallContext(GfMenuCallContext* InCallContext, GfMenuCallContextType InType)
{
	if (InCallContext->IsActive())
	{
		InCallContext->CallNext(InType);
	}
}

void GfMenuCallManager::SetCallContextEventHandler(GfMenuCallContext* InCallContext, ui::ObjHandle InObjHandle)
{
	for (GfMenuCallContextInfo& CallContextInfo : CallContextInfos)
	{
		if (CallContextInfo.CallContext->GetId() == InCallContext->GetId())
		{
			CallContextInfo.EventObjHandle = InObjHandle;

			return;
		}
	}
}

GfMenuStrHandle GfMenuCallManager::RegisterString(const ui::Str& InStr)
{
	return StringLinker.RegisterString(InStr);
}

void GfMenuCallManager::ReleaseString(GfMenuStrHandle InHandle)
{
	StringLinker.ReleaseString(InHandle);
}

const ui::Str& GfMenuCallManager::GetString(GfMenuStrHandle InHandle) const
{
	return StringLinker.GetString(InHandle);
}

GfMenuStringLinker& GfMenuCallManager::GetStringLinker()
{
	return StringLinker;
}
