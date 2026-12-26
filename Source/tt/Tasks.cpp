#include "Tasks.h"

tt::TaskSystem::TaskSystem(uint32 InStride, uint32 InCount)
{
	WorkBuffer = mm::Calloc(MM_TAG_ALLOC(GfMem_Program), InStride * InCount);
	Stride = InStride;
	Count = InCount;

	for (uint32 i = 0; i < Count; ++i)
	{
		tt::TaskBase* Task = mm::Mem::Stride<tt::TaskBase>(WorkBuffer, Stride, i);

		mm::Construct(Task);

		FreeTasks.Add(Task);
	}
}

tt::TaskSystem::~TaskSystem()
{
	for (uint32 i = 0; i < Count; ++i)
	{
		tt::TaskBase* Task = mm::Mem::Stride<tt::TaskBase>(WorkBuffer, Stride, i);

		mm::Destruct(Task);
	}

	mm::Free(GfMem_Program, WorkBuffer);
}

void tt::TaskSystem::Reset()
{
	while (tt::TaskBase* Task = ActiveTasks.PopFront())
	{
		Task->MoveCallback = nullptr;
		Task->DrawCallback = nullptr;

		FreeTasks.Add(Task);
	}

	ProcessNextTask = nullptr;
}

void tt::TaskSystem::Move()
{
	tt::TaskBase* IterTask = ActiveTasks.GetHead();

	while (IterTask)
	{
		ProcessNextTask = ActiveTasks.GetNext(IterTask);

		IterTask->MoveCallback.TryInvoke(IterTask);

		IterTask = ProcessNextTask;
	}
}

void tt::TaskSystem::Draw()
{
	tt::TaskBase* IterTask = ActiveTasks.GetHead();

	while (IterTask)
	{
		ProcessNextTask = ActiveTasks.GetNext(IterTask);

		IterTask->DrawCallback.TryInvoke(IterTask);

		IterTask = ProcessNextTask;
	}
}

tt::TaskBase* tt::TaskSystem::AddTask()
{
	tt::TaskBase* Task = FreeTasks.PopFront();

	if (Task)
	{
		ActiveTasks.Add(Task);
	}

	return Task;
}

tt::TaskBase* tt::TaskSystem::EnumTask(tt::TaskBase* InTask)
{
	if (not InTask)
	{
		return ActiveTasks.GetHead();
	}
	else
	{
		return ActiveTasks.GetNext(InTask);
	}
}

void tt::TaskSystem::RemoveTask(tt::TaskBase* InTask)
{
	if (ProcessNextTask == InTask)
	{
		ProcessNextTask = ActiveTasks.GetNext(InTask);
	}

	ActiveTasks.Remove(InTask);
	FreeTasks.Add(InTask);

	InTask->MoveCallback = nullptr;
	InTask->DrawCallback = nullptr;
}
