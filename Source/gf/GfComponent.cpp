#include "GfComponent.h"

#include "GfObj.h"

GfComponent::GfComponent()
{
}

GfComponent::~GfComponent()
{
}

void GfComponent::ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex)
{
}

bool GfComponent::ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg)
{
	return false;
}

void GfComponent::Cleanup()
{
}

GfObj* GfComponent::GetObj() const
{
	return mm::BaseCast<GfObj>(Obj);
}

GfObjHandle GfComponent::GetObjHandle() const
{
	return GetObj()->GetObjHandle();
}
