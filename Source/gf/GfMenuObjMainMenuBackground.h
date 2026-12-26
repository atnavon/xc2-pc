#pragma once

#include "gf.h"

#include "GfMenuObj.h"

MM_NAMESPACE(gf)

struct GfMainMenuBackgroundMoveParams
{
	int32 Index = 0;
	int32 Count = 0;
	float Time = 0.0f;
};

UI_EVENT4(GfMenuObjEvent_MainMenuBackgroundMove, 257, int32, Index, int32, Count, float, Time, ui::ObjHandle, ObjHandle);

class GfMenuObjMainMenuBackground : public GfMenuObj
{
public:
	static void Move(ui::ObjHandle InObjHandle, const GfMainMenuBackgroundMoveParams& InParams);

	explicit GfMenuObjMainMenuBackground(ui::ObjHandle InRootHandle);
	virtual ~GfMenuObjMainMenuBackground() override;
	virtual void Initialize() override;
	virtual void Update() override;
	void UpdateTheme();

private:
	ui::ObjHandle MoveCallObjHandle;
	mm::Ref<ui::SelectObjList> ItemLayObjList;
	mm::Ref<ui::SelectObjList> ItemImgObjList;
	uint32 ThemeIndex = NO_INDEX;

	class MainListener : public GfMenuObjListener<GfMenuObjMainMenuBackground>
	{
		virtual void ReceiveEvent(const ui::ObjEvent& InEvent, ui::ObjHandle InObjHandle) override;
	};
};

MM_NAMESPACE_END()
