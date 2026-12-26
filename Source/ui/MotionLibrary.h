#pragma once

#include "ui.h"

#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

struct MotionInfo
{
	uint32 NameHash;
	mm::Ref<fw::CommonResource> Resource;
	ui::MotionData* MotionData = nullptr;
};

class MotionLibrary : public mm::PtrSingleton<ui::MotionLibrary>
{
public:
	MotionLibrary();
	virtual ~MotionLibrary() override;
	void Clear();
	bool Add(const char* InName);
	void Update();
	ui::MotionData* Find(const char* InName) const;

private:
	mm::Vector<ui::MotionInfo> MotionInfos;
};

MM_NAMESPACE_END()
