#include "Group.h"

#include "EventManager.h"
#include "InputLayer.h"
#include "InputManager.h"
#include "Obj.h"
#include "ObjLayout.h"
#include "ObjList.h"
#include "ResourcePack.h"
#include "Util.h"

ui::Group::Group()
{
}

ui::Group::~Group()
{
	Finalize();
}

void ui::Group::Initialize(uint32 InCapacity)
{
	if (not InCapacity)
	{
		return;
	}

	mm::Delete(ui::Mem_Proc, ObjList);

	ObjList = mm::New<ui::ObjList>(MM_TAG_ALLOC(ui::Mem_Proc));
	Roots.Initialize(ui::Mem_Proc, InCapacity);
	Inputs.Initialize(ui::Mem_Proc, InCapacity);
}

void ui::Group::Finalize()
{
	for (ui::GroupRoot& Root : Roots)
	{
		mm::SafeRelease(Root.ResourcePack);

		ReleaseInput(Root.ObjHandle);
	}

	Roots.Finalize();
	Inputs.Finalize();

	mm::SafeDelete(ui::Mem_Proc, ObjList);

	Flags.Clear();
}

void ui::Group::Suspend(bool bInSuspendApply)
{
	Flags.Set(ui::GroupFlag_SuspendUpdate);

	if (bInSuspendApply)
	{
		Flags.Set(ui::GroupFlag_SuspendApply);
	}

	for (ui::GroupInput& Input : Inputs)
	{
		if (Input.InputHandle)
		{
			ui::InputManager::Get().SetInputSuspend(Input.InputHandle, true);
		}
	}
}

void ui::Group::Resume()
{
	Flags.Clear(ui::GroupFlag_SuspendUpdate);
	Flags.Clear(ui::GroupFlag_SuspendApply);

	for (ui::GroupInput& Input : Inputs)
	{
		if (Input.InputHandle)
		{
			ui::InputManager::Get().SetInputSuspend(Input.InputHandle, false);
		}
	}
}

void ui::Group::Update()
{
	if (not ObjList)
	{
		return;
	}

	if (Flags.Test(ui::GroupFlag_SuspendUpdate))
	{
		return;
	}

	for (auto Iter = Roots.Iter(); Iter; ++Iter)
	{
		ui::GroupRoot& Root = *Iter;

		if (Root.bTerminate and Root.bRelease)
		{
			bool bRelease = false;

			if (not Root.ReleaseFrameCounter)
			{
				ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(Root.ObjHandle);

				if (LayoutObj->IsTerminateAll())
				{
					ObjList->ReleaseObj(Root.Name);

					ui::EventManager::Get().PushGameEvent(ui::GameEvent_RootLayoutTerm(), Root.ObjHandle);

					Root.ObjHandle = ui::ObjHandle();
					Root.ReleaseFrameCounter = 2;
				}
			}
			else
			{
				--Root.ReleaseFrameCounter;
				bRelease = not Root.ReleaseFrameCounter;
			}

			if (bRelease)
			{
				Root.ResourcePack->Release();

				Iter.RemoveCurrent();
			}
		}
	}

	ObjList->Update();
}

void ui::Group::Apply()
{
	if (not ObjList)
	{
		return;
	}

	if (Flags.Test(ui::GroupFlag_SuspendApply))
	{
		return;
	}

	if (Flags.Test(ui::GroupFlag_Hide))
	{
		for (ui::GroupRoot& Root : Roots)
		{
			ui::Obj* Obj = ui::Util::GetObj(Root.ObjHandle);

			Root.bCacheDisp = Obj->IsDisp();

			Obj->SetDisp(false);
		}
	}

	ObjList->Apply();

	if (Flags.Test(ui::GroupFlag_Hide))
	{
		for (ui::GroupRoot& Root : Roots)
		{
			ui::Obj* Obj = ui::Util::GetObj(Root.ObjHandle);

			Obj->SetDisp(Root.bCacheDisp);
		}
	}
}

void ui::Group::TerminateAll(bool bInRelease)
{
	for (ui::GroupRoot& Root : Roots)
	{
		ReleaseInput(Root.ObjHandle);
		ReadyTerminate(Root.ObjHandle);

		Root.bTerminate = true;
		Root.bRelease = bInRelease;
	}
}

void ui::Group::SetDisp(bool bInDisp)
{
	Flags.Set(ui::GroupFlag_Hide, not bInDisp);
}

ui::ObjHandle ui::Group::SearchObj(const char* InName) const
{
	if (not ObjList)
	{
		return ui::ObjHandle();
	}

	return ObjList->Search(ui::Name(InName));
}

