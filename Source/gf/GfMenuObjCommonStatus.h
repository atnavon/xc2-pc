#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

UI_EVENT2(GfMenuObjEvent_CommonStatusOpen, 33, GfMenuCommonStatusAlign, Align, int32, PageIndex);
UI_EVENT2(GfMenuObjEvent_CommonStatusSetupInput, 257, ui::ObjHandle, InputObjHandle, int32, InputCount);
UI_EVENT(GfMenuObjEvent_CommonStatusToggle, 258);

enum GfMenuCommonStatusAlign : uint8
{
	GfMenuCommonStatusAlign_Left,
	GfMenuCommonStatusAlign_Right,
	GfMenuCommonStatusAlign_Center,
};

class GfMenuObjCommonStatus : public GfMenuObj
{
public:
	static void OpenDriver(GfMenuCommonStatusAlign InAlign, int32 InPageIndex = NO_INDEX);
	static void OpenBlade(GfMenuCommonStatusAlign InAlign, int32 InPageIndex = NO_INDEX);
	static void CloseDriver();
	static void CloseBlade();
	static void ToggleDriver();
	static void ToggleBlade();
	static bool IsOpenDriver();
	static bool IsOpenBlade();
	static void SetInputEnable();
	static void SetInputDisable();

	explicit GfMenuObjCommonStatus(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjCommonStatus() override;
	virtual void Initialize() override;
	virtual void Finalize() override;
	void SetupDriverPages(ui::ObjAcc InCharStatusLayAcc);
	void SetupBladePages(ui::ObjAcc InCharStatusLayAcc);
	void UpdateBladePage(ui::ObjAcc InCharStatusLayAcc, uint32 InPageIndex);

private:
	static inline bool bOpenDriver = false;
	static inline bool bOpenBlade = false;

	mm::Ref<ui::SelectObjList> DriverPageObjList;
	mm::Ref<ui::SelectObjList> BladePageObjList;
	mm::Ref<ui::ControlRadarGraph> IdeaRadarGraph;

	class MainListener : public GfMenuObjListener<GfMenuObjCommonStatus>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};

	class CharStatusListener : public GfMenuObjListener<GfMenuObjCommonStatus>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;

		bool bBlade = false;
		bool bOpen = false;
		bool bFixedPage = false;
		GfMenuCommonStatusAlign Align = {};
	};
};

MM_NAMESPACE_END()
