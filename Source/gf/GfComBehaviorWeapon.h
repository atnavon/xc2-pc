#pragma once

#include "gf.h"

#include "GfComBehavior.h"

MM_NAMESPACE(gf)

class GfComBehaviorWeapon : public GfComBehavior
{
public:
	MM_RTTI_CHILD(GfComBehaviorWeapon, GfComBehavior);

	GfComBehaviorWeapon();
	virtual ~GfComBehaviorWeapon() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	void ProcMsgObjNotifyAsmCallback(fw::MessageObj* InSender, GfMsgObjNotifyAsmCallback& InMsg);
	void ProcMsgObjChangeWeapon(fw::MessageObj* InSender, GfMsgObjChangeWeapon& InMsg);

private:
	mm::Vector<const char*> AsmCommands;
};

MM_NAMESPACE_END()
