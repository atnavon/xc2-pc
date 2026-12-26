#include "GfPcPadAgent.h"

#include "GfComPropertyPc.h"

GfPcPadAgent::GfPcPadAgent()
{
}

GfPcPadAgent::~GfPcPadAgent()
{
}

void GfPcPadAgent::Setup(GfComPropertyPc* InPropertyComponent)
{
	PadBattle.Bind();
	PadField.Bind();
}

void GfPcPadAgent::Cleanup(GfComPropertyPc* InPropertyComponent)
{
	PadBattle.Unbind();
	PadField.Unbind();
}

void GfPcPadAgent::Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo)
{
	InPropertyComponent->BeginInput();

	PadBattle.Update(InPropertyComponent);
	PadField.Update(InPropertyComponent);
}
