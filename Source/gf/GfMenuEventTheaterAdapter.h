#pragma once

#include "gf.h"

#include "GfMenuAdapter.h"

#include "mm/Function.h"

MM_NAMESPACE(gf)

enum GfMenuEventTheaterAdapterMode : uint32
{
	GfMenuEventTheaterAdapterMode_Text_Title,
	GfMenuEventTheaterAdapterMode_Img_Thumbnail,
};

class GfMenuEventTheaterAdapter : public GfMenuAdapter
{
public:
	static GfMenuEventTheaterAdapter* Create(ui::ObjHandle InObjHandle, GfMenuEventTheaterAdapterMode InMode, GfMenuIdList* InList, uint32 InIndex, bool bInAutoUpdate);

	explicit GfMenuEventTheaterAdapter(ui::ObjPlugin* InPlugin, bool bInAutoUpdate);
	virtual ~GfMenuEventTheaterAdapter() override;
	virtual void Update(const fw::UpdateInfo& InUpdateInfo) override;
	bool Update_Text_Title();
	bool Update_Img_Thumbnail();

protected:
	GfMenuIdList* IdList = nullptr;
	uint32 ListIndex = 0;
	uint32 CurrentId = 0;
	GfMenuEventTheaterAdapterMode Mode = GfMenuEventTheaterAdapterMode_Text_Title;
	mm::Delegate<bool()> Callback;
};

MM_NAMESPACE_END()
