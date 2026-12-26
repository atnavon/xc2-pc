#include "WorkRootState.h"

#include "App.h"
#include "Device.h"
#include "DeviceGraphics.h"
#include "WorkControl.h"
#include "WorkCpu.h"
#include "WorkObj.h"
#include "WorkRoot.h"
#include "WorkSystem.h"
#include "WorkUtil.h"

#include "mm/MemManager.h"

static constexpr uint32 WID_MAX = 2048;

void ml::WorkRootState::Run(const ml::WorkRootParam& InParam)
{
	ml::DeviceGraphics::SetMaxFrameRate(ml::FRAME_RATE);

	Param = InParam;

	InitializeMemory();
	Initialize();

	while (RunSingle())
	{
	}

	Finalize();
	FinalizeMemory();
}

void ml::WorkRootState::InitializeMemory()
{
	mm::PackedBufferBuilder Builder;

	Builder.ReserveRaw(Param.SystemMemorySize);
	Builder.ReserveRaw(Param.GraphicsMemorySize);

	if (Param.DebugMemorySize > 0)
	{
		Builder.ReserveRaw(Param.DebugMemorySize);
	}

	MemoryBuffer = ::malloc(Builder.GetSize());

	Builder.SetBuffer(MemoryBuffer);

	ml::Mem_System = mm::MemManager::CreateSection(nullptr, Builder.AddRaw(Param.SystemMemorySize), Param.SystemMemorySize, "MLSYSHANDLE", mm::MemSectionFlag_Multithread);
	ml::Mem_Graphics = mm::MemManager::CreateSection(nullptr, Builder.AddRaw(Param.GraphicsMemorySize), Param.GraphicsMemorySize, "MLGRAHANDLE", mm::MemSectionFlag_Multithread);

	if (Param.DebugMemorySize > 0)
	{
		ml::Mem_Debug = mm::MemManager::CreateSection(nullptr, Builder.AddRaw(Param.DebugMemorySize), Param.DebugMemorySize, "MLDEBHANDLE", mm::MemSectionFlag_Multithread);
	}

	ml::Mem_Temp = mm::CreateMemSection(ml::Mem_System, Param.TempMemorySize, "TEMP", mm::MemSectionFlag_Multithread);

	WorkMemHandle = mm::CreateMemSection(ml::Mem_System, 0x500000, "WorkStateSystem", mm::MemSectionFlag_Multithread);
}

void ml::WorkRootState::FinalizeMemory()
{
	mm::SafeDeleteMemSection(WorkMemHandle);
	mm::SafeDeleteMemSection(ml::Mem_Temp);
	mm::SafeDeleteMemSection(ml::Mem_Debug);
	mm::SafeDeleteMemSection(ml::Mem_Graphics);
	mm::SafeDeleteMemSection(ml::Mem_System);

	::free(MemoryBuffer);
}

void ml::WorkRootState::Initialize()
{
	WIDLock.Enter();

	mm::PackedBufferBuilder Builder;

	Builder.Reserve<ml::WorkObj*>(WID_MAX);
	mm::Bitmap32::Reserve(Builder, WID_MAX);

	WIDBuffer = Builder.Allocate(MM_TAG_ALLOC(WorkMemHandle));

	WIDObjects = Builder.AddMany<ml::WorkObj*>(WID_MAX);
	WIDBitmap.Initialize(Builder, WID_MAX);

	WIDLock.Leave();

	ml::WorkUtil::CreateWork<ml::WorkRoot>("WorkRoot", nullptr);

	ProcessPendingWork();

	ml::WorkCpu::Create(RootWork);
	ml::WorkControl::Create(RootWork);
	ml::WorkSystem::Create();
	ml::Device::Create();
	ml::App::Create();

	do
	{
		StandbyWork();
	}
	while (not ml::Device::Get().IsRunning());
}

void ml::WorkRootState::Finalize()
{
	mm::SafeDelete(GetWorkMem(), RootWork);

	WIDLock.Enter();

	WIDObjects = nullptr;
	WIDBitmap.Finalize();

	mm::SafeFree(WorkMemHandle, WIDBuffer);

	WIDLock.Leave();
}

void ml::WorkRootState::SetThreadedRender(bool bInEnable)
{
	MM_ASSERT(WIDObjects == nullptr);

	bThreadedRender = bInEnable;
}

bool ml::WorkRootState::IsThreadedRender()
{
	return bThreadedRender;
}

bool ml::WorkRootState::RunSingle()
{
	ml::WorkCpu::RunBeginFrame();

	StandbyWork();

	if (bThreadedRender)
	{
		ml::WorkCpu::RunBeginRender();
	}

	ml::WorkCpu::RunBeginUpdate();

	UpdateWork();

	ml::WorkCpu::RunEndUpdate();

	if (not bThreadedRender)
	{
		ml::WorkCpu::RunBeginRender();
	}

	ml::WorkCpu::RunEndRender();

	TailWork();

	ml::WorkCpu::RunEndFrame();

	EndFrameWork();

	return RootWork->GetChildren().GetSize() > 0;
}

void ml::WorkRootState::StandbyWork()
{
	ProcessPendingWork();
	ProcessPendingParentChanges();
	StandbyWork(RootWork);
}

void ml::WorkRootState::StandbyWork(ml::WorkObj* InWork)
{
	InWork->Standby();

	mm::FixedList<ml::WorkObj*>& Children = InWork->GetChildren();

	for (ml::WorkObj* Child : Children)
	{
		StandbyWork(Child);
	}

	for (auto Iter = Children.Front(); Iter; ++Iter)
	{
		ml::WorkObj* Child = *Iter;

		if (Child->GetStandbyState() == ml::WorkStandbyState_Destruct)
		{
			Iter.RemoveCurrent();

			mm::Delete(GetWorkMem(), Child);
		}
	}
}

