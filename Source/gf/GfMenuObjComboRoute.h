#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

class GfMenuObjComboRoute : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void Disp(bool bInEnable);

	explicit GfMenuObjComboRoute(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjComboRoute() override;
	virtual void Initialize() override;
	void SetupComboRoute(ui::ObjAcc InMainLayAcc);

private:
	ui::ControlHandle OpenControlHandle;
	ui::ControlHandle CursorControlHandles[GF_ELEMENTAL_COMBO_ROUTE_MAX];

	class MainListener : public GfMenuObjListener<GfMenuObjComboRoute>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
