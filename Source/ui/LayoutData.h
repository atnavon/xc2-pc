#pragma once

#include "ui.h"

#include "mm/RefObj.h"

MM_NAMESPACE(ui)

class LayoutData : public mm::RefObj
{
public:
	static ui::LayoutData* Create(const void* InBinData, ui::LayoutData* InParentLayoutData);

	explicit LayoutData(const void* InBinData);
	virtual ~LayoutData() override;
	bool AttachObj(const char* InSlotName, ui::Obj* InObj);
	bool GetSlotRect(const char* InSlotName, mm::Recti16& OutRect);

private:
	const void* BinData = nullptr;
	ui::LayoutData* ParentLayoutData = nullptr;
};

MM_NAMESPACE_END()
