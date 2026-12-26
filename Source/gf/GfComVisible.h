#pragma once

#include "gf.h"

#include "GfComponent.h"

MM_NAMESPACE(gf)

class GfComVisible : public GfComponent
{
public:
	MM_RTTI_CHILD(GfComVisible, GfComponent);

	GfComVisible();
	virtual ~GfComVisible() override;
	virtual void ChangeLayer(uint8 InPrevLayerIndex, uint8 InNewLayerIndex) override;
	virtual void Cleanup() override;
	void Setup();
	bool IsRender() const;

private:
	fw::VisibleObj* VisibleObj = nullptr;
};

MM_NAMESPACE_END()
