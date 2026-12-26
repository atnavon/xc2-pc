#include "GfReqSmallComManager.h"

#include "GfSmallCom.h"

GfSmallComHandle GfReqSmallComManager::AllocateHandle()
{
	GfSmallComHandle Handle;

	Handle.Counter = This->HandleCounter.Next();

	return Handle;
}

GfSmallComHandle GfReqSmallComManager::AddRequest(GfSmallCom* InCommand)
{
	This->Commands.Add(InCommand);

	return InCommand->GetHandle();
}

GfSmallComHandle GfReqSmallComManager::AddRequestParallel(GfSmallCom* InCommand)
{
	if (This->bUpdating)
	{
		This->PendingParallelCommands.Add(InCommand);
	}
	else
	{
		This->ParallelCommands.Add(InCommand);
	}

	return InCommand->GetHandle();
}

GfSmallCom* GfReqSmallComManager::GetCommand(GfSmallComHandle InHandle)
{
	for (GfSmallCom* Command : This->Commands)
	{
		if (Command->GetHandle() == InHandle)
		{
			return Command;
		}
	}

	for (GfSmallCom* Command : This->ParallelCommands)
	{
		if (Command->GetHandle() == InHandle)
		{
			return Command;
		}
	}

	return nullptr;
}

bool GfReqSmallComManager::IsExistCommand()
{
	return not This->Commands.IsEmpty() or not This->ParallelCommands.IsEmpty();
}

bool GfReqSmallComManager::IsExistCommandWithoutParallel()
{
	return not This->Commands.IsEmpty();
}

bool GfReqSmallComManager::IsExistCommand(GfSmallComType InType)
{
	for (GfSmallCom* Command : This->Commands)
	{
		if (Command->GetType() == InType)
		{
			return true;
		}
	}

	return false;
}

bool GfReqSmallComManager::IsExistCommand(GfSmallComHandle InHandle)
{
	if (not InHandle)
	{
		return false;
	}

	for (GfSmallCom* Command : This->Commands)
	{
		if (Command->GetHandle() == InHandle)
		{
			return true;
		}
	}

	for (GfSmallCom* Command : This->ParallelCommands)
	{
		if (Command->GetHandle() == InHandle)
		{
			return true;
		}
	}

	return false;
}

GfReqSmallComManager::GfReqSmallComManager()
{
}

GfReqSmallComManager::~GfReqSmallComManager()
{
}

void GfReqSmallComManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	bUpdating = true;

	for (uint32 i = 0; i < GfSmallComGroup_COUNT; ++i)
	{
		if (not Update(InUpdateInfo, (GfSmallComGroup)i))
		{
			break;
		}
	}

	UpdateParallel(InUpdateInfo);

	for (GfSmallCom* Command : PendingParallelCommands)
	{
		ParallelCommands.Add(Command);
	}

	PendingParallelCommands.Clear();

	bUpdating = false;
}

bool GfReqSmallComManager::Update(const fw::UpdateInfo& InUpdateInfo, GfSmallComGroup InGroup)
{
	for (auto Iter = Commands.Iter(); Iter; ++Iter)
	{
		GfSmallCom* Command = *Iter;

		if (Command->GetGroup() == InGroup)
		{
			if (Command->Update(InUpdateInfo))
			{
				mm::Delete(GfMem_Program, Command);

				Iter.RemoveCurrent();
			}

			return false;
		}
	}

	return true;
}

void GfReqSmallComManager::UpdateParallel(const fw::UpdateInfo& InUpdateInfo)
{
	for (auto Iter = ParallelCommands.Iter(); Iter; ++Iter)
	{
		GfSmallCom* Command = *Iter;

		if (CanUpdateParallel(Command))
		{
			if (Command->Update(InUpdateInfo))
			{
				mm::Delete(GfMem_Program, Command);

				Iter.RemoveCurrent();
			}
		}
	}
}

bool GfReqSmallComManager::CanUpdateParallel(GfSmallCom* InCommand) const
{
	GfObjHandle ObjHandle = InCommand->GetObjHandle();

	if (not ObjHandle)
	{
		return true;
	}

	for (GfSmallCom* Command : ParallelCommands)
	{
		if (Command == InCommand)
		{
			return true;
		}

		if ((Command->GetType() == InCommand->GetType()) and (Command->GetObjHandle() == ObjHandle))
		{
			return false;
		}
	}

	return true;
}
