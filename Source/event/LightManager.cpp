#include "LightManager.h"

#include "CameraManager.h"
#include "Extend.h"
#include "LightObj.h"
#include "ResourceManager.h"

#include "fw/Camera.h"

#include "mm/InlineString.h"

event::LightManager::LightManager()
{
}

event::LightManager::~LightManager()
{
}

void event::LightManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
		case event::MessageType_Tail:
		{
			Update();

			break;
		}
	}
}

void event::LightManager::Clear()
{
	for (uint32 i = 0; i < ml::RENDER_VIEW_MAX; ++i)
	{
		mm::SafeDelete(event::Mem_System, Lights[i]);
	}

	Flags.Clear();
}

void event::LightManager::Update()
{
	for (uint32 i = 1; i < ml::RENDER_VIEW_MAX; ++i)
	{
		if (event::LightObj* Light = Lights[i])
		{
			if (Light->IsPlaying())
			{
				Light->SetPosition(event::CameraManager::Get().GetViewCamera(i)->GetEye());
			}
		}
	}
}

void event::LightManager::LoadResource(const char* InPath)
{
	if (Flags.Test(event::LightManagerFlag_Stream))
	{
		return;
	}

	event::ResourceManager::Get().Load(event::Extend::Lgt(InPath), nullptr, true);
}

void event::LightManager::Load(const char* InName)
{
	const char* Path = event::Extend::Lgt(mm::Str256::Format(EVENT_PATH, InName));

	event::ResourceManager::Get().Load(Path, nullptr, false);
}

void event::LightManager::Play(const char* InName)
{
	Stop();

	mm::Str256 Path = mm::Str256::Format(EVENT_PATH, InName);
	const void* BinData = event::ResourceManager::Get().Address(event::Extend::Lgt(Path));

	if (BinData)
	{
		Lights[0] = mm::New<event::LightObj>(MM_TAG_ALLOC(event::Mem_System));
		Lights[0]->Play(BinData, Path, 0);
	}
}

void event::LightManager::Stop()
{
	mm::SafeDelete(event::Mem_System, Lights[0]);
}

void event::LightManager::LoadOffscreen(uint32 InViewIndex)
{
	event::ResourceManager::Get().Load(event::Extend::Lgt(OFFSCREEN_PATH), nullptr, false);
}

void event::LightManager::PlayOffscreen(uint32 InViewIndex)
{
	if (InViewIndex == 0)
	{
		return;
	}

	if (Lights[InViewIndex])
	{
		return;
	}

	const void* BinData = event::ResourceManager::Get().Address(event::Extend::Lgt(OFFSCREEN_PATH));

	if (BinData)
	{
		Lights[InViewIndex] = mm::New<event::LightObj>(MM_TAG_ALLOC(event::Mem_System));
		Lights[InViewIndex]->Play(BinData, OFFSCREEN_PATH, InViewIndex);
	}
}

void event::LightManager::StopOffscreen()
{
	for (uint32 i = 1; i < ml::RENDER_VIEW_MAX; ++i)
	{
		mm::SafeDelete(event::Mem_System, Lights[i]);
	}
}

void event::LightManager::SetStreamMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::LightManagerFlag_Stream);
	}
	else
	{
		Flags.Clear(event::LightManagerFlag_Stream);
	}
}

bool event::LightManager::IsStreamMode() const
{
	return Flags.Test(event::LightManagerFlag_Stream);
}
