#pragma once

#include "ui.h"

#include "mm/FixedArray.h"

MM_NAMESPACE(ui)

class InputSwitcher : public mm::NoCopy
{
public:
	explicit InputSwitcher(uint32 InCount);
	~InputSwitcher();
	bool SetInputObj(uint32 InIndex, ui::ObjHandle InObjHandle);
	void ClearInputObjects();
	void Enable(uint32 InIndex);
	void Disable();
	ui::ObjHandle GetInputObj(uint32 InIndex) const;

private:
	uint32 ActiveIndex = NO_INDEX;
	mm::FixedArray<ui::ObjHandle> ObjHandles;
};

MM_NAMESPACE_END()
