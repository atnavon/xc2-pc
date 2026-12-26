#pragma once

#include "gf.h"

#include "GfComProperty.h"

MM_NAMESPACE(gf)

class GfComPropertyEvent : public GfComProperty
{
public:
	MM_RTTI_CHILD(GfComPropertyEvent, GfComProperty);

	GfComPropertyEvent();
	virtual ~GfComPropertyEvent() override;
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg) override;
	void SetMoveSpeed(float InSpeed);
	void ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg);
	float GetMoveSpeed() const;

private:
	float MoveSpeed = 0.0f;
};

MM_NAMESPACE_END()