void ui::Group::ReadyTerminate(ui::ObjHandle InObjHandle)
{
	ui::Obj* Obj = ui::Util::GetObj(InObjHandle);

	if (Obj->IsEvent())
	{
		ui::EventManager::Get().PushObjEvent(ui::ObjEvent_Terminate(), InObjHandle);
	}
	else
	{
		Obj->SetTerm();
	}

	if (Obj->GetType() == ui::ObjType_Layout)
	{
		ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(InObjHandle);

		for (ui::Obj* ChildObj : LayoutObj->GetObjList().GetObjects())
		{
			ReadyTerminate(ChildObj->GetHandle());
		}
	}
}

bool ui::Group::IsAssignedLayer(const char* InName, uint16 InLayerId) const
{
	ui::ObjHandle ObjHandle = SearchObj(InName);

	if (not ObjHandle)
	{
		return false;
	}

	for (const ui::GroupRoot& Root : Roots)
	{
		if (Root.ObjHandle == ObjHandle)
		{
			return Root.LayerId == InLayerId;
		}
	}

	return false;
}

ui::ObjHandle ui::Group::RegisterObj(ui::Obj* InObj, const char* InName, uint16 InLayerId, ui::ResourcePack* InResourcePack)
{
	if (not ObjList)
	{
		return ui::ObjHandle();
	}

	ui::ObjHandle ObjHandle = ObjList->RegisterObj(InObj);

	if (not ObjHandle)
	{
		return ui::ObjHandle();
	}

	ui::GroupRoot& Root = Roots.Add();

	Root.ObjHandle = ObjHandle;
	Root.Name = InName;
	Root.LayerId = InLayerId;
	Root.ResourcePack = InResourcePack;

	InResourcePack->AddRef();

	return ObjHandle;
}

void ui::Group::TerminateObj(const char* InName, bool bInRelease)
{
	ui::ObjHandle ObjHandle = SearchObj(InName);

	if (not ObjHandle)
	{
		return;
	}

	for (ui::GroupRoot& Root : Roots)
	{
		if (Root.ObjHandle == ObjHandle)
		{
			if (not Root.bTerminate)
			{
				ReleaseInput(Root.ObjHandle);
				ReadyTerminate(Root.ObjHandle);
				Root.bTerminate = true;
				Root.bRelease = bInRelease;
			}

			return;
		}
	}
}

void ui::Group::ReleaseObj(const char* InName)
{
	ui::ObjHandle ObjHandle = SearchObj(InName);

	if (not ObjHandle)
	{
		return;
	}

	for (ui::GroupRoot& Root : Roots)
	{
		if (Root.ObjHandle == ObjHandle)
		{
			Root.bRelease = true;

			return;
		}
	}
}

void ui::Group::AttachInput(const char* InName, ui::InputLayer* InInputLayer)
{
	ui::ObjHandle ObjHandle = SearchObj(InName);

	if (not ObjHandle)
	{
		return;
	}

	ui::Obj* InputObj = ui::Util::GetObj(InInputLayer->GetObjHandle());
	ui::InputHandle InputHandle = ui::InputManager::Get().RegisterInputLayer(InInputLayer, mm::Str64::Format("%s_%s", InName, InputObj->GetName()));

	if (not InputHandle)
	{
		return;
	}

	ui::GroupInput& Input = Inputs.Add();

	Input.ObjHandle = ObjHandle;
	Input.InputHandle = InputHandle;
	Input.InputLayer = InInputLayer;
}

void ui::Group::ReleaseInput(ui::ObjHandle InObjHandle)
{
	for (auto Iter = Inputs.Iter(); Iter; ++Iter)
	{
		ui::GroupInput& Input = *Iter;

		if (Input.ObjHandle == InObjHandle)
		{
			if (Input.InputHandle)
			{
				ui::InputManager::Get().ReleaseInputLayer(Input.InputHandle);
			}

			Iter.RemoveCurrent();
		}
	}
}

const ui::ObjList& ui::Group::GetObjList() const
{
	return *ObjList;
}

bool ui::Group::IsTerminating(const char* InName) const
{
	ui::ObjHandle ObjHandle = SearchObj(InName);

	if (not ObjHandle)
	{
		return false;
	}

	for (const ui::GroupRoot& Root : Roots)
	{
		if (Root.ObjHandle == ObjHandle)
		{
			return Root.bTerminate;
		}
	}

	return false;
}

bool ui::Group::IsActiveLayer(uint16 InLayerId) const
{
	for (const ui::GroupRoot& Root : Roots)
	{
		if (Root.LayerId == InLayerId)
		{
			return true;
		}
	}

	return false;
}

bool ui::Group::IsTerminated() const
{
	return Roots.IsEmpty();
}
