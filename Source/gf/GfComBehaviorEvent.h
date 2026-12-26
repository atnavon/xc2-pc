#pragma once

#include "gf.h"

#include "GfComBehavior.h"
#include "GfFieldExecCmdTurn.h"

MM_NAMESPACE(gf)

enum GfComBehaviorEventFlag : uint8
{
	GfComBehaviorEventFlag_FootIk,
	GfComBehaviorEventFlag_TargetIk,
	GfComBehaviorEventFlag_COUNT,
};

MM_ENUM_BITMAP(GfComBehaviorEventFlag, GfComBehaviorEventFlags);

class GfComBehaviorEvent : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorEvent, GfComBehavior);

	GfComBehaviorEvent();
	virtual ~GfComBehaviorEvent() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Cleanup() override;
	void Setup();
	void SetTargetIk(bool bInEnable, float InFadeDuration, bool bInNeckOnly);
	void SetTargetIkPosition(const mm::Vec3& InTargetPosition);
	void SetFookIkEnable(bool bInEnable);
	void ExecTurnCmd(float InYaw, float InSpeed, float InNoAnimThreshold, float InNoAnimDuration);
	void DisposeTurnCmd();
	void ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg);
	bool IsTurnEnd() const;

private:
	GfComBehaviorEventFlags Flags;
	GfFieldExecCmdTurn<GfComEventAnim> ExecCmdTurn;
};

MM_NAMESPACE_END()
