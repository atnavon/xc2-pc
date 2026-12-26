#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum SkipManagerFlag : uint8
{
	SkipManagerFlag_Skip,
	SkipManagerFlag_SkipVolume,
	SkipManagerFlag_SkipFast,
	SkipManagerFlag_COUNT,
};

MM_ENUM_BITMAP(SkipManagerFlag, SkipManagerFlags);

class SkipManager : public event::IManager, public mm::Singleton<event::SkipManager>
{
public:
	SkipManager();
	virtual ~SkipManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Update();
	void Tail();
	void Clear();
	void SetSkip(bool bInEnable, float InEndFrame = -1.0f);
	void SetSkipVolume(bool bInEnable);
	void SetSkipFast(bool bInEnable);
	bool IsSkip() const;
	bool IsSkipVolume() const;
	bool IsSkipFast() const;
	float GetEndFrame() const;

private:
	event::SkipManagerFlags Flags;
	float EndFrame = -1.0f;
};

MM_NAMESPACE_END()
