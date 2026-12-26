#include "GfReqManager.h"

#include "GfManager.h"
#include "GfReqSmallComManager.h"

#include "ml/MicroThread.h"

void GfReqManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	if (not This)
	{
		return;
	}

	This->UpdateInfo = InUpdateInfo;

	ml::MicroThread::UpdateGroup(This->MicroGroup);

	This->SmallComManager->Update(InUpdateInfo);
}

void GfReqManager::UpdateCommands()
{
	while (true)
	{
		while (not This->CommandQueue.IsEmpty())
		{
			GfReqCommandInfo& CommandInfo = This->CommandQueue[0];

			CommandInfo.Callback(CommandInfo.Param);

			mm::Delete(GfMem_Program, CommandInfo.Param);

			This->CommandQueue.RemoveAt(0);

			GfSleepTicks();
		}

		if (GfManager::IsDestroyNow())
		{
			break;
		}

		GfSleepTicks();
	}
}

void GfReqManager::UpdateMicroThreadEntry()
{
	This->UpdateCommands();
	This->MicroThread = ml::MICROTHREAD();
}

GfReqHandle GfReqManager::AddCommand(void* InParam, GfReqCallback InCallback)
{
	if (This->bTerminate)
	{
		mm::Delete(GfMem_Program, InParam);

		return GfReqHandle();
	}

	GfReqCommandInfo& CommandInfo = This->CommandQueue.PushBack();

	CommandInfo.Handle.Id = This->ReqHandleCounter.Next();
	CommandInfo.Param = InParam;
	CommandInfo.Callback = InCallback;

	return CommandInfo.Handle;
}

void GfReqManager::TerminateCommand()
{
	This->bTerminate = true;
}

bool GfReqManager::IsValid(GfReqHandle InHandle)
{
	if (not InHandle)
	{
		return false;
	}

	for (const GfReqCommandInfo& CommandInfo : This->CommandQueue)
	{
		if (CommandInfo.Handle == InHandle)
		{
			return true;
		}
	}

	return false;
}

bool GfReqManager::IsExistCommand(GfReqCallback InCallback)
{
	if (InCallback)
	{
		for (const GfReqCommandInfo& CommandInfo : This->CommandQueue)
		{
			if (CommandInfo.Callback == InCallback)
			{
				return true;
			}
		}
	}
	else
	{
		if (not This->CommandQueue.IsEmpty())
		{
			return true;
		}
	}

	return This->SmallComManager->IsExistCommand();
}

const fw::UpdateInfo& GfReqManager::GetUpdateInfo()
{
	return This->UpdateInfo;
}

GfReqManager::GfReqManager()
{
	MicroGroup = ml::MicroThread::CreateGroup();
	MicroThread = ml::MicroThread::CreateThread(MicroGroup, ml::MicroThreadCallback(UpdateMicroThreadEntry), "Game request");
	SmallComManager = mm::New<GfReqSmallComManager>(MM_TAG_ALLOC(GfMem_Initial));
}

GfReqManager::~GfReqManager()
{
	while (MicroThread)
	{
		GfSleepTicks();
	}

	if (MicroGroup)
	{
		ml::MicroThread::ReleaseGroup(MicroGroup);

		MicroGroup = ml::MICROGROUP();
	}

	while (GfReqSmallComManager::IsExistCommand())
	{
		GfSleepTicks();
	}

	mm::SafeDelete(GfMem_Initial, SmallComManager);
}
