#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayMotionFlag : uint8
{
	CharaPlayMotionFlag_Enable,
	CharaPlayMotionFlag_Active,
	CharaPlayMotionFlag_Play,
	CharaPlayMotionFlag_Endless,
	CharaPlayMotionFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayMotionFlag, CharaPlayMotionFlags);

class CharaCmdPlayMotion : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater, bool bInEnable);
	void Cleanup();
	void Play(GfObj* InGameObj, float InStartFrame);
	void Stop(GfObj* InGameObj);

private:
	event::CharaPlayMotionFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaIkUpdater* IkUpdater = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	const void* BinData = nullptr;
	float Speed = 0.0f;
	float FrameSpeed = 0.0f;
	float Life = 0.0f;
	float ElapsedFrame = 0.0f;
	float LastFrame = 0.0f;
};

MM_NAMESPACE_END()
