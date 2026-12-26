#pragma once

#include "event.h"

MM_NAMESPACE(event)

enum CharaDynamicsUpdaterFlag : uint8
{
	CharaDynamicsUpdaterFlag_ResetDynamics,
	CharaDynamicsUpdaterFlag_ResetMovement,
	CharaDynamicsUpdaterFlag_COUNT,
};

MM_ENUM_BITMAP(CharaDynamicsUpdaterFlag, CharaDynamicsUpdaterFlags);

class CharaDynamicsUpdater : public mm::NoCopy
{
public:
	CharaDynamicsUpdater();
	~CharaDynamicsUpdater();
	void Setup(GfObjHandle InGameObjHandle);
	void Cleanup();
	void Update();
	void ResetDynamics(uint32 InFrameCount);
	void ResetDynamics(GfObjHandle InGameObjHandle);
	void ResetMovement(uint32 InFrameCount);
	void ResetMovement(GfObjHandle InGameObjHandle);
	void SetBlendWeight(float InWeight);

private:
	GfObjHandle GameObjHandle;
	event::CharaDynamicsUpdaterFlags Flags;
	int32 ResetDynamicsFrameCounter = 0;
	int32 ResetMovementFrameCounter = 0;
	float BlendWeight = 0.0f;
};

MM_NAMESPACE_END()
