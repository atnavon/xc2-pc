#pragma once

#include "event.h"

#include "IResourceListener.h"

#include "mm/InlineString.h"

MM_NAMESPACE(event)

enum EffectResourceFlag : uint8
{
	EffectResourceFlag_Loading,
	EffectResourceFlag_COUNT,
};

MM_ENUM_BITMAP(EffectResourceFlag, EffectResourceFlags);

class EffectResource : public IResourceListener
{
public:
	explicit EffectResource(const char* InName);
	virtual ~EffectResource() override;
	virtual void IResourceListener_OnNotify(const event::ResourceNotifyParams& InParams) override;
	const char* GetName() const;
	fw::EffectPack* GetEffectPack() const;
	bool IsLoading();

private:
	event::EffectResourceFlags Flags;
	fw::EffectPack* EffectPack = nullptr;
	mm::Str64 Name;
};

MM_NAMESPACE_END()
