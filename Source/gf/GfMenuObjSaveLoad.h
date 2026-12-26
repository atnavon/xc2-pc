#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

class GfMenuObjSaveLoad : public GfMenuObj
{
public:
	static void SetChapterSave();
	static void SetFadeIn(ui::ObjHandle InObjHandle, uint32 InType);
	static void SetFadeOut(ui::ObjHandle InObjHandle, uint32 InType);

	explicit GfMenuObjSaveLoad(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjSaveLoad() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void SetupSave(ui::ObjAcc InMainLayAcc);
	void RefreshSave(ui::ObjAcc InMainLayAcc, bool bInNewSave);
	bool SeqSave();
	bool SeqSaveWait();
	bool SeqSaveWaitToClose();

private:
	mm::Ref<GfMenuReferenceNumber> DriverLevelRef[GF_PARTY_ACTIVE_MAX];
	mm::Ref<ui::ObjPluginTime> DatePlugin;
	mm::Ref<ui::ObjPluginTime> TimePlugin;
	mm::Ref<ui::ObjPluginNumber> ProgressPlugin;
	mm::Ref<ui::ObjPluginTime> ElapsedTimePlugin;
	mm::Ref<ui::ObjPluginText> AreaPlugin;
	mm::Ref<GfMenuCallContext> DialogCallContext;
	mm::Ref<ui::SelectObjList> CharObjList;
	mm::Ref<GfMenuDriverList> DriverList;
	mm::Ref<GfMenuBladeList> BladeList;
	GfReqHandle SaveReqHandle;
	GfMenuSequence<GfMenuObjSaveLoad, 8> Sequence;
	bool bChapterSave = false;
	bool bLeaving = false;

	class MainListener : public GfMenuObjListener<GfMenuObjSaveLoad>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
