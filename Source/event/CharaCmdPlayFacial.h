#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayFacialFlag : uint8
{
	CharaPlayFacialFlag_Play,
	CharaPlayFacialFlag_Endless,
	CharaPlayFacialFlag_DisableTalk,
	CharaPlayFacialFlag_DisableWink,
	CharaPlayFacialFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayFacialFlag, CharaPlayFacialFlags);

class CharaCmdPlayFacial : public event::ICmd
{
public:
	virtual void ICmd_Initialize() override;
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaWeightPlayer* InWeightPlayer);
	void Play(event::CharaFacialType InType, float InDuration, int32 InBrowId, float InBrowWeight, int32 InEyeId, float InEyeWeight, int32 InLipId, float InLipWeight, float InBlendInDuration, float InBlendOutDuration);
	void Idle();
	event::CharaFacialType GetType() const;
	bool IsDisableTalk() const;
	bool IsDisableWink() const;

private:
	event::CharaPlayFacialFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaWeightPlayer* WeightPlayer = nullptr;
	event::CharaFacialType Type = event::CharaFacialType_Idle;
	float Life = 0.0f;
	const char* BrowState = nullptr;
	const char* EyeState = nullptr;
	const char* LipState = nullptr;
	float BlendInDuration = 0.0f;
	float BlendOutDuration = 0.0f;
};

MM_NAMESPACE_END()
