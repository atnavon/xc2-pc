#pragma once

#include "gf.h"

#include "GfPcCommon.h"

#include "fw/PadRelay.h"

MM_NAMESPACE(gf)

class GfPcPadField : public mm::NoCopy
{
public:
	GfPcPadField();
	~GfPcPadField();
	void Bind();
	void Unbind();
	void Update(GfComPropertyPc* InPropertyComponent);
	void SetInput(GfPcInput InInput);
	void ActionDecide();
	void ActionJump();
	void ActionLock();
	void ActionWallRelease();
	void ActionLure();
	void AxisMoveFront(float InValue);
	void AxisMoveSide(float InValue);

private:
	fw::PadRelay PadRelay;
	GfComPropertyPc* PropertyComponent = nullptr;
};

MM_NAMESPACE_END()
