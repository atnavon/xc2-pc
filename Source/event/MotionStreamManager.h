#pragma once

#include "event.h"

#include "IManager.h"

#include "mm/Singleton.h"

MM_NAMESPACE(event)

enum MotionStreamManagerFlag : uint8
{
	MotionStreamManagerFlag_Start,
	MotionStreamManagerFlag_Pause,
	MotionStreamManagerFlag_COUNT,
};

MM_ENUM_BITMAP(MotionStreamManagerFlag, MotionStreamManagerFlags);

class MotionStreamManager : public event::IManager, public mm::Singleton<event::MotionStreamManager>
{
public:
	MotionStreamManager();
	virtual ~MotionStreamManager() override;
	virtual void IManager_OnMessage(event::MessageType InType) override;
	void Clear();
	void Update();
	void Setup();
	void Start();
	void Stop();
	void LoadStream(const char* InName);
	void ChangeStream(const char* InName);
	const void* Address(const char* InPath, uint32* OutSize = nullptr) const;
	void Free(const void* InAddress) const;
	bool IsLoadingCut(float InFrame) const;
	bool IsBusy() const;

private:
	event::MotionStreamManagerFlags Flags;
	event::StreamPackMemory* PackMemory = nullptr;
};

MM_NAMESPACE_END()
