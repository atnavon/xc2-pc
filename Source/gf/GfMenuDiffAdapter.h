#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

enum GfMenuDiffAdapterMode : uint32
{
	GfMenuDiffAdapterMode_Img_Icon,
	GfMenuDiffAdapterMode_Col_Color,
	GfMenuDiffAdapterMode_Num_Subtract,
	GfMenuDiffAdapterMode_Disp_SameOn,
	GfMenuDiffAdapterMode_Disp_SameOff,
};

class GfMenuDiffAdapter : public GfMenuAdapter
{
public:
	static GfMenuDiffAdapter* Create(ui::ObjHandle InObjHandle, GfMenuDiffAdapterMode InMode, GfMenuAdapter* InAdapter1, GfMenuAdapter* InAdapter2, bool bInAutoUpdate);

	explicit GfMenuDiffAdapter(ui::ObjPlugin* InPlugin);
	virtual ~GfMenuDiffAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Img_Icon();
	bool Update_Col_Color();
	bool Update_Num_Subtract();
	bool Update_Disp_SameOn();
	bool Update_Disp_SameOff();

private:
	GfMenuAdapter* Adapter1 = nullptr;
	GfMenuAdapter* Adapter2 = nullptr;
	GfMenuAdapterCompare Comparison = {};
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
