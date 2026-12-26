#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/InlineVector.h"
#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum AlphaManagerFlag : uint8
{
	AlphaManagerFlag_Active,
	AlphaManagerFlag_COUNT,
};

MM_ENUM_BITMAP(AlphaManagerFlag, AlphaManagerFlags);

class AlphaManager : public event::IManager, public mm::Singleton<event::AlphaManager>
{
public:
	AlphaManager();
	virtual ~AlphaManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	event::AlphaObj* Search(GfObjHandle InGameObjHandle);
	void SetAlpha(GfObjHandle InGameObjHandle, event::AlphaType InType, float InAlpha, float InBelongingAlpha);

private:
	event::AlphaManagerFlags Flags;
	mm::InlineVector<event::AlphaObj*, 256> AlphaObjs;
};

MM_NAMESPACE_END()
