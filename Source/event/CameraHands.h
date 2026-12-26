#pragma once

#include "event.h"

#include "AnmScalar.h"
#include "AnmVector.h"
#include "CameraBase.h"
#include "PosAxis.h"
#include "TarAxis.h"

MM_NAMESPACE(event)

enum CameraHandsFlag : uint8
{
	CameraHandsFlag_FollowPos,
	CameraHandsFlag_FollowTarget,
	CameraHandsFlag_AngleTarget,
	CameraHandsFlag_COUNT,
};

MM_ENUM_BITMAP(CameraHandsFlag, CameraHandsFlags);

class CameraHands : public event::CameraBase
{
public:
	explicit CameraHands(bool bInFocal);
	virtual ~CameraHands() override;
	virtual void Update(const event::FrameInfo& InFrameInfo) override;
	void SetPosition(const event::PosAxis& InPosAxis, event::Curve InCurve);
	void MovePosition(const event::PosAxis& InPosAxis, float InDuration, event::Curve InCurve);
	void SetFollowPosition(bool bInEnable);
	void CalcFollowPosition();
	void SetTarget(const event::TarAxis& InTarAxis, event::Curve InCurve);
	void MoveTarget(const event::TarAxis& InTarAxis, float InDuration, event::Curve InCurve);
	void SetFollowTarget(bool bInEnable);
	void CalcFollowTarget();
	void SetRoll(float InRoll, event::Curve InCurve);
	void MoveRoll(float InRoll, float InDuration, event::Curve InCurve);
	void SetFov(float InFov, event::Curve InCurve);
	void MoveFov(float InFov, float InDuration, event::Curve InCurve);

private:
	event::CameraHandsFlags Flags;
	event::AnmVector PositionAnim;
	event::AnmVector TargetAnim;
	event::AnmScalar RollAnim;
	event::AnmScalar FovAnim;
	mm::InlineVector<event::PosAxis, 16> MovePositions;
	mm::InlineVector<event::TarAxis, 16> MoveTargets;
	mm::InlineVector<float, 16> MoveRolls;
	mm::InlineVector<float, 16> MoveFovs;
};

MM_NAMESPACE_END()