void ml::WorkRootState::UpdateWork()
{
	UpdateWork(RootWork);
}

void ml::WorkRootState::UpdateWork(ml::WorkObj* InWork)
{
	if (InWork->ShouldUpdate())
	{
		InWork->Update();
	}

	for (ml::WorkObj* Child : InWork->GetChildren())
	{
		UpdateWork(Child);
	}
}

void ml::WorkRootState::TailWork()
{
	TailWork(RootWork);
}

void ml::WorkRootState::TailWork(ml::WorkObj* InWork)
{
	if (InWork->IsRunning())
	{
		InWork->Tail();
	}

	for (ml::WorkObj* Child : InWork->GetChildren())
	{
		TailWork(Child);
	}
}

void ml::WorkRootState::EndFrameWork()
{
	EndFrameWork(RootWork);
}

void ml::WorkRootState::EndFrameWork(ml::WorkObj* InWork)
{
	if (InWork->IsRunning())
	{
		InWork->EndFrame();
	}

	for (ml::WorkObj* Child : InWork->GetChildren())
	{
		EndFrameWork(Child);
	}
}

void ml::WorkRootState::RenderWork()
{
	ml::DeviceGraphics::RenderBegin();

	RenderWork(RootWork);

	ml::DeviceGraphics::RenderEnd();
}

void ml::WorkRootState::RenderWork(ml::WorkObj* InWork)
{
	if (InWork->IsRunning())
	{
		InWork->Render();
	}

	for (ml::WorkObj* Child : InWork->GetChildren())
	{
		RenderWork(Child);
	}
}

ml::WID ml::WorkRootState::AllocWID(ml::WorkObj* InWork)
{
	MM_SCOPED_LOCK(WIDLock);

	uint32 ObjectIndex;

	MM_ASSERT(WIDBitmap.FindNextFree(ObjectIndex));
	MM_ASSERT(WIDObjects[ObjectIndex] == nullptr);

	WIDBitmap.Set(ObjectIndex);
	WIDObjects[ObjectIndex] = InWork;

	ml::WID WID;

	WID.ObjectIndex = ObjectIndex;
	WID.Counter = WIDCounter.Next();

	return WID;
}

void ml::WorkRootState::FreeWID(ml::WID InWID)
{
	MM_SCOPED_LOCK(WIDLock);

	MM_ASSERT(WIDObjects[InWID.ObjectIndex] and WIDObjects[InWID.ObjectIndex]->GetWID() == InWID);

	WIDBitmap.Clear(InWID.ObjectIndex);
	WIDObjects[InWID.ObjectIndex] = nullptr;
}

void ml::WorkRootState::AddWork(ml::WorkObj* InWork, ml::WorkObj* InParent, bool bInTopPriority)
{
	MM_SCOPED_LOCK(PendingWorkLock);

	ml::WorkPending& Pending = PendingWorkList.Add();

	Pending.bTopPriority = bInTopPriority;
	Pending.WID = InWork->GetWID();

	if (InParent)
	{
		Pending.ParentWID = InParent->GetWID();
	}
	else
	{
		Pending.ParentWID = ml::WID();
	}
}

ml::WorkObj* ml::WorkRootState::GetWork(ml::WID InWID)
{
	if (not InWID)
	{
		return nullptr;
	}

	MM_SCOPED_LOCK(WIDLock);

	ml::WorkObj* Work = WIDObjects[InWID.ObjectIndex];

	if (not Work or Work->GetWID() != InWID)
	{
		return nullptr;
	}

	return Work;
}

bool ml::WorkRootState::ChangeParent(ml::WorkObj* InWork, ml::WorkObj* InParent)
{
	MM_ASSERT(InWork);
	MM_ASSERT(InParent);

	if (not InWork->IsRunning() or not InParent->IsRunning())
	{
		return false;
	}

	ml::WorkPendingParentChange& Entry = PendingParentChanges.Add();

	Entry.Work = InWork;
	Entry.NewParent = InParent;

	return true;
}

void ml::WorkRootState::ProcessPendingWork()
{
	MM_SCOPED_LOCK(PendingWorkLock);

	for (const ml::WorkPending& Pending : PendingWorkList)
	{
		ml::WorkObj* Work = GetWork(Pending.WID);
		ml::WorkObj* Parent = GetWork(Pending.ParentWID);

		if (Parent)
		{
			Parent->AddChild(Work, Pending.bTopPriority);
		}
		else if (RootWork)
		{
			RootWork->AddChild(Work, Pending.bTopPriority);
		}
		else
		{
			RootWork = Work;
		}
	}

	PendingWorkList.Clear();
}

void ml::WorkRootState::ProcessPendingParentChanges()
{
	for (auto Iter = PendingParentChanges.Iter(); Iter; ++Iter)
	{
		ml::WorkPendingParentChange& Entry = *Iter;

		Entry.Work->GetParent()->RemoveChild(Entry.Work);
		Entry.NewParent->AddChild(Entry.Work);

		Iter.RemoveCurrent();
	}
}

void ml::WorkRootState::ShutdownAll()
{
	if (not RootWork->IsShuttingDown())
	{
		RootWork->SetEvent(ml::WorkEventType_Shutdown);
	}
}

void ml::WorkRootState::ShutdownApp()
{
	if (ml::App* App = ml::App::GetPtr())
	{
		if (not App->IsShuttingDown())
		{
			App->SetEvent(ml::WorkEventType_Shutdown);
		}
	}
}
