#include "CharaManager.h"

#include "Chara.h"
#include "Extend.h"
#include "MemoryManager.h"
#include "ModelStreamManager.h"
#include "ResourceManager.h"

#include "gf/GfGameEvent.h"

event::CharaManager::CharaManager()
{
}

event::CharaManager::~CharaManager()
{
}

void event::CharaManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		{
			Clear();

			break;
		}
	}
}

void event::CharaManager::Clear()
{
	OffscreenViewIndex = 0;
	Flags.Clear();
}

void event::CharaManager::LoadMotion(const char* InPath)
{
	if (Flags.Test(event::CharaManagerFlag_Stream))
	{
		return;
	}

	event::ResourceManager::Get().Load(event::Extend::Anm(InPath), nullptr, false);
}

void event::CharaManager::SetStreamMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CharaManagerFlag_Stream);
	}
	else
	{
		Flags.Clear(event::CharaManagerFlag_Stream);
	}
}

bool event::CharaManager::IsStreamMode() const
{
	return Flags.Test(event::CharaManagerFlag_Stream);
}

void event::CharaManager::SetOffscreenViewIndex(uint32 InViewIndex)
{
	OffscreenViewIndex = InViewIndex;
}

uint32 event::CharaManager::GetOffscreenViewIndex() const
{
	return OffscreenViewIndex;
}

void event::CharaManager::SetOffscreenMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CharaManagerFlag_Offscreen);
	}
	else
	{
		Flags.Clear(event::CharaManagerFlag_Offscreen);
	}
}

bool event::CharaManager::IsOffscreenMode() const
{
	return Flags.Test(event::CharaManagerFlag_Offscreen);
}

void event::CharaManager::SetAutoTalkMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CharaManagerFlag_AutoTalk);
	}
	else
	{
		Flags.Clear(event::CharaManagerFlag_AutoTalk);
	}
}

bool event::CharaManager::IsAutoTalkMode() const
{
	return Flags.Test(event::CharaManagerFlag_AutoTalk);
}

void event::CharaManager::SetSeamlessAction(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CharaManagerFlag_SeamlessAction);
	}
	else
	{
		Flags.Clear(event::CharaManagerFlag_SeamlessAction);
	}
}

bool event::CharaManager::IsSeamlessAction() const
{
	return Flags.Test(event::CharaManagerFlag_SeamlessAction);
}

void event::CharaManager::SetUseHood(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::CharaManagerFlag_UseHood);
	}
	else
	{
		Flags.Clear(event::CharaManagerFlag_UseHood);
	}
}

bool event::CharaManager::IsUseHood() const
{
	return Flags.Test(event::CharaManagerFlag_UseHood);
}

uint32 event::CharaManager::GetReuseIndex() const
{
	return ReuseIndex;
}

void event::CharaManager::LoadModelStream(float InCutFrame, const char* InPath, uint32 InViewIndex)
{
	if (not Flags.Test(event::CharaManagerFlag_Stream))
	{
		return;
	}

	if (Flags.Test(event::CharaManagerFlag_Offscreen))
	{
		InViewIndex = OffscreenViewIndex;
	}

	mm::Str128 Path = InPath;

	GfGameEvent::ReplaceEquipModel(Path);

	event::ModelStreamManager::Get().Load(InCutFrame, Path, InViewIndex, Flags.Test(event::CharaManagerFlag_UseHood));
}

void event::CharaManager::LoadModelStream(float InCutFrame, event::CharaGameObjType InGameObjType, uint32 InGameObjId, uint32 InViewIndex)
{
	if (not Flags.Test(event::CharaManagerFlag_Stream))
	{
		return;
	}

	if (Flags.Test(event::CharaManagerFlag_Offscreen))
	{
		InViewIndex = OffscreenViewIndex;
	}

	event::ModelGameObjType GameObjType = event::ModelGameObjType_None;

	switch (InGameObjType)
	{
		case event::CharaGameObjType_Driver:
			GameObjType = event::ModelGameObjType_Driver;
			break;
		case event::CharaGameObjType_Blade:
			GameObjType = event::ModelGameObjType_Blade;
			break;
		case event::CharaGameObjType_Npc:
			GameObjType = event::ModelGameObjType_Npc;
			break;
		case event::CharaGameObjType_Enemy:
			GameObjType = event::ModelGameObjType_Enemy;
			break;
		default:
			return;
	}

	event::ModelStreamManager::Get().Load(InCutFrame, GameObjType, InGameObjId, InViewIndex, Flags.Test(event::CharaManagerFlag_UseHood));
}
