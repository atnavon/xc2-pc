#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_NamedDialogOpen, 33, uint32, NamedListIndex);

class GfMenuObjNamedDialog : public GfMenuObj
{
public:
	static void Open(uint32 InArrangeId);
	static void Close();

	explicit GfMenuObjNamedDialog(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjNamedDialog() override;
	virtual void Initialize() override;

private:
	mm::Ref<GfMenuIdList> NamedIdList;

	class MainListener : public GfMenuObjListener<GfMenuObjNamedDialog>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
