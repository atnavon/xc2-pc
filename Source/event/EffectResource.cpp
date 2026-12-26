#include "EffectResource.h"

#include "Extend.h"
#include "ResourceManager.h"

#include "fw/EffectPack.h"

event::EffectResource::EffectResource(const char* InName)
{
	Name = InName;

	const char* Path = event::Extend::PackEfb(mm::Str256::Format("event/evpa/%s", InName));

	event::ResourceManager::Get().Load(Path, this, false);

	Flags.Set(event::EffectResourceFlag_Loading);
}

event::EffectResource::~EffectResource()
{
	mm::Release(EffectPack);
}

void event::EffectResource::IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams)
{
	if (InParams.bSuccess)
	{
		EffectPack = fw::EffectPack::Create(InParams.Data, InParams.Size, InParams.Path, false);
	}
	else
	{
		EffectPack = nullptr;
	}

	Flags.Clear(event::EffectResourceFlag_Loading);
}

const char* event::EffectResource::GetName() const
{
	return Name;
}

fw::EffectPack* event::EffectResource::GetEffectPack() const
{
	return EffectPack;
}

bool event::EffectResource::IsLoading()
{
	return Flags.Test(event::EffectResourceFlag_Loading);
}
