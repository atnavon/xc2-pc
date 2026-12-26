#pragma once

#include "ui.h"

#include "ControlObj.h"
#include "ControlSimple.h"

#include "mm/FixedArray.h"

MM_NAMESPACE(ui)

struct ControlRadarGraphPoint
{
	uint32 Value = 0;
	ui::ObjPluginNumber* NumberPlugin = nullptr;
	ui::ControlSimple<1> Control;
};

class ControlRadarGraph : public ui::ControlObj
{
public:
	static ui::ControlRadarGraph* Create(ui::ObjHandle InObjHandle);

	explicit ControlRadarGraph(ui::ObjHandle InObjHandle);
	virtual ~ControlRadarGraph() override;
	virtual void Update(float InDeltaTime) override;
	void SetNumberPlugin(uint32 InIndex, ui::ObjHandle InObjHandle);

private:
	mm::FixedArray<ui::ControlRadarGraphPoint> Points;
};

MM_NAMESPACE_END()
