#pragma once

#include "btl.h"

MM_NAMESPACE(btl)

enum AIScriptState : uint8
{
	AIScriptState_None,
	AIScriptState_Start,
	AIScriptState_Load,
	AIScriptState_Run,
	AIScriptState_End,
	AIScriptState_Reload,
};

struct AIScript
{
	btl::AIScriptState State = btl::AIScriptState_None;
	uint32 RefCount = 0;
	const char* Name = nullptr;
};

class AIScriptManager
{
public:
	AIScriptManager();
	~AIScriptManager();
	void Update(const fw::UpdateInfo& InUpdateInfo);
	bool Start(const char* InName);
	bool End(const char* InName);
	bool Reload(const char* InName);
	void UpdateStart(uint32 InIndex);
	void UpdateLoad(uint32 InIndex);
	void UpdateEnd(uint32 InIndex);
	void UpdateReload(uint32 InIndex);
	btl::AIScript* Search(const char* InName);
	btl::AIScript* SearchEmpty();

private:
	static constexpr uint32 SCRIPT_MAX = 32;

	btl::AIScript Scripts[SCRIPT_MAX];
};

MM_NAMESPACE_END()
