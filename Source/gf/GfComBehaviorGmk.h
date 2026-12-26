#pragma once

#include "gf.h"

#include "GfComBehavior.h"

MM_NAMESPACE(gf)

class GfComBehaviorGmk : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorGmk, GfComBehavior);

	GfComBehaviorGmk();
	virtual ~GfComBehaviorGmk() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual void Cleanup() override;
	void Setup();
	void CreateMenuObj();
	void DisposeMenuObj();
	void SetActivateCollision(bool bInActivate);
	void ProcMsgPcGetLookPoint(fw::MessageObj* InSender, GfMsgPcGetLookPoint& InMsg);
	void ProcMsgPcFieldGetAccessType(fw::MessageObj* InSender, GfMsgPcFieldGetAccessType& InMsg);
	void ProcMsgPcFieldNotifyAction(fw::MessageObj* InSender, GfMsgPcFieldNotifyAction& InMsg);
	void ProcMsgPcFieldNotifySkillEvent(fw::MessageObj* InSender, GfMsgPcFieldNotifySkillEvent& InMsg);
	void ProcMsgPcGetElevatorLift(fw::MessageObj* InSender, GfMsgPcGetElevatorLift& InMsg);
	fw::ColiMoveObj* GetColiObj() const;

private:
	bool bBigObj = false;
	float BigObjAnimElapsed = 0.0f;
	float BigObjAnimTime = 0.0f;
	mm::Ref<GfMenuCallContext> MenuCallContext;
	mm::Ref<fw::ReferenceFrame> LookPointFrame;
	gmk::RouteNavi* RouteNavi = nullptr;
};

MM_NAMESPACE_END()
