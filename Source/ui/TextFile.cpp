#include "TextFile.h"

#include "bdat/Sheet.h"

ui::TextFile::TextFile(const bdat::Sheet* InSheet)
{
	Sheet = InSheet;
	SheetName = InSheet->GetName();
}

const char* ui::TextFile::GetText(uint32 InTextId) const
{
	if (not Sheet)
	{
		return nullptr;
	}

	if (const bdat::Property* Property = Sheet->GetProperty("name"))
	{
		return Sheet->GetString(Property, InTextId);
	}

	return nullptr;
}

uint16 ui::TextFile::GetStyle(uint32 InTextId) const
{
	if (not Sheet)
	{
		return NO_INDEX;
	}

	if (const bdat::Property* Property = Sheet->GetProperty("style"))
	{
		return Sheet->GetUInt16(Property, InTextId);
	}

	return 0;
}

const bdat::Sheet* ui::TextFile::GetSheet() const
{
	return Sheet;
}
