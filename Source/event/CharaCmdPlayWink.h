#pragma once

#include "event.h"

#include "ICmd.h"

MM_NAMESPACE(event)

enum CharaPlayWinkFlag : uint8
{
	CharaPlayWinkFlag_Manual,
	CharaPlayWinkFlag_Play,
	CharaPlayWinkFlag_Endless,
	CharaPlayWinkFlag_BlendOut,
	CharaPlayWinkFlag_COUNT,
};

MM_ENUM_BITMAP(CharaPlayWinkFlag, CharaPlayWinkFlags);

class CharaCmdPlayWink : public event::ICmd
{
public:
	virtual void ICmd_Initialize() override;
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaCmdPlayFacial* InCmdPlayFacial, event::CharaWinkPlayer* InWinkPlayer, event::CharaLensPlayer* InLensPlayer, event::AttachActor* InAttachActor);
	void Play(event::CharaWinkType InType, float InDuration, bool bInManual, const mm::Vec2& InLensTarget, event::ObjectCharacter* InTargetCharacterObject, bool bInBlendIn, bool bInBlendOut);
	void Idle();
	void SetEyePosition(const mm::Vec3& InPosition);
	mm::Vec2 CalcLensTargetFromPos(const mm::Vec3& InTargetPos);

private:
	event::CharaPlayWinkFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaCmdPlayFacial* CmdPlayFacial = nullptr;
	event::CharaWinkPlayer* WinkPlayer = nullptr;
	event::CharaLensPlayer* LensPlayer = nullptr;
	event::AttachActor* AttachActor = nullptr;
	float Life = 0.0f;
	event::ObjectCharacter* TargetCharacterObject = nullptr;
	mm::Vec2 LensTarget = mm::Vec2::Zero;
	mm::Vec3 EyePosition = mm::Vec3::Zero;
	mm::Vec3 EyeDirection = mm::Vec3::Zero;
};

MM_NAMESPACE_END()
