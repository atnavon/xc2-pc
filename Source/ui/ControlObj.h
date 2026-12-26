#pragma once

#include "ui.h"

#include "mm/IntrusiveList.h"
#include "mm/RefObj.h"

MM_NAMESPACE(ui)

class ControlObj : public mm::RefObj
{
public:
	explicit ControlObj(ui::ObjHandle InObjHandle);
	virtual ~ControlObj() override;
	virtual void Update(float InDeltaTime) = 0;
	void SetupEventHandling(ui::ObjHandle InEventObjHandle, uint16 InControlId);
	void SendEvent(const ui::ObjEvent& InEvent);
	uint16 GetEventControlId() const;
	bool IsTerm() const;

protected:
	MM_INTRUSIVE_LIST_OBJ(ui::ControlObj);
	ui::ObjHandle ObjHandle;
	ui::ObjHandle EventObjHandle;
	uint16 EventControlId = 0;
};

MM_NAMESPACE_END()
