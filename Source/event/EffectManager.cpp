#include "EffectManager.h"

#include "EffectResource.h"
#include "Extend.h"
#include "ResourceManager.h"

#include "gf/GfBdat_EVT_attrtype.h"

event::EffectManager::EffectManager()
{
}

event::EffectManager::~EffectManager()
{
}

void event::EffectManager::IManager_OnMessage(event::MessageType InType)
{
	switch (InType)
	{
		case event::MessageType_InitLast:
		case event::MessageType_ClearFirst:
		{
			Clear();

			break;
		}
	}
}

void event::EffectManager::Clear()
{
	for (event::EffectResource* Resource : Resources)
	{
		mm::Delete(event::Mem_System, Resource);
	}

	Resources.Clear();
	ActiveResource = nullptr;
	Flags.Clear();
	OffscreenViewIndex = 0;
	ReplaceAttribute = GfAttribute_None;
}

void event::EffectManager::Load(const char* InName)
{
	if (SearchResource(InName))
	{
		return;
	}

	event::EffectResource* Resource = mm::New<event::EffectResource>(MM_TAG_ALLOC(event::Mem_System), InName);

	Resources.Add(Resource);
}

void event::EffectManager::LoadResource(const char* InPath)
{
	if (Flags.Test(event::EffectManagerFlag_Stream))
	{
		return;
	}

	event::ResourceManager::Get().Load(event::Extend::Eva(InPath), nullptr, false);
}

void event::EffectManager::SetEvent(const char* InName)
{
	ActiveResource = SearchResource(InName);
}

void event::EffectManager::SetReplaceMode(bool bInEnable, GfAttribute InAttribute)
{
	if (bInEnable)
	{
		Flags.Set(event::EffectManagerFlag_ReplaceMode);
	}
	else
	{
		Flags.Clear(event::EffectManagerFlag_ReplaceMode);
	}

	ReplaceAttribute = InAttribute;
}

void event::EffectManager::ReplaceFileName(mm::Str128& InOutName) const
{
	if (Flags.Test(event::EffectManagerFlag_ReplaceMode))
	{
		if (ReplaceAttribute)
		{
			InOutName.Replace("dark", EVT_attrtype_name(ReplaceAttribute));
		}
	}
}

event::EffectResource* event::EffectManager::SearchResource(const char* InName)
{
	for (event::EffectResource* Resource : Resources)
	{
		if (mm::String::Equals(Resource->GetName(), InName))
		{
			return Resource;
		}
	}

	return nullptr;
}

void event::EffectManager::SetStreamMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::EffectManagerFlag_Stream);
	}
	else
	{
		Flags.Clear(event::EffectManagerFlag_Stream);
	}
}

bool event::EffectManager::IsStreamMode() const
{
	return Flags.Test(event::EffectManagerFlag_Stream);
}

void event::EffectManager::SetOffscreenViewIndex(uint32 InViewIndex)
{
	OffscreenViewIndex = InViewIndex;
}

uint32 event::EffectManager::GetOffscreenViewIndex() const
{
	return OffscreenViewIndex;
}

void event::EffectManager::SetOffscreenMode(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(event::EffectManagerFlag_Offscreen);
	}
	else
	{
		Flags.Clear(event::EffectManagerFlag_Offscreen);
	}
}

bool event::EffectManager::IsOffscreenMode() const
{
	return Flags.Test(event::EffectManagerFlag_Offscreen);
}

bool event::EffectManager::IsLoading() const
{
	for (event::EffectResource* Resource : Resources)
	{
		if (Resource->IsLoading())
		{
			return true;
		}
	}

	return false;
}

fw::EffectPack* event::EffectManager::GetEffectPack() const
{
	if (not ActiveResource)
	{
		return nullptr;
	}

	return ActiveResource->GetEffectPack();
}
