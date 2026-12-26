#pragma once

#include "gf.h"

#include "GfMenuObj.h"
#include "GfMenuSequence.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_BladeBookSelectOpen, 33, bool, bReturn);
UI_EVENT(GfMenuObjEvent_BladeBookOpenPreview, 256);
UI_EVENT(GfMenuObjEvent_BladeBookClosePreview, 257);

class GfMenuObjBladeBook : public GfMenuObj
{
public:
	explicit GfMenuObjBladeBook(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjBladeBook() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	virtual void Update() override;
	void RefreshBladeList(ui::ObjAcc InSelectLayAcc);
	void RefreshPreviewScale(ui::ObjAcc InPreviewLayAcc);
	mm::Recti16 CalcPreviewRect(ui::ObjAcc InPreviewLayAcc, float InScale);
	void StopVoice();
	void PlayVoice(const char* InName);
	bool SeqOpenImage();

private:
	GfVoiceHandle VoiceHandle;
	mm::Vec2i16 PreviewStartPos = mm::Vec2i16::Zero;
	mm::Vec2 PreviewStartScale = mm::Vec2::Zero;
	mm::Vec2i16 PreviewOffset = mm::Vec2i16::Zero;
	mm::Recti16 PreviewRect = mm::Recti16::Zero;
	float PreviewScale = 0.0f;
	uint32 PreviewZoom = 0;
	mm::Ref<ui::SelectObjList> BladeObjList;
	mm::Ref<ui::ControlCursorSelect> Cursor;
	mm::Ref<GfMenuBladeList> BladeList;
	GfMenuSequence<GfMenuObjBladeBook, 8> Sequence;

	class MainListener : public GfMenuObjListener<GfMenuObjBladeBook>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class SelectListener : public GfMenuObjListener<GfMenuObjBladeBook>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 SelectIndex = NO_INDEX;
	};

	class PreviewListener : public GfMenuObjListener<GfMenuObjBladeBook>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
