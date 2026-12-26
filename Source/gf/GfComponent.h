#pragma once

#include "gf.h"

#include "fw/ComponentObj.h"

MM_NAMESPACE(gf)

class GfComponent : public fw::ComponentObj
{
public:
	MM_RTTI_CHILD(GfComponent, fw::ComponentObj);

	GfComponent();
	virtual ~GfComponent() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex);
	virtual bool ReceiveMessage(fw::MessageObj* InSender, fw::Message& InMsg);
	virtual void Cleanup();
	GfObj* GetObj() const;
	GfObjHandle GetObjHandle() const;

protected:
};

MM_NAMESPACE_END()
