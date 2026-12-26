#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayMotionABCFlag : uint8
{
	CharaPlayMotionABCFlag_Active,
	CharaPlayMotionABCFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayMotionABCFlag, CharaPlayMotionABCFlags);

enum CharaMotionABCState : uint32
{
	CharaMotionABCState_None,
	CharaMotionABCState_In,
	CharaMotionABCState_Loop,
	CharaMotionABCState_Out,
	CharaMotionABCState_Stop,
};

enum CharaMotionABCAnimType : uint32
{
	CharaMotionABCAnimType_In,
	CharaMotionABCAnimType_Loop,
	CharaMotionABCAnimType_Out,
	CharaMotionABCAnimType_COUNT,
};

class CharaCmdPlayMotionABC : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater);
	void UpdateBlend(GfObj* InGameObj, float InBlendInDuration, float InBlendOutDuration, float InDeltaFrame);
	bool Play(GfObj* InGameObj, event::CharaMotionABCAnimType InType, float InStartFrame);
	void Stop(GfObj* InGameObj);

private:
	event::CharaPlayMotionABCFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaIkUpdater* IkUpdater = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	event::CharaMotionABCState State = event::CharaMotionABCState_None;
	uint32 AnimIndices[event::CharaMotionABCAnimType_COUNT] = {};
	const char* AnimPaths[event::CharaMotionABCAnimType_COUNT] = {};
	float BlendWeights[event::CharaMotionABCAnimType_COUNT] = {};
	float BlendFactors[event::CharaMotionABCAnimType_COUNT] = {};
	float BlendElapsed = 0.0f;
	float Speed = 0.0f;
	float FrameSpeed = 0.0f;
	float LifeIn = 0.0f;
	float LifeOut = 0.0f;
	event::CharaMotionABCAnimType ActiveAnimType = event::CharaMotionABCAnimType_In;
};

MM_NAMESPACE_END()
