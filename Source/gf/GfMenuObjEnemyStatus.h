#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_EnemyStatusOpen, 256);
UI_EVENT(GfMenuObjEvent_EnemyStatusClose, 257);
UI_EVENT1(GfMenuObjEvent_EnemyStatusDisp, 266, bool, bDisp);

class GfMenuObjEnemyStatus : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void Disp(bool bInEnable);

	explicit GfMenuObjEnemyStatus(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjEnemyStatus() override;
	virtual void Initialize() override;
	virtual void Update() override;

private:
	GfObjHandle TargetObjHandle;
	ui::ControlHandle ElemComboTimeSuspendControlHandle;
	GfMenuSequence<GfMenuObjEnemyStatus, 4> Sequence;
	mm::InlineVector<IGfMenuGameObjAdapter*, 25> Adapters;

	class MainListener : public GfMenuObjListener<GfMenuObjEnemyStatus>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bArtsNameDisp = false;
		ui::ControlHandle ReactionControlHandle;
		ui::ControlHandle ReactionEffectControlHandle;
	};

	class ElemComboListener : public GfMenuObjListener<GfMenuObjEnemyStatus>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
