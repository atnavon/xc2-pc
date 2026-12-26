#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayHeadFlag : uint8
{
	CharaPlayHeadFlag_Play,
	CharaPlayHeadFlag_Endless,
	CharaPlayHeadFlag_DisableTalk,
	CharaPlayHeadFlag_DisableWink,
	CharaPlayHeadFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayHeadFlag, CharaPlayHeadFlags);

class CharaCmdPlayHead : public event::ICmd
{
public:
	virtual void ICmd_Initialize() override;
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaWeightPlayer* InWeightPlayer);
	void Play(event::CharaHeadType InType, float InDuration, bool bInBlendIn, bool bInBlendOut);
	void Idle();
	event::CharaHeadType GetType() const;

private:
	event::CharaPlayHeadFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaWeightPlayer* WeightPlayer = nullptr;
	event::CharaHeadType Type = event::CharaHeadType_None;
	float Life = 0.0f;
	const char* State = nullptr;
	float BlendInDuration = 0.0f;
	float BlendOutDuration = 0.0f;
};

MM_NAMESPACE_END()
