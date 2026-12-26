#pragma once

#include "gf.h"

#include "fw/PadRelay.h"

MM_NAMESPACE(gf)

class GfPlayerCameraPad : public mm::NoCopy
{
public:
	GfPlayerCameraPad();
	~GfPlayerCameraPad();
	void Bind();
	void Unbind();
	void Update();
	void Reset();
	void ActionReset();
	void ActionZoom();
	void ActionHeight();
	void ActionSideLeft();
	void ActionSideRight();
	void ActionSideReset();
	void ActionAllReset();
	void AxisARX(float InValue);
	void AxisARY(float InValue);
	float GetARX() const;
	float GetARY() const;
	bool IsReset() const;
	bool IsAllReset() const;
	bool IsZoom() const;
	bool IsHeight() const;
	bool IsSideLeft() const;
	bool IsSideRight() const;
	bool IsSideReset() const;

private:
	fw::PadRelay PadRelay;
	float ARX = 0.0f;
	float ARY = 0.0f;
	bool bReset = false;
	bool bAllReset = false;
	bool bZoom = false;
	bool bHeight = false;
	bool bSideLeft = false;
	bool bSideRight = false;
	bool bSideReset = false;
};

MM_NAMESPACE_END()
