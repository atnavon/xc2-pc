#pragma once

#include "ui.h"

#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

struct UIOInfo
{
	uint32 NameHash;
	mm::Ref<fw::CommonResource> Resource;
};

class UIOLibrary : public mm::PtrSingleton<ui::UIOLibrary>
{
public:
	UIOLibrary();
	virtual ~UIOLibrary() override;
	void Clear();
	bool Add(const char* InName);
	void Update();

private:
	mm::Vector<ui::UIOInfo> UIOInfos;
};

MM_NAMESPACE_END()
