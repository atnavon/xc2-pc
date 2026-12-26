#include "AIManager.h"

#include "AIData.h"

#include "gf/GfBdat_BTL_Ai.h"
#include "gf/GfObjManager.h"

void btl::AIManager::Update(const fw::UpdateInfo& InUpdateInfo)
{
	for (btl::AIData* Data : This->Items)
	{
		Data->Update(InUpdateInfo);
	}

	This->ScriptManager.Update(InUpdateInfo);
}

void btl::AIManager::Register(GfObjHandle InObjHandle, uint32 InId)
{
	btl::AIData* AIData = mm::New<btl::AIData>(MM_TAG_ALLOC(fw::Mem_Proc), InObjHandle, InId);

	This->Items.Add(AIData);

	if (const char* ScriptName = mm::String::NullIfEmpty(BTL_Ai_Script(InId)))
	{
		This->ScriptManager.Start(ScriptName);
	}
}

void btl::AIManager::Unregister(GfObjHandle InObjHandle)
{
	for (auto Iter = This->Items.Iter(); Iter; ++Iter)
	{
		btl::AIData* AIData = *Iter;

		if (AIData->GetObjHandle() == InObjHandle)
		{
			if (const char* ScriptName = mm::String::NullIfEmpty(BTL_Ai_Script(AIData->GetId())))
			{
				This->ScriptManager.End(ScriptName);
			}

			mm::Delete(fw::Mem_Proc, AIData);

			Iter.RemoveCurrent();

			break;
		}
	}
}

btl::AIData* btl::AIManager::GetDataByObjHandle(GfObjHandle InObjHandle)
{
	for (btl::AIData* AIData : This->Items)
	{
		if (AIData->GetObjHandle() == InObjHandle)
		{
			return AIData;
		}
	}

	return nullptr;
}

btl::AIData* btl::AIManager::GetDataById(uint32 InId, uint32 InIndex)
{
	uint32 Count = 0;

	for (btl::AIData* AIData : This->Items)
	{
		if (AIData->GetId() == InId)
		{
			if (Count == InIndex)
			{
				return AIData;
			}

			Count++;
		}
	}

	return nullptr;
}

uint32 btl::AIManager::GetCountById(uint32 InId)
{
	uint32 Count = 0;

	for (btl::AIData* AIData : This->Items)
	{
		if (AIData->GetId() == InId)
		{
			Count++;
		}
	}

	return Count;
}

btl::AIManager::AIManager()
{
	GfObjManager::AddListener(this, GfObjEventType_DestroyBegin);
}

btl::AIManager::~AIManager()
{
	GfObjManager::RemoveListener(this);
}

void btl::AIManager::IGfObjListener_OnEvent(GfObjEventType InType, GfObjHandle InObjHandle, GfObjType InObjType)
{
	if (InType == GfObjEventType_DestroyBegin)
	{
		Unregister(InObjHandle);
	}
}
