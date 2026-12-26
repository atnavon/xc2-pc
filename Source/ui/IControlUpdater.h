#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ui)

class IControlUpdater
{
public:
	virtual ~IControlUpdater() = default;
	virtual bool IControlUpdater_Update(float InDeltaTime) = 0;

private:
	MM_INTRUSIVE_LIST_OBJ(ui::IControlUpdater);
};

MM_NAMESPACE_END()
