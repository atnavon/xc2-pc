#pragma once

#include "gf.h"

#include "mm/RTTI.h"

MM_NAMESPACE(gf)

class GfPcAgent : public mm::NoCopy
{
public:
	MM_RTTI(GfPcAgent);

	GfPcAgent();
	virtual ~GfPcAgent();
	virtual void Setup(GfComPropertyPc* InPropertyComponent);
	virtual void Cleanup(GfComPropertyPc* InPropertyComponent);
	virtual void Update(GfComPropertyPc* InPropertyComponent, const fw::UpdateInfo& InUpdateInfo) = 0;
	virtual bool TestFieldAi() const;
	virtual void SetFieldAi(GfComPropertyPc* InPropertyComponent, bool bInEnable);
	virtual bool TestBattleAi() const;
	virtual void SetBattleAi(GfComPropertyPc* InPropertyComponent, bool bInEnable);
	virtual bool ReceiveMessage(GfComPropertyPc* InPropertyComponent, fw::MessageObj* InSender, fw::Message& InMsg);
};

MM_NAMESPACE_END()
