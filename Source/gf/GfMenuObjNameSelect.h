#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

class GfMenuObjNameSelect : public GfMenuObj
{
public:
	explicit GfMenuObjNameSelect(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjNameSelect() override;
	virtual void Initialize() override;

private:
	mm::Ref<GfMenuCallContext> CallContext;

	class MainListener : public GfMenuObjListener<GfMenuObjNameSelect>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		uint32 ItemCount = 0;
		bool bInitialized = false;
		int32 SelectIndex = NO_INDEX;
	};
};

MM_NAMESPACE_END()
