#pragma once

#include "gf.h"

#include "GfPcAgent.h"
#include "GfPcPadBattle.h"
#include "GfPcPadField.h"

MM_NAMESPACE(gf)

class GfPcPadAgent : public GfPcAgent
{
public:
	MM_RTTI_CHILD(GfPcPadAgent, GfPcAgent);

	GfPcPadAgent();
	virtual ~GfPcPadAgent() override;
	virtual void Setup(GfComPropertyPc* InPropertyComponent) override;
	virtual void Cleanup(GfComPropertyPc* InPropertyComponent) override;
	virtual void Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo) override;

private:
	GfPcPadBattle PadBattle;
	GfPcPadField PadField;
};

MM_NAMESPACE_END()
