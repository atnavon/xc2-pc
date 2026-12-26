#pragma once

#include "ui.h"

#include "mm/InlineString.h"

MM_NAMESPACE(ui)

class TextFile : public mm::NoCopy
{
public:
	explicit TextFile(const bdat::Sheet* InSheet);
	const char* GetText(uint32 InTextId) const;
	uint16 GetStyle(uint32 InTextId) const;
	const bdat::Sheet* GetSheet() const;

private:
	const bdat::Sheet* Sheet = nullptr;
	mm::Str64 SheetName;
};

MM_NAMESPACE_END()
