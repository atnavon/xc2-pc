#pragma once

#include "gf.h"

#include "GfPcCommon.h"

#include "fw/PadRelay.h"

MM_NAMESPACE(gf)

class GfPcPadBattle : public mm::NoCopy
{
public:
	GfPcPadBattle();
	~GfPcPadBattle();
	void Bind();
	void Unbind();
	void Update(GfComPropertyPc* InPropertyComponent);
	void SetInput(GfPcInput InInput);
	void ActionStart();
	void ActionEnd();
	void ActionArt1();
	void ActionArt2();
	void ActionArt3();
	void ActionBladeChange1();
	void ActionBladeChange2();
	void ActionBladeChange3();
	void ActionKakusei();
	void ActionRequestPermit1();
	void ActionRequestPermit2();
	void ActionSpAttack();
	void ActionChainAttack();
	void ActionRescue();
	void ActionChangeCameraMode();
	void ActionOrderRally();
	void ActionSwitchAuto();
	void ActionMindEye();
	void ActionOCG();
	void AxisMoveFront(float InValue);
	void AxisMoveSide(float InValue);
	void ActionChangeTargetR();
	void ActionChangeTargetL();

private:
	fw::PadRelay PadRelay;
	fw::PadRelay PadRelayTarget;
	GfComPropertyPc* PropertyComponent = nullptr;
};

MM_NAMESPACE_END()
