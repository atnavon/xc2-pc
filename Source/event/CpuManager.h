#pragma once

#include "event.h"

#include "IManager.h"

#include "ml/Timer.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum CpuManagerFlag : uint8
{
	CpuManagerFlag_Start,
	CpuManagerFlag_Pause,
	CpuManagerFlag_Background,
	CpuManagerFlag_COUNT,
};

MM_ENUM_BITMAP(CpuManagerFlag, CpuManagerFlags);

class CpuManager : public event::IManager, public mm::Singleton<event::CpuManager>
{
public:
	CpuManager();
	virtual ~CpuManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Update();
	void Tail();
	void Start();
	void End();
	void Pause(bool bInEnable);
	void SetBackground(bool bInEnable);
	float CalcCpuFrame() const;
	float GetFrame() const;
	bool IsPause() const;

private:
	event::CpuManagerFlags Flags;
	float Frame = 0.0f;
	float NextFrame = 0.0f;
	float StartFrame = 0.0f;
	float PauseFrame = 0.0f;
	ml::Timer Timer;
};

MM_NAMESPACE_END()
