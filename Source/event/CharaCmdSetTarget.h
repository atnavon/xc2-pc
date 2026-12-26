#pragma once

#include "event.h"

#include "CharaCommon.h"
#include "ICmd.h"
#include "TarAxis.h"

MM_NAMESPACE(event)

enum CharaSetTargetFlag : uint8
{
	CharaSetTargetFlag_Play,
	CharaSetTargetFlag_Duration,
	CharaSetTargetFlag_COUNT,
};

MM_ENUM_BITMAP(CharaSetTargetFlag, CharaSetTargetFlags);

class CharaCmdSetTarget : public event::ICmd
{
public:
	virtual void ICmd_Finalize() override;
	virtual event::CmdResult ICmd_Update(const event::CmdUpdateParams& InUpdateParams) override;
	void Setup(GfObjHandle InGameObjHandle, event::CharaDynamicsUpdater* InDynamicsUpdater, event::CharaTargetPlayer* InTargetPlayer, event::CharaTargetMotionPlayer* InTargetMotionPlayer, event::CharaLensPlayer* InLensPlayer, event::AttachActor* InAttachActor);
	void Cleanup();
	void Idle();
	void SetEyePosition(const mm::Vec3& InPosition);
	const mm::Vec3& GetPosition() const;

private:
	event::CharaSetTargetFlags Flags;
	GfObjHandle GameObjHandle;
	event::CharaDynamicsUpdater* DynamicsUpdater = nullptr;
	event::CharaTargetPlayer* TargetPlayer = nullptr;
	event::CharaTargetMotionPlayer* TargetMotionPlayer = nullptr;
	event::CharaLensPlayer* LensPlayer = nullptr;
	event::AttachActor* AttachActor = nullptr;
	mm::Vec3 EyePosition = mm::Vec3::Zero;
	mm::Vec3 EyeDirection = mm::Vec3::Zero;
	event::TarAxis TarAxis;
	mm::Vec3 TargetPosition = mm::Vec3::Zero;
	event::CharaTargetType Type = event::CharaTargetType_Warp;
	event::CharaAimType AimType = event::CharaAimType_Normal;
	float Life = 0.0f;
	float BlendInDuration = 0.0f;
	float BlendOutDuration = 0.0f;
};

MM_NAMESPACE_END()
