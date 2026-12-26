#include "LodManager.h"

#include "LodObj.h"

event::LodManager::LodManager()
{
}

event::LodManager::~LodManager()
{
}

void event::LodManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_EndScene:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
	}
}

void event::LodManager::Clear()
{
	for (event::LodObj* LodObj : Objects)
	{
		LodObj->Clear();

		mm::Delete(event::Mem_System, LodObj);
	}

	Objects.Clear();
}

void event::LodManager::PlayAnimation(uint32 InLodId, bool bInReverse, bool bInReset)
{
	event::LodObj* LodObj = SearchObj(InLodId);

	if (not LodObj)
	{
		LodObj = mm::New<event::LodObj>(MM_TAG_ALLOC(event::Mem_System), InLodId);

		Objects.Add(LodObj);
	}

	LodObj->PlayAnimation(bInReverse, bInReset);
}

void event::LodManager::SetSwitch(uint32 InLodId, uint32 InSwitchId)
{
	event::LodObj* LodObj = SearchObj(InLodId);

	if (not LodObj)
	{
		LodObj = mm::New<event::LodObj>(MM_TAG_ALLOC(event::Mem_System), InLodId);

		Objects.Add(LodObj);
	}

	LodObj->SetSwitch(InSwitchId);
}

event::LodObj* event::LodManager::SearchObj(uint32 InLodId)
{
	for (event::LodObj* LodObj : Objects)
	{
		if (InLodId == LodObj->GetLodId())
		{
			return LodObj;
		}
	}

	return nullptr;
}
