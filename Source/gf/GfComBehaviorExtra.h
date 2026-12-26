#pragma once

#include "gf.h"

#include "GfComBehavior.h"

MM_NAMESPACE(gf)

class GfComBehaviorExtra : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorExtra, GfComBehavior);

	GfComBehaviorExtra();
	virtual ~GfComBehaviorExtra() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	void Setup();
	void ProcMsgPcFieldNotifyExtraEvent(fw::MessageObj* InSender, GfMsgPcFieldNotifyExtraEvent& InMsg);
	void ProcMsgObjNotifyAsmCallback(fw::MessageObj* InSender, GfMsgObjNotifyAsmCallback& InMsg);

private:
	mm::Vector<const char*> AsmCommands;
};

MM_NAMESPACE_END()
