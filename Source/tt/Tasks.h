#pragma once

#include "tt.h"

#include "mm/Function.h"
#include "mm/IntrusiveList.h"

MM_NAMESPACE(tt)

struct TaskBase
{
	MM_INTRUSIVE_LIST_OBJ(tt::TaskBase);

	mm::Delegate<void(tt::TaskBase*)> MoveCallback;
	mm::Delegate<void(tt::TaskBase*)> DrawCallback;
};

class TaskSystem : public mm::NoCopy
{
public:
	explicit TaskSystem(uint32 InStride, uint32 InCount);
	~TaskSystem();
	void Reset();
	void Move();
	void Draw();
	tt::TaskBase* AddTask();
	tt::TaskBase* EnumTask(tt::TaskBase* InTask);
	void RemoveTask(tt::TaskBase* InTask);

private:
	mm::IntrusiveList<tt::TaskBase> ActiveTasks;
	mm::IntrusiveList<tt::TaskBase> FreeTasks;
	uint32 Stride = 0;
	uint32 Count = 0;
	tt::TaskBase* ProcessNextTask = nullptr;
	void* WorkBuffer = nullptr;
};

MM_NAMESPACE_END()
