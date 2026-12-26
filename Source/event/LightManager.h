#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum LightManagerFlag : uint8
{
	LightManagerFlag_Stream,
	LightManagerFlag_COUNT,
};

MM_ENUM_BITMAP(LightManagerFlag, LightManagerFlags);

class LightManager : public event::IManager, public mm::Singleton<event::LightManager>
{
public:
	LightManager();
	virtual ~LightManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void LoadResource(const char* InPath);
	void Load(const char* InName);
	void Play(const char* InName);
	void Stop();
	void LoadOffscreen(uint32 InViewIndex);
	void PlayOffscreen(uint32 InViewIndex);
	void StopOffscreen();
	void SetStreamMode(bool bInEnable);
	bool IsStreamMode() const;

private:
	static constexpr const char* EVENT_PATH = "event/evtlgt/%s";
	static constexpr const char* OFFSCREEN_PATH = "event/offlgt/offlgt01";

	event::LightManagerFlags Flags;
	event::LightObj* Lights[ml::RENDER_VIEW_MAX] = {};
};

MM_NAMESPACE_END()
