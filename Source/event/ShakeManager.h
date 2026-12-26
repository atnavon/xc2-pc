#pragma once

#include "event.h"

#include "IManager.h"
#include "Shaker.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum ShakeManagerFlag : uint8
{
	ShakeManagerFlag_IdleShake,
	ShakeManagerFlag_Play,
	ShakeManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ShakeManagerFlag, ShakeManagerFlags);

class ShakeManager : public event::IManager, public mm::Singleton<event::ShakeManager>
{
public:
	ShakeManager();
	virtual ~ShakeManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Create();
	void Destroy();
	void Clear();
	void Update();
	void Tail();
	void Idle();
	void Play(const char* InName, float InDuration, float InBlendInDuration, float InBlendOutDuration);
	void SetIdleShake(bool bInEnable);

private:
	event::ShakeManagerFlags Flags;
	event::Shaker Shaker;
	uint32 ShakeIndices[4] = {};
	uint32 IdleShakeIndex = 0;
};

MM_NAMESPACE_END()
