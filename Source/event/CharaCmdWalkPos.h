#pragma once

#include "event.h"

#include "CharaWalkCalculator.h"
#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaWalkPosState : uint32
{
	CharaWalkPosState_None,
	CharaWalkPosState_TurnStart,
	CharaWalkPosState_Turn,
	CharaWalkPosState_MoveStart,
	CharaWalkPosState_Move,
	CharaWalkPosState_Idle,
};

enum CharaWalkPosFlag : uint8
{
	CharaWalkPosFlag_Animation,
	CharaWalkPosFlag_COUNT,
};

MM_ENUM_BITMAP(CharaWalkPosFlag, CharaWalkPosFlags);

class CharaCmdWalkPos : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, uint8 InViewIndex, event::CharaIkUpdater* InIkUpdater, event::CharaDynamicsUpdater* InDynamicsUpdater);

private:
	event::CharaWalkPosFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaIkUpdater* IkUpdater = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	uint8 ViewIndex = 0;
	event::CharaWalkPosState State = event::CharaWalkPosState_None;
	event::CharaWalkCalculator WalkCalculator;
	mm::Vec3 MoveStartPosition = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
