#include "GfComPropertyEvent.h"

#include "GfComTransform.h"
#include "GfMessage.h"
#include "GfObj.h"

GfComPropertyEvent::GfComPropertyEvent()
{
}

GfComPropertyEvent::~GfComPropertyEvent()
{
}

bool GfComPropertyEvent::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	switch (InMsg.Id)
	{
		case GfMsgObjGetVelocity::MessageId:
			ProcMsgObjGetVelocity(InSender, InMsg.As<GfMsgObjGetVelocity>());
			return true;
	}

	return GfComProperty::ReceiveMessage(InSender, InMsg);
}

void GfComPropertyEvent::SetMoveSpeed(float InSpeed)
{
	MoveSpeed = InSpeed;
}

void GfComPropertyEvent::ProcMsgObjGetVelocity(fw::MessageObj* InSender, GfMsgObjGetVelocity& InMsg)
{
	if (GfComTransform* TransformComponent = GetObj()->GetTransformComponent())
	{
		InMsg.Velocity = mm::Quat::Rotate(TransformComponent->GetRotation(), mm::Vec3::UnitZ) * MoveSpeed;
	}
}

float GfComPropertyEvent::GetMoveSpeed() const
{
	return MoveSpeed;
}
