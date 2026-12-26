#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum EffectManagerFlag : uint8
{
	EffectManagerFlag_Stream,
	EffectManagerFlag_Offscreen,
	EffectManagerFlag_ReplaceMode,
	EffectManagerFlag_COUNT,
};

MM_ENUM_BITMAP(EffectManagerFlag, EffectManagerFlags);

class EffectManager : public event::IManager, public mm::Singleton<event::EffectManager>
{
public:
	EffectManager();
	virtual ~EffectManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Load(const char* InName);
	void LoadResource(const char* InPath);
	void SetEvent(const char* InName);
	void SetReplaceMode(bool bInEnable, GfAttribute InAttribute);
	void ReplaceFileName(mm::Str128& InOutName) const;
	event::EffectResource* SearchResource(const char* InName);
	void SetStreamMode(bool bInEnable);
	bool IsStreamMode() const;
	void SetOffscreenViewIndex(uint32 InViewIndex);
	uint32 GetOffscreenViewIndex() const;
	void SetOffscreenMode(bool bInEnable);
	bool IsOffscreenMode() const;
	bool IsLoading() const;
	fw::EffectPack* GetEffectPack() const;

private:
	event::EffectManagerFlags Flags;
	uint32 OffscreenViewIndex = 0;
	GfAttribute ReplaceAttribute = GfAttribute_None;
	event::EffectResource* ActiveResource = nullptr;
	mm::InlineVector<event::EffectResource*, 16> Resources;
};

MM_NAMESPACE_END()
