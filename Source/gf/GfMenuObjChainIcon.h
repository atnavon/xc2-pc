#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT1(GfMenuObjEvent_ChainIconOpen, 33, uint32, DuplicateIndex);
UI_EVENT1(GfMenuObjEvent_ChainIconClose, 34, uint32, DuplicateIndex);

class GfMenuObjChainIcon : public GfMenuObj
{
public:
	static void Open(GfObjHandle InObjHandle);
	static void Close(ui::ObjHandle InObjHandle);
	static void CloseAll();
	static void RemoveObject(ui::ObjAcc InObjAcc);

	explicit GfMenuObjChainIcon(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjChainIcon() override;
	virtual void Initialize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjChainIcon>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
