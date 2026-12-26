#include "AlphaManager.h"

#include "AlphaObj.h"

event::AlphaManager::AlphaManager()
{
}

event::AlphaManager::~AlphaManager()
{
}

void event::AlphaManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Update:
		{
			Update();

			break;
		}
	}
}

void event::AlphaManager::Clear()
{
	for (event::AlphaObj* AlphaObj : AlphaObjs)
	{
		mm::Delete(event::Mem_System, AlphaObj);
	}

	AlphaObjs.Clear();
	Flags.Clear();
}

void event::AlphaManager::Update()
{
	if (not Flags.Test(event::AlphaManagerFlag_Active))
	{
		return;
	}

	for (auto Iter = AlphaObjs.Iter(); Iter; ++Iter)
	{
		event::AlphaObj* AlphaObj = *Iter;

		AlphaObj->Update();

		if (not AlphaObj->IsActive())
		{
			mm::Delete(event::Mem_System, AlphaObj);

			Iter.RemoveCurrent();
		}
	}

	if (AlphaObjs.IsEmpty())
	{
		Flags.Clear(event::AlphaManagerFlag_Active);
	}
}

event::AlphaObj* event::AlphaManager::Search(GfObjHandle InGameObjHandle)
{
	for (event::AlphaObj* AlphaObj : AlphaObjs)
	{
		if (AlphaObj->GetGameObjHandle() == InGameObjHandle)
		{
			return AlphaObj;
		}
	}

	return nullptr;
}

void event::AlphaManager::SetAlpha(GfObjHandle InGameObjHandle, event::AlphaType InType, float InAlpha, float InBelongingAlpha)
{
	event::AlphaObj* AlphaObj = Search(InGameObjHandle);

	if (not AlphaObj)
	{
		AlphaObj = mm::New<event::AlphaObj>(MM_TAG_ALLOC(event::Mem_System), InGameObjHandle);

		AlphaObjs.Add(AlphaObj);
	}

	AlphaObj->SetAlpha(InType, InAlpha, InBelongingAlpha);

	Flags.Set(event::AlphaManagerFlag_Active);
}
