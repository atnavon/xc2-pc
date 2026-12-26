#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

class GfMenuObjEventSkip : public GfMenuObj
{
public:
	static void Open(GfMenuCallContext* InCallContext);
	static void Close();

	explicit GfMenuObjEventSkip(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjEventSkip() override;
	virtual void Initialize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjEventSkip>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
