#pragma once

#include "ui.h"

#include "mm/PtrSingleton.h"
#include "mm/Vector.h"

MM_NAMESPACE(ui)

struct ColorInfo
{
	uint32 NameHash;
	mm::Col3 Color;
};

class ColorLibrary : public mm::PtrSingleton<ui::ColorLibrary>
{
public:
	ColorLibrary();
	virtual ~ColorLibrary() override;
	void Clear();
	bool Add(const char* InName, const mm::Col3& InColor);
	bool Find(const char* InName, mm::Col3& OutColor);

private:
	mm::Vector<ui::ColorInfo> ColorInfos;
};

MM_NAMESPACE_END()
