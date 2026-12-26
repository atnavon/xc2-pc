#pragma once

#include "gf.h"

#include "GfMenuItemList.h"

#include "mm/RefObj.h"

MM_NAMESPACE(gf)

class GfMenuReferenceItem : public mm::RefObj
{
public:
	static GfMenuReferenceItem* Create(const mm::CallInfo& InCallInfo);

	GfMenuReferenceItem();
	void SetItemInfo(const GfMenuItemInfo& InItemInfo);
	const GfMenuItemInfo& GetItemInfo() const;

private:
	GfMenuItemInfo ItemInfo;
};

MM_NAMESPACE_END()
