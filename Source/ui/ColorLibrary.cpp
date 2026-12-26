#include "ColorLibrary.h"

ui::ColorLibrary::ColorLibrary()
{
	ColorInfos.Initialize(ui::Mem_Proc, 8);
}

ui::ColorLibrary::~ColorLibrary()
{
	Clear();
}

void ui::ColorLibrary::Clear()
{
	ColorInfos.Clear();
}

bool ui::ColorLibrary::Add(const char* InName, const mm::Col3& InColor)
{
	uint32 NameHash = mm::String::Hash(InName);

	for (ui::ColorInfo& ColorInfo : ColorInfos)
	{
		if (ColorInfo.NameHash == NameHash)
		{
			ColorInfo.Color = InColor;

			return false;
		}
	}

	ui::ColorInfo& Color = ColorInfos.Add();

	Color.NameHash = NameHash;
	Color.Color = InColor;

	return true;
}

bool ui::ColorLibrary::Find(const char* InName, mm::Col3& OutColor)
{
	uint32 NameHash = mm::String::Hash(InName);

	for (const ui::ColorInfo& ColorInfo : ColorInfos)
	{
		if (ColorInfo.NameHash == NameHash)
		{
			OutColor = ColorInfo.Color;

			return true;
		}
	}

	OutColor = mm::Col3::White;

	return false;
}
