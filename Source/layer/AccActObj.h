#pragma once

#include "layer.h"

MM_NAMESPACE(layer)

class AccActObj : public mm::NoCopy
{
public:
	explicit AccActObj(layer::Obj* InObj);
	bool StartAction(const char* InName);
	bool StartAction(uint32 InIndex);
	bool StartActionID(uint32 InID);
	void StopAction();
	void SetActionTime(float InTime);
	const char* GetActionName(uint32 InIndex) const;
	uint32 GetActionCount() const;
	uint32 GetRunningActionIndex() const;
	float GetRunningActionTime() const;
	float GetActionDuration(uint32 InIndex) const;
	bool IsActionData() const;
	bool IsRunning() const;

private:
	layer::ObjActDef* ActObj = nullptr;
};

MM_NAMESPACE_END()
