#pragma once

#include "gf.h"

MM_NAMESPACE(gf)

class GfPcAiAgentBattle : public mm::NoCopy
{
public:
	GfPcAiAgentBattle();
	~GfPcAiAgentBattle();
	void Setup(GfComPropertyPc* InPropertyComponent);
	void Cleanup(GfComPropertyPc* InPropertyComponent);
	void Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo);
	void Activate(GfComPropertyPc* InPropertyComponent);
	void Deactivate(GfComPropertyPc* InPropertyComponent);

private:
	navi::Obj* NaviObj = nullptr;
};

MM_NAMESPACE_END()
