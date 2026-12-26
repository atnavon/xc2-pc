#include "GfPlayerCameraPad.h"

GfPlayerCameraPad::GfPlayerCameraPad()
{
	Bind();
}

GfPlayerCameraPad::~GfPlayerCameraPad()
{
	Unbind();
}

void GfPlayerCameraPad::Bind()
{
	PadRelay.Bind(GfPadResource_Camera, GfMem_Program);
	PadRelay.BindAction("reset", this, &GfPlayerCameraPad::ActionReset);
	PadRelay.BindAction("zoom", this, &GfPlayerCameraPad::ActionZoom);
	PadRelay.BindAction("height", this, &GfPlayerCameraPad::ActionHeight);
	PadRelay.BindAction("side_left", this, &GfPlayerCameraPad::ActionSideLeft);
	PadRelay.BindAction("side_right", this, &GfPlayerCameraPad::ActionSideRight);
	PadRelay.BindAction("side_reset", this, &GfPlayerCameraPad::ActionSideReset);
	PadRelay.BindAction("all_reset", this, &GfPlayerCameraPad::ActionAllReset);
	PadRelay.BindAxis("arx", this, &GfPlayerCameraPad::AxisARX);
	PadRelay.BindAxis("ary", this, &GfPlayerCameraPad::AxisARY);
}

void GfPlayerCameraPad::Unbind()
{
	PadRelay.Unbind();
}

void GfPlayerCameraPad::Update()
{
	Reset();

	PadRelay.Update();
}

void GfPlayerCameraPad::Reset()
{
	ARX = 0.0f;
	ARY = 0.0f;
	bReset = false;
	bAllReset = false;
	bZoom = false;
	bHeight = false;
	bSideLeft = false;
	bSideRight = false;
	bSideReset = false;
}

void GfPlayerCameraPad::ActionReset()
{
	bReset = true;
}

void GfPlayerCameraPad::ActionZoom()
{
	bZoom = true;
}

void GfPlayerCameraPad::ActionHeight()
{
	bHeight = true;
}

void GfPlayerCameraPad::ActionSideLeft()
{
	bSideLeft = true;
}

void GfPlayerCameraPad::ActionSideRight()
{
	bSideRight = true;
}

void GfPlayerCameraPad::ActionSideReset()
{
	bSideReset = true;
}

void GfPlayerCameraPad::ActionAllReset()
{
	bAllReset = true;
}

void GfPlayerCameraPad::AxisARX(float InValue)
{
	ARX = InValue;
}

void GfPlayerCameraPad::AxisARY(float InValue)
{
	ARY = InValue;
}

float GfPlayerCameraPad::GetARX() const
{
	return ARX;
}

float GfPlayerCameraPad::GetARY() const
{
	return ARY;
}

bool GfPlayerCameraPad::IsReset() const
{
	return bReset;
}

bool GfPlayerCameraPad::IsAllReset() const
{
	return bAllReset;
}

bool GfPlayerCameraPad::IsZoom() const
{
	return bZoom;
}

bool GfPlayerCameraPad::IsHeight() const
{
	return bHeight;
}

bool GfPlayerCameraPad::IsSideLeft() const
{
	return bSideLeft;
}

bool GfPlayerCameraPad::IsSideRight() const
{
	return bSideRight;
}

bool GfPlayerCameraPad::IsSideReset() const
{
	return bSideReset;
}
