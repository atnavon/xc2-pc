#pragma once

#include "gf.h"

#include "GfFieldLocalSteer.h"

#include "ai/BehaviorTree.h"

MM_NAMESPACE(gf)

class GfPcAiAgentField : public mm::NoCopy
{
public:
	GfPcAiAgentField();
	~GfPcAiAgentField();
	void Setup(GfComPropertyPc* InPropertyComponent);
	void Cleanup(GfComPropertyPc* InPropertyComponent);
	void Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo);
	void Activate(GfComPropertyPc* InPropertyComponent);
	void Deactivate(GfComPropertyPc* InPropertyComponent);
	bool ReceiveMessage(GfComPropertyPc* InPropertyComponent, fw::MessageObj* InSender, fw::Message& InMsg);
	void ProcMsgPcFieldNotifyWallEvent(GfMsgPcFieldNotifyWallEvent& InMsg);
	void ProcMsgPcFieldNotifyWallJumpStart(GfMsgPcFieldNotifyWallJumpStart& InMsg);
	void ProcMsgPcFieldNotifyBigJumpStart(GfMsgPcFieldNotifyBigJumpStart& InMsg);
	void ProcMsgPcFieldNotifyWaterWarp(GfMsgPcFieldNotifyWaterWarp& InMsg);
	void ProcMsgPcFieldNotifyWaterWarpBuddy(GfMsgPcFieldNotifyWaterWarpBuddy& InMsg);
	const ai::BehaviorTree& GetBehaviorTree() const;
	const void* GetParams(uint32 InIndex) const;

private:
	navi::Obj* NaviObj = nullptr;
	mm::Ref<const fw::ParamList> ParamList;
	ai::BehaviorTree BehaviorTree;
	GfFieldLocalSteer LocalSteer;
};

MM_NAMESPACE_END()
