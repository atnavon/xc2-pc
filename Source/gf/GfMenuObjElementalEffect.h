#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_ElementalEffectOpen, 33, uint32, ElementalComboId);

class GfMenuObjElementalEffect : public GfMenuObj
{
public:
	static void Start(GfMenuCallContext* InCallContext, uint32 InElementalComboId);
	static void Cancel(GfMenuCallContext* InCallContext);

	explicit GfMenuObjElementalEffect(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjElementalEffect() override;
	virtual void Initialize() override;
	virtual void Update() override;
	bool SeqInit();
	bool SeqOpen();
	bool SeqComboName();
	bool SeqLoop();
	bool SeqClose();

private:
	uint32 ElementalComboId = 0;
	ui::ControlHandle CloseControlHandle;
	float ComboNameRemaining = 0.0f;
	GfMenuSequence<GfMenuObjElementalEffect, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjElementalEffect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
