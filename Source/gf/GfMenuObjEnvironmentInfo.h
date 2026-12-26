#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT(GfMenuObjEvent_EnvironmentInfoEnable, 256);
UI_EVENT(GfMenuObjEvent_EnvironmentInfoDisable, 257);

class GfMenuObjEnvironmentInfo : public GfMenuObj
{
public:
	static void Open();
	static void Close();
	static void Enable();
	static void Disable();
	static void SetupAdapters(ui::ObjAcc InMainLayAcc);
	static void CreateAdapter(ui::ObjAcc InLayAcc, GfMenuGameAdapterMode InType);

	explicit GfMenuObjEnvironmentInfo(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjEnvironmentInfo() override;
	virtual void Initialize() override;

private:
	class MainListener : public GfMenuObjListener<GfMenuObjEnvironmentInfo>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		ui::ControlHandle ControlHandle;
		bool bEnable = false;
		bool bOpen = false;
	};
};

MM_NAMESPACE_END()
