#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayActionFlag : uint8
{
	CharaPlayActionFlag_MessageMode,
	CharaPlayActionFlag_Seamless,
	CharaPlayActionFlag_Active,
	CharaPlayActionFlag_BlendIn,
	CharaPlayActionFlag_BlendOut,
	CharaPlayActionFlag_Endless,
	CharaPlayActionFlag_Play,
	CharaPlayActionFlag_Empty,
	CharaPlayActionFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayActionFlag, CharaPlayActionFlags);

class CharaCmdPlayAction : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, GfEventModel* InGameEventModel, event::CharaDynamicsUpdater* InDynamicsUpdater, event::CharaCmdSetIdle* InCmdSetIdle, bool bInMessageMode);
	void Standby(event::CharaActionType InType, float InDuration, bool bInBlendIn, bool bInBlendOut);
	void Play(GfObj* InGameObj);
	void Idle();
	void SetSeamless();
	event::CharaActionType GetType() const;
	float GetLife() const;
	bool IsEmpty() const;

private:
	event::CharaPlayActionFlags Flags;
	GfObjHandle GameObjHandle;
	GfEventModel* GameModel = nullptr;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	event::CharaCmdSetIdle* CmdSetIdle = nullptr;
	event::CharaActionType Type = event::CharaActionType_None;
	float Life = 0.0f;
};

MM_NAMESPACE_END()
