#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayTalkFlag : uint8
{
	CharaPlayTalkFlag_Play,
	CharaPlayTalkFlag_Endless,
	CharaPlayTalkFlag_Lipsync,
	CharaPlayTalkFlag_Manual,
	CharaPlayTalkFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayTalkFlag, CharaPlayTalkFlags);

class CharaCmdPlayTalk : public event::ICmd
{
public:
	virtual void ICmd_Initialize() override;
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaCmdPlayFacial* InCmdPlayFacial, event::CharaWeightPlayer* InWeightPlayer);
	void Play(bool bInManual, float InDuration, event::CharaFacialType InFacialType, bool bInLipWeightCombine, bool bInLipsync, float InLipWeight, float InLipSpeed, float InHeadWeight, float InHeadSpeed);
	void Idle();
	bool IsManual() const;

private:
	event::CharaPlayTalkFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaCmdPlayFacial* CmdPlayFacial = nullptr;
	event::CharaWeightPlayer* WeightPlayer = nullptr;
	event::CharaFacialType FacialType = event::CharaFacialType_Idle;
	bool bLipsync = false;
	float Life = 0.0f;
	float BlendInDuration = 0.0f;
	float BlendOutDuration = 0.0f;
	float LipsyncElapsed = 0.0f;
	float TalkVolume = 0.0f;
	float LipBlendWeight = 0.0f;
	float HeadBlendWeight = 0.0f;
	float SyncBlendStartWeight = 0.0f;
	float SyncBlendElapsed = 0.0f;
};

MM_NAMESPACE_END()
